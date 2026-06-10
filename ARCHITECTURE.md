# Custom Buildroot Media/Kiosk System Architecture

## Goal

Custom image generation, minimal userspace ownership, and boot-to-application Linux appliance design.

## Runtime Shape

1. Buildroot defconfig selects the target board, kernel, media packages, and rootfs overlay.
2. Rootfs policy enforces read-only operation with a writable overlay.
3. Console getty and autologin are disabled for appliance behavior.
4. The init script launches a single kiosk/media application.
5. Watchdog and restart policy keep the application alive.
6. Boot evidence tracks kernel, rootfs, and app startup time against a five-second target.

## C++17 Design Shape

- `KioskImageValidator` owns image-composition checks.
- `BuildrootProfile`, `PackageSet`, `KioskApp`, and `BootBudget` make the image contract explicit.
- `TextKioskReporter` emits reviewable CI evidence.
- Buildroot sample files document the eventual board overlay and init launcher.

## SOLID Notes

- Single Responsibility: profile, packages, launcher, boot budget, and reporting are separated.
- Open/Closed: new boards or media stacks can be added through data.
- Liskov Substitution: Raspberry Pi and BeagleBone profiles share the same validation model.
- Interface Segregation: each record carries one focused concern.
- Dependency Inversion: future Buildroot parsers can feed the same validator.

## Boundaries

- `include/kiosk/`: Buildroot kiosk model.
- `src/`: validator, reporter, and CLI demo.
- `buildroot/`: sample defconfig and rootfs overlay.
- `docs/`: validation plans, timing notes, hardware captures, and acceptance evidence.
- `tests/`: host-side image composition tests.
- `.github/workflows/`: CI entry point for build and validation evidence.

## Validation Plan

- Build the host kiosk validator with CMake.
- Run the executable and confirm the kiosk image profile is accepted.
- Run CTest to validate rootfs, packages, launcher, and boot budget.
- Add Buildroot build logs and boot timing captures after target integration.
- Capture CI, terminal, and hardware evidence for the portfolio detail page.

## Expansion Notes

- Add parsed `.config` checks against a real Buildroot output directory.
- Add bootchart or systemd-analyze style evidence when the target uses systemd.
- Add HDMI/display and media playback smoke logs from hardware.

<!-- cpp17-solid-implementation:start -->
## C++17, Design Patterns, and SOLID Implementation

This repository includes a host-buildable C++17 implementation, not only documentation. The implementation applies:

- Strategy pattern for validation rules.
- Adapter interfaces for input samples and telemetry/reporting.
- Composite validation for combining safety and readiness checks.
- Facade orchestration through the project runtime class.
- SOLID boundaries between profile data, input acquisition, validation, telemetry encoding, and tests.
<!-- cpp17-solid-implementation:end -->

<!-- deep-architecture-links:start -->
## Deep Architecture and UML

- [Deep architecture](docs/deep-architecture.md)
- [Full UML Draw.io source](docs/diagrams/full-system-uml.drawio)
- [Full UML PNG export](docs/diagrams/full-system-uml.png)
<!-- deep-architecture-links:end -->
