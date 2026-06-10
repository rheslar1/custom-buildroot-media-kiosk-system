#include "kiosk/KioskImage.hpp"

#include <ostream>
#include <utility>

namespace kiosk {
namespace {

void addCheck(ImageReport& report,
              std::string step,
              const bool passed,
              std::string detail) {
  report.checks.push_back(
      ImageCheck{std::move(step),
                 passed ? CheckStatus::Pass : CheckStatus::Fail,
                 std::move(detail)});
}

std::uint32_t totalBootMs(const BootBudget& budget) {
  return budget.kernelMs + budget.rootfsMs + budget.appMs;
}

bool validateProfile(const BuildrootProfile& profile, std::string& reason) {
  if (profile.board.empty() || profile.defconfig.empty() ||
      profile.kernelVersion.empty() || profile.deviceTree.empty()) {
    reason = "board, defconfig, kernel, and device tree must be declared";
    return false;
  }

  if (profile.initSystem != "busybox-init" && profile.initSystem != "systemd") {
    reason = "Buildroot kiosk image must declare busybox-init or systemd";
    return false;
  }

  if (!profile.readOnlyRootfs || !profile.overlayFs) {
    reason = "kiosk image requires read-only rootfs with writable overlay";
    return false;
  }

  if (!profile.gettyDisabled || !profile.autoLoginDisabled) {
    reason = "console getty and autologin must be disabled for kiosk mode";
    return false;
  }

  reason = profile.board + " using " + profile.defconfig + " and " +
           profile.deviceTree;
  return true;
}

bool validatePackages(const PackageSet& packages, std::string& reason) {
  if (!packages.busybox || !packages.drmKms) {
    reason = "BusyBox and DRM/KMS support are required";
    return false;
  }

  if (!packages.weston && !packages.gstreamer && !packages.ffmpeg) {
    reason = "at least one display or media runtime must be enabled";
    return false;
  }

  if (!packages.openssl) {
    reason = "OpenSSL is required for signed media or HTTPS playlists";
    return false;
  }

  reason = "minimal package set includes display, media, and TLS support";
  return true;
}

bool validateApp(const KioskApp& app, std::string& reason) {
  if (app.name.empty() || app.exec.empty() || app.mediaRoot.empty()) {
    reason = "kiosk app name, command, and media root are required";
    return false;
  }

  if (!app.singleAppMode || !app.watchdog || !app.restartOnFailure) {
    reason = "kiosk app must run single-app with watchdog and restart policy";
    return false;
  }

  reason = app.name + " launches " + app.exec + " from " + app.mediaRoot;
  if (app.networkOptional) {
    reason += " with offline fallback";
  }
  return true;
}

bool validateBootBudget(const BootBudget& budget, std::string& reason) {
  const auto total = totalBootMs(budget);
  if (budget.targetMs == 0U || total == 0U) {
    reason = "boot budget must include target and measured phases";
    return false;
  }

  if (total > budget.targetMs) {
    reason = "boot total " + std::to_string(total) + " ms exceeds target " +
             std::to_string(budget.targetMs) + " ms";
    return false;
  }

  reason = "boot total " + std::to_string(total) + " ms inside " +
           std::to_string(budget.targetMs) + " ms target";
  return true;
}

}  // namespace

std::string toString(const CheckStatus status) {
  return status == CheckStatus::Pass ? "PASS" : "FAIL";
}

ImageReport KioskImageValidator::validate(const BuildrootProfile& profile,
                                          const PackageSet& packages,
                                          const KioskApp& app,
                                          const BootBudget& budget) const {
  ImageReport report;

  auto fail = [&](std::string reason) {
    report.accepted = false;
    report.reason = std::move(reason);
    return report;
  };

  std::string reason;
  const bool profileOk = validateProfile(profile, reason);
  addCheck(report, "buildroot-profile", profileOk, reason);
  if (!profileOk) {
    return fail(reason);
  }

  const bool packagesOk = validatePackages(packages, reason);
  addCheck(report, "package-set", packagesOk, reason);
  if (!packagesOk) {
    return fail(reason);
  }

  const bool appOk = validateApp(app, reason);
  addCheck(report, "kiosk-launcher", appOk, reason);
  if (!appOk) {
    return fail(reason);
  }

  const bool bootOk = validateBootBudget(budget, reason);
  addCheck(report, "fast-boot-budget", bootOk, reason);
  if (!bootOk) {
    return fail(reason);
  }

  report.accepted = true;
  report.reason = "Buildroot media kiosk image accepted";
  return report;
}

TextKioskReporter::TextKioskReporter(std::ostream& stream) : stream_(stream) {}

void TextKioskReporter::publish(const ImageReport& report) const {
  stream_ << "kiosk_image=" << (report.accepted ? "PASS" : "FAIL")
          << " reason=\"" << report.reason << "\"\n";
  for (const auto& check : report.checks) {
    stream_ << "  [" << toString(check.status) << "] " << check.step << ": "
            << check.detail << '\n';
  }
}

BuildrootProfile demoProfile() {
  return BuildrootProfile{"raspberrypi4",
                          "rheslar_media_kiosk_defconfig",
                          "6.6.y",
                          "bcm2711-rpi-4-b.dtb",
                          "busybox-init",
                          true,
                          true,
                          true,
                          true};
}

PackageSet demoPackages() {
  return PackageSet{true, true, true, true, true, true, false};
}

KioskApp demoApp() {
  return KioskApp{"media-kiosk",
                  "/usr/bin/media-kiosk --playlist /media/playlist.json",
                  "/media",
                  true,
                  true,
                  true,
                  true};
}

BootBudget demoBudget() {
  return BootBudget{5000U, 1850U, 1230U, 1180U};
}

}  // namespace kiosk
