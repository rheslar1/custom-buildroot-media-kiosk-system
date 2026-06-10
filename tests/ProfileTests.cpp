#include <array>
#include <cassert>
#include <string_view>

class IReadinessRule {
 public:
  virtual ~IReadinessRule() = default;
  virtual bool passes(std::string_view evidenceTarget) const = 0;
};

class RequiredEvidenceRule final : public IReadinessRule {
 public:
  bool passes(std::string_view evidenceTarget) const override {
    return !evidenceTarget.empty();
  }
};

struct ProjectProfile {
  std::string_view title;
  std::string_view summary;
  std::string_view evidenceTarget;
  std::array<std::string_view, 9> tags;
};

constexpr ProjectProfile profile{
  "Custom Buildroot Media/Kiosk System",
  "Lightweight fast-booting Linux distribution built with Buildroot and configured to launch a single headless or kiosk-style application.",
  "Custom image generation, minimal userspace ownership, and boot-to-application Linux appliance design.",
  {
    "C++17",
    "C++ Design Patterns",
    "SOLID",
    "Buildroot",
    "Rootfs",
    "Kernel config",
    "Fast boot",
    "Raspberry Pi",
    "BeagleBone"
  }
};

int main() {
  const RequiredEvidenceRule rule;
  assert(!profile.title.empty());
  assert(!profile.summary.empty());
  assert(rule.passes(profile.evidenceTarget));
  assert(profile.tags[0] == "C++17");
  return 0;
}
