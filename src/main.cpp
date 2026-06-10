#include "kiosk/KioskImage.hpp"

#include <iostream>

int main() {
  kiosk::KioskImageValidator validator;
  kiosk::TextKioskReporter reporter(std::cout);

  std::cout << "Custom Buildroot Media/Kiosk System\n";
  std::cout << "Image: read-only Raspberry Pi media kiosk with fast boot budget\n\n";

  const auto report = validator.validate(
      kiosk::demoProfile(), kiosk::demoPackages(), kiosk::demoApp(), kiosk::demoBudget());
  reporter.publish(report);
  return report.accepted ? 0 : 1;
}
