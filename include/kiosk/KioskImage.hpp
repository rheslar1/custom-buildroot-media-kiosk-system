#ifndef KIOSK_KIOSK_IMAGE_HPP_
#define KIOSK_KIOSK_IMAGE_HPP_

#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

namespace kiosk {

enum class CheckStatus {
  Pass,
  Fail
};

std::string toString(CheckStatus status);

struct BuildrootProfile {
  std::string board;
  std::string defconfig;
  std::string kernelVersion;
  std::string deviceTree;
  std::string initSystem;
  bool readOnlyRootfs{};
  bool overlayFs{};
  bool gettyDisabled{};
  bool autoLoginDisabled{};
};

struct PackageSet {
  bool busybox{};
  bool drmKms{};
  bool weston{};
  bool gstreamer{};
  bool ffmpeg{};
  bool openssl{};
  bool dropbear{};
};

struct KioskApp {
  std::string name;
  std::string exec;
  std::string mediaRoot;
  bool singleAppMode{};
  bool watchdog{};
  bool restartOnFailure{};
  bool networkOptional{};
};

struct BootBudget {
  std::uint32_t targetMs{5000};
  std::uint32_t kernelMs{};
  std::uint32_t rootfsMs{};
  std::uint32_t appMs{};
};

struct ImageCheck {
  std::string step;
  CheckStatus status{CheckStatus::Fail};
  std::string detail;
};

struct ImageReport {
  bool accepted{};
  std::string reason;
  std::vector<ImageCheck> checks;
};

class KioskImageValidator {
 public:
  ImageReport validate(const BuildrootProfile& profile,
                       const PackageSet& packages,
                       const KioskApp& app,
                       const BootBudget& budget) const;
};

class TextKioskReporter {
 public:
  explicit TextKioskReporter(std::ostream& stream);

  void publish(const ImageReport& report) const;

 private:
  std::ostream& stream_;
};

BuildrootProfile demoProfile();
PackageSet demoPackages();
KioskApp demoApp();
BootBudget demoBudget();

}  // namespace kiosk

#endif  // KIOSK_KIOSK_IMAGE_HPP_
