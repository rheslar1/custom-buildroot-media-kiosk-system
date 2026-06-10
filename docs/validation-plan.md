# Validation Plan

## Current Host Checks

- CMake configure completes.
- C++17 Buildroot kiosk validator builds.
- Executable accepts the media kiosk image profile.
- CTest verifies rootfs, media runtime, launcher watchdog, and fast boot gates.
- GitHub Actions runs configure, build, executable smoke run, and CTest.

## Hardware Evidence To Add

- Buildroot build log and final image size.
- Serial log showing init script launching the kiosk app.
- Boot-to-application timing capture.
- Read-only rootfs and overlay mount evidence.
- Media playback or display smoke-test capture.
- CI screenshot after the public repository is pushed.

## Project-Specific Evidence Target

Custom image generation, minimal userspace ownership, and boot-to-application Linux appliance design.
