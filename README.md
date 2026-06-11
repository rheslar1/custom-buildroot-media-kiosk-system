# Custom Buildroot Media/Kiosk System

Lightweight fast-booting Linux distribution built with Buildroot and configured to launch a single headless or kiosk-style application.

## Portfolio Purpose

This repository implements a host-testable Buildroot media/kiosk image profile. It validates board defconfig ownership, read-only rootfs with overlay, disabled login paths, display/media packages, kiosk launcher policy, watchdog/restart behavior, and a boot-to-application budget.

## Stack

- C++17
- C++ Design Patterns
- SOLID
- Buildroot
- Rootfs
- Kernel config
- Fast boot
- Raspberry Pi
- BeagleBone

## Quick Start

```bash
cmake -S . -B build
cmake --build build
./build/custom_buildroot_media_kiosk_system
ctest --test-dir build --output-on-failure
```

## Implementation Slices

- Buildroot defconfig and rootfs overlay examples under `buildroot/board/rheslar/media-kiosk`.
- Read-only rootfs plus writable overlay policy.
- Display/media package validation for DRM/KMS, Weston, GStreamer, FFmpeg, and OpenSSL.
- Single-app kiosk launcher with watchdog and restart-on-failure requirements.
- Fast boot budget broken into kernel, rootfs, and app phases.
- CTest coverage for accepted images, writable rootfs rejection, missing media runtime, missing watchdog, and slow boot.

## Evidence Target

Custom image generation, minimal userspace ownership, and boot-to-application Linux appliance design.

## Remote

Intended public repository: https://github.com/rheslar1/custom-buildroot-media-kiosk-system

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

<!-- DESIGN_PACKAGE_START -->
## Detailed Design Package

This repository includes a structured design package for **Custom Buildroot Media/Kiosk System**. The package captures the system boundary, runtime flow, hardware/software interfaces, validation strategy, and implementation roadmap.

| Artifact | Link |
| --- | --- |
| Design Index | [docs/design/README.md](docs/design/README.md) |
| System Design | [docs/design/system-design.md](docs/design/system-design.md) |
| Requirements | [docs/design/requirements.md](docs/design/requirements.md) |
| Interface Control | [docs/design/interface-control.md](docs/design/interface-control.md) |
| Runtime Design | [docs/design/runtime-design.md](docs/design/runtime-design.md) |
| Validation Plan | [docs/design/validation-plan.md](docs/design/validation-plan.md) |
| Implementation Roadmap | [docs/design/implementation-roadmap.md](docs/design/implementation-roadmap.md) |
| Draw.io UML | [docs/design/diagrams/system-design.drawio](docs/design/diagrams/system-design.drawio) |
| PNG UML | [docs/design/diagrams/system-design.png](docs/design/diagrams/system-design.png) |
<!-- DESIGN_PACKAGE_END -->
