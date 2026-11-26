# Changelog

All notable changes to K7BATKVM-Secure are recorded here. The format follows
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and the project aims
to follow [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

Versions come from git tags (`v.0.X.Y`); a tag triggers the CI release.

## [Unreleased]

### Added

- `README.md`: what the firmware, the device and the web console do, what to buy,
  how to flash it, how to sign in, and where the rest of the documentation is.
- `CHANGELOG.md` (this file).
- `FUTURE.md`: features, changes and ideas under evaluation.
- `LICENSE` (Apache-2.0) and `NOTICE`, listing the third-party components the
  firmware is built from and the licence each one carries.

### Changed

- The product name in all Markdown and HTML is now **K7BATKVM-Secure**.
- The repository was re-created as a single root commit; the previous
  espkvm-derived history is no longer part of this repository.
- The console request header is now `X-K7BATKVM-Secure`. The firmware and the
  web console send the new name, the firmware still accepts the old `X-ESP-KVM`
  so existing scripts keep working, and the 403 message names the new header.
- The SPDX copyright line in first-party sources now reads
  `Evgenij Spitsyn and K7BATKVM-Secure contributors`.
- The default mDNS hostname, Wi-Fi hotspot name, Kconfig menu, installed web app,
  MQTT restart label, and target monitor name now use K7BATKVM branding; the
  shorter `K7BATKVM` name fits the EDID and CEC OSD size limits.

## [0.92.0] - 2026-11-26

Upstream baseline this fork starts from (espkvm 0.92.0), plus the K7BAT
customization commits.

### Added

- **Redfish**: a small server-management API so iDRAC/iLO-style tools can read
  the target's power state, reset it, and insert or eject an image at a URL.
  Off by default, with its own password.
- **USB screen sharing**: present the target's screen to the device over USB-C.
- **"Click anywhere"** engage mode in the console.
- **K7BAT branding**: K7BAT logos, a K7BAT favicon and web-console icon, and
  K7BAT defaults for the USB manufacturer/product strings, the monitor (EDID)
  name and the mDNS instance name - all still changeable in Settings.
- **K7BAT web console sources** bundled in `web/`, so the console can be built
  from this repository without the upstream submodule.
- **Button 3 and button 4 defaults** in Kconfig, so a board overlay can wire up
  four buttons instead of two.
- `boards/poe_p4_rev3.defaults`: a build overlay for the PoE P4 rev 3 board.
- `SecureK7BAT-KVM.code-workspace` for VS Code.

### Changed

- The device's CA and leaf certificate subjects now read **K7BAT KVM** rather
  than `ESP-KVM`, so a device is identifiable in a phone's trusted-credentials
  list.
- H.264 startup ordering fixed: the runbook engine is started after the video
  pipeline, so a runbook that records on boot does not race the encoder.
- H.264 board guards so a build without the encoder does not reference it.

### Fixed

- Runbook startup ordering (see above).

## [0.91.5] - 2026-11-24

### Changed

- TLS does AES and SHA in software, which is faster on this chip than the
  hardware path.
- URL downloads write to the card while downloading, instead of buffering the
  whole file first.
- A card inserted after boot mounts next to Wi-Fi, without a restart.

## [0.91.4] - 2026-11-24

### Changed

- Uploads, recording downloads and the device-side update read TLS from PSRAM
  stacks rather than the slow LP RAM.

## [0.91.3] - 2026-11-24

### Fixed

- microSD and Wi-Fi no longer change each other's clock on boards where they
  share the SD controller (#104).

## [0.91.2] - 2026-11-23

### Added

- Faster H.264 at 1080p on rev 1.x: a frame gate and partial stripes.

### Fixed

- A non-ASCII VNC password is refused rather than silently mangled.

## [0.91.1] - 2026-11-22

### Added

- An RK628 driver on rev 1.x: the capture picks YUV422 at the bridge, MJPEG only.

### Fixed

- No restart when no codec starts at boot.

## [0.91.0] - 2026-11-22

### Added

- An RK628 driver with CEC (untested on hardware).
- Shared EDID images.

### Changed

- A quieter Tailscale log.

## [0.90.0] - 2026-11-20

### Added

- Your own keyboard layout, and your own language: sixteen more paste layouts
  with dead keys, a translatable console with an editor, a language kept on the
  device, and the ISO key.

## [0.89.0] - 2026-11-20

### Added

- Pick the virtual-media image from the device's own screen menu, drawn as a
  disc or a USB stick, with a Media screen while one is mounted.

## [0.88.0] - 2026-11-19

### Added

- A newer Tailscale client.
- Signed releases: `sha256sums.txt` is signed with minisign, and the checksums
  cover every release file.

## Earlier releases

Releases before 0.88.0 are the upstream espkvm history this fork was taken
from; see the upstream project for their notes. This file starts recording
changes from the fork's own baseline.

[Unreleased]: https://github.com/OpieTaylor911/SecureK7BAT-KVM/compare/v.0.92.0...HEAD
[0.92.0]: https://github.com/OpieTaylor911/SecureK7BAT-KVM/releases/tag/v.0.92.0