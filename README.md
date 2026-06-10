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
