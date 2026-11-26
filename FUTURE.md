# Future work

Features, changes and ideas being evaluated for K7BATKVM-Secure. Nothing here is
promised or scheduled; an item is a thing worth thinking about, with the reason
it is not done yet. When something here lands, move it to
[CHANGELOG.md](CHANGELOG.md) and delete it from this file.

Statuses: **evaluating** (worth doing, shape not settled), **planned** (agreed,
not started), **blocked** (waiting on hardware, upstream or a decision),
**parked** (deliberately not now).

## Branding and identity

- **Finish the rename.** The product name in the docs is K7BATKVM-Secure, but
  the internals still say espkvm: the CMake project and the `espkvm` binary, the
  component names, the MQTT base topic, and upstream URLs in the docs.
  The default mDNS hostname and Kconfig menu title are now K7BATKVM-Secure;
  the `X-ESP-KVM` request header is replaced by `X-K7BATKVM-Secure`, with the
  old header still accepted so existing scripts keep working.
  *Evaluating* - a full rename touches every component and every release
  artifact, so it wants doing once, deliberately, with the release tooling
  updated in the same change.
- **K7BAT console theme.** The console ships the upstream look with K7BAT logos.
  A K7BAT colour theme, splash and sign-in page. *Evaluating.*
- **A K7BAT product page and flasher.** The docs point at `espkvm.io/flash/`.
  A K7BAT-hosted flasher with `boards.json` for this fork, so a user never has
  to know the upstream site exists. *Evaluating.*

## Hardware

- **PoE P4 rev 3 on real hardware.** `boards/poe_p4_rev3.defaults` exists but
  nobody has run the image on that board. *Blocked* - needs the board.
- **A K7BAT-branded enclosure.** A case that fits the chosen board, the capture
  board and the ATX module, with the ports in a sane place. *Evaluating.*
- **Front-panel header adapter.** A small PCB that goes between the target's
  front-panel header and the optocoupler module, so ATX wiring is plug-in rather
  than four flying leads. *Evaluating.*
- **The 16 MB PSRAM parts.** Boards with an `NRW16` chip have not been tried;
  the frame buffers are sized for 32 MB. *Parked* until someone has one.

## Video and capture

- **1080p60.** The chip is short of the memory bandwidth for 1080p60 capture and
  encode at once on rev <3.0. *Blocked* on hardware.
- **A per-target video profile that also moves the codec.** Device profiles
  carry pointer, gamepad and video settings today; picking the codec with them
  would let a text-mode target run MJPEG cheaply and a desktop run H.264.
  *Evaluating.*
- **Screenshot from the H.264 stream without a re-encode.** Today a JPEG is
  taken from the encoder's output. *Parked* - it works, it is just not free.
- **A second capture source.** Two HDMI inputs, or HDMI plus a webcam, switched
  from the console. *Parked* - needs a board with two CSI ports.

## Virtual media and storage

- **Write-back caching for card uploads.** A 256 GB SDXC card mounted and served
  images but refused every write. A retry ladder with smaller blocks, and a
  clear "this card cannot be written" report before a user relies on it.
  *Evaluating.*
- **An on-device image library.** Keep a few small images (iPXE, memtest, a
  rescue ISO) in flash and offer them without a card. The 4 MB `rescue`
  partition is the start of this. *Evaluating.*
- **exFAT images over 4 GB from the browser.** The console sends such a file in
  2 GB parts; a resumable upload would survive a dropped connection.
  *Evaluating.*

## Console and UX

- **A layout editor.** Layouts are JSON today. A visual editor for a custom
  layout, with a key to pick and a live test. *Evaluating.*
- **A recording trimmer.** Cut a recording in the console before downloading it.
  *Evaluating.*
- **Multiple devices in one console.** A tab per device, so someone with three
  KVM boxes does not keep three browser windows open. *Evaluating.*
- **Offline console.** The service worker already serves a saved copy; a proper
  offline shell that says what it can and cannot do offline. *Parked.*

## Automation and integration

- **A Home Assistant add-on.** MQTT discovery exists; a packaged add-on with the
  entities pre-made would remove the manual step. *Evaluating.*
- **An Ansible/OpenTofu provider.** The REST API is complete enough for a
  provider that declares a device's settings. *Evaluating.*
- **Runbook conditions.** Runbooks can wait for a phrase today; `if` on a screen
  area, a power state or a variable would make them programs. *Evaluating.*
- **A K7BAT MCP server.** The agent-facing skill and MCP server live in
  `espkvm/skills` and `espkvm/mcp`; a fork-owned pair so an agent can drive a
  K7BAT device without the upstream projects. *Evaluating.*

## Security

- **A hardware-backed device identity.** The chip has no secure element; a
  certificate that cannot be copied off the flash would need one. *Blocked* on
  hardware.
- **Per-user accounts.** One admin, one viewer and a Redfish password today.
  Named users with roles would suit a shared lab. *Evaluating.*
- **Audit log of what was typed.** A recording carries keystrokes as subtitles
  already; a separate, tamper-evident log is a different thing. *Parked* -
  privacy-sensitive, needs a decision.

## Build, release and docs

- **A K7BAT release pipeline.** The upstream CI publishes to `fw.espkvm.io` and
  `espkvm.io`. This fork needs its own artifacts, its own signing key, and its
  own release notes generated from this changelog. *Planned.*
- **A build matrix for the K7BAT boards.** Only the boards actually used here,
  so a release does not carry images nobody flashes. *Evaluating.*
- **Screenshots in the README.** The docs are text and SVG; a few pictures of
  the console would carry more than a table. *Evaluating.*
- **A hardware compatibility matrix.** One table: board, chip revision, capture
  bridge, what was measured, what is untested. Partly in
  [docs/BOARDS.md](docs/BOARDS.md) and
  [docs/HARDWARE-NOTES.md](docs/HARDWARE-NOTES.md); a single generated table
  would be better. *Evaluating.*