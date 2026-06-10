# Buildroot Media/Kiosk Plan

## Image Goals

- Boot directly into one media/kiosk application.
- Keep the root filesystem read-only and place writable data on an overlay.
- Disable console getty/autologin for appliance mode.
- Include a small display/media stack: DRM/KMS, Weston, GStreamer, FFmpeg, and OpenSSL.
- Keep boot-to-application under five seconds on the target board.

## Buildroot Artifacts

- `buildroot/board/rheslar/media-kiosk/rheslar_media_kiosk_defconfig`
- `buildroot/board/rheslar/media-kiosk/rootfs-overlay/etc/init.d/S90media-kiosk`

The C++ host validator checks the same composition rules without requiring a full Buildroot checkout in CI.
