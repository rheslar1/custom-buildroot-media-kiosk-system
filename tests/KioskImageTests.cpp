#include "kiosk/KioskImage.hpp"

#include <cassert>
#include <sstream>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) {
  return value.find(needle) != std::string::npos;
}

kiosk::ImageReport validate(
    kiosk::BuildrootProfile profile = kiosk::demoProfile(),
    kiosk::PackageSet packages = kiosk::demoPackages(),
    kiosk::KioskApp app = kiosk::demoApp(),
    kiosk::BootBudget budget = kiosk::demoBudget()) {
  kiosk::KioskImageValidator validator;
  return validator.validate(profile, packages, app, budget);
}

void acceptsNominalKioskImage() {
  const auto report = validate();

  assert(report.accepted);
  assert(report.reason == "Buildroot media kiosk image accepted");
  assert(report.checks.size() == 4U);
}

void rejectsWritableRootfs() {
  auto profile = kiosk::demoProfile();
  profile.readOnlyRootfs = false;

  const auto report = validate(profile);

  assert(!report.accepted);
  assert(contains(report.reason, "read-only"));
}

void rejectsMissingMediaRuntime() {
  auto packages = kiosk::demoPackages();
  packages.weston = false;
  packages.gstreamer = false;
  packages.ffmpeg = false;

  const auto report = validate(kiosk::demoProfile(), packages);

  assert(!report.accepted);
  assert(contains(report.reason, "media runtime"));
}

void rejectsLauncherWithoutWatchdog() {
  auto app = kiosk::demoApp();
  app.watchdog = false;

  const auto report =
      validate(kiosk::demoProfile(), kiosk::demoPackages(), app);

  assert(!report.accepted);
  assert(contains(report.reason, "watchdog"));
}

void rejectsSlowBoot() {
  auto budget = kiosk::demoBudget();
  budget.appMs = 3000U;

  const auto report =
      validate(kiosk::demoProfile(), kiosk::demoPackages(), kiosk::demoApp(), budget);

  assert(!report.accepted);
  assert(contains(report.reason, "exceeds"));
}

void reporterIncludesEvidence() {
  const auto report = validate();
  std::ostringstream output;
  kiosk::TextKioskReporter reporter(output);
  reporter.publish(report);

  assert(contains(output.str(), "kiosk_image=PASS"));
  assert(contains(output.str(), "fast-boot-budget"));
}

}  // namespace

int main() {
  acceptsNominalKioskImage();
  rejectsWritableRootfs();
  rejectsMissingMediaRuntime();
  rejectsLauncherWithoutWatchdog();
  rejectsSlowBoot();
  reporterIncludesEvidence();
  return 0;
}
