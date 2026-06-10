# Custom Buildroot Media/Kiosk System

Lightweight fast-booting Linux distribution built with Buildroot and configured to launch a single headless or kiosk-style application.

## Portfolio Purpose

This repository is an Embedded Systems project scaffold for the Rheslar portfolio. It is designed to become a hardware-backed project with build output, validation logs, and reviewable implementation evidence.

All generated Embedded Systems repos are C++17-first and are framed around C++ design patterns and SOLID design principles.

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

- C++17 starter executable that exposes the project identity, stack, and validation target.
- Small strategy-style readiness check that keeps the scaffold aligned with C++ design patterns.
- Architecture document with control boundaries, data flow, safety assumptions, and evidence plan.
- CTest smoke test that keeps source, docs, and CI files present as the repo grows.
- GitHub Actions workflow for configure, build, executable smoke run, and repository validation.

## Evidence Target

Custom image generation, minimal userspace ownership, and boot-to-application Linux appliance design.

## Remote

Intended public repository: https://github.com/rheslar1/custom-buildroot-media-kiosk-system
