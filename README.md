# K7BATKVM-Secure

An open IP-KVM on the **ESP32-P4**. It captures the target machine's HDMI, and
presents itself back to that machine as a USB keyboard, mouse and disk - so you
can see its screen and drive it from a browser, from anywhere on the network,
without a monitor, a keyboard or a seat in front of it.

K7BATKVM-Secure is a fork of [espkvm](https://github.com/espkvm/espkvm), which
in turn grew out of jrowny/p4kvm. The capture driver and the CSI-bridge
programming are inherited; everything else has been rewritten. This fork adds
K7BAT branding, board defaults and a bundled web console - see
[CHANGELOG.md](CHANGELOG.md).

```
target PC --HDMI--> TC358743 capture board --CSI ribbon--> ESP32-P4
                                                               |
target PC <--USB (keyboard, mouse, disk)-----------------------+
                                                               |
your browser <--HTTPS / WebSocket------------------------------+
```

## What it does

- **See the screen.** MJPEG for anything, H.264 for a small fraction of the
  bandwidth (needs HTTPS in the browser). The picture follows the target's
  resolution changes.
- **Drive the machine.** Keyboard, absolute and relative mouse, media keys,
  a gamepad for consoles, and a phone or tablet as a touch trackpad.
- **Boot it from a disk image.** Virtual media serves an ISO or a disk image to
  the target over USB, from the microSD card or from a small image in flash.
- **Reach it when it is broken.** ATX power and reset, Wake-on-LAN, HDMI-CEC,
  the target's serial console, and its kernel log over the network.
- **Watch it while nobody is looking.** Screen areas, watched phrases,
  a dashcam that keeps the last minutes, timelapse, and a text screen read as
  text.
- **Automate it.** Macros, runbooks that wait for words on the screen,
  a cron scheduler, Home Assistant over MQTT, and a REST API for everything.
- **Keep it safe.** HTTPS with a certificate the device issues itself, two-factor
  sign-in, a view-only login, a viewing token for dashboards, and a physical
  password reset.

Every feature reports whether it is compiled in, whether the hardware supports
it, and whether it is switched on. A control the hardware cannot support is
shown disabled with the device's own reason, not hidden and not left to fail.

## What you need

| | |
|---|---|
| **A board** | An ESP32-P4 board with **32 MB PSRAM**, **16 MB flash**, a MIPI-CSI connector, USB OTG-HS, and a way onto the network. The default build is the **Waveshare ESP32-P4-ETH** (chip rev v1.3). |
| **A capture board** | A **TC358743** HDMI-to-CSI bridge - a Geekworm C790, a Waveshare HDMI to CSI Adapter, or similar. The Waveshare P4-ETH uses the 22-pin 0.5 mm connector. |
| **A ribbon** | CSI ribbon between the two boards (the C790 ships with a 15-pin and a 22-pin one). |
| **Cables** | HDMI from the target, and a USB cable from the board's OTG-HS port to the target. On the P4-ETH that port is a 4-pin **MX1.25 header**, so it needs an MX1.25-to-USB-A cable - the USB-C socket next to it is only the serial bridge. |
| **A microSD card** | Optional. Needed for virtual media, recordings and screenshots. A small, well-tested SDHC card (16-32 GB) is more reliable than a large or fast one. |
| **ATX wiring** | Optional. An optocoupler module presses the target's power and reset buttons and senses the power LED. See [docs/wiring.md](docs/wiring.md). |

The full list of boards that have run this firmware, what rules a board out, and
the parts that go with it is in [docs/BOARDS.md](docs/BOARDS.md). New board
support is [docs/PORTING.md](docs/PORTING.md).

## Quick start

### 1. Flash the board

You do not need to build anything. Download the merged image for your board from
the releases page and write it to the board - either from the browser at
**https://espkvm.io/flash/** (Chrome or Edge, nothing to install), or with
esptool:

```sh
esptool --chip esp32p4 -p /dev/ttyACM0 -b 921600 write-flash 0x0 \
  espkvm-<version>-<board>-merged.bin
```

Plug the board's **USB-C** into your computer for flashing. The MX1.25 OTG
connector is what later goes to the target - it is not used for flashing.

**Mind the chip revision.** An image built for ESP32-P4 rev <3.0 will not start
on a rev 3.x chip, and the other way round. Boards that ship as both have a
`-rev3` file next to the plain one. To find out which you have:

```sh
esptool --chip esp32p4 -p /dev/ttyACM0 chip-id
```

`revision v3.x` takes the `-rev3` file; anything lower takes the plain one.

Full detail, including the browser flasher, the drivers, and how to verify a
download against its signature, is in [docs/FLASHING.md](docs/FLASHING.md).

### 2. Connect it

- **Ethernet** to your network (or leave it - a board with a WiFi co-processor
  opens its own setup hotspot after twenty seconds: join **K7BATKVM-Secure-xxxx**
  and open `http://192.168.4.1/`).
- **HDMI** from the target machine into the capture board.
- The **OTG cable** from the board to the target's USB port.

### 3. Sign in

Open **https://k7batkvm-secure.local/** and sign in as **admin / admin**. The console
will not go any further until that password is changed.

The device is its own certificate authority, so the browser warns you the first
time. Clicking through is enough to sign in and watch the picture, but H.264,
the keyboard and the mouse need a *trusted* secure context: download the CA from
**Settings &rarr; Security &rarr; Download CA certificate** (or
`http://k7batkvm-secure.local/cert.pem`) and import it as a trusted authority. Then reach
the device by name, at `https://k7batkvm-secure.local`.

Setting the password closes the open hotspot, so the same form asks where the
device goes next: the network cable, your WiFi, or its own hotspot with a
password you choose.

More on certificates, IPv6, VPNs and the safety net that undoes a bad network
change is in [docs/SETUP.md](docs/SETUP.md).

## The web console

The console is a Vue 3 single-page app served from the device as one gzipped
file of about 70 KB, with no external fonts, scripts or requests - it has to
work on a network with no way out.

| | |
|---|---|
| **The picture** | MJPEG or H.264, full screen, picture-in-picture, and a "Click anywhere" engage mode |
| **Input** | Keyboard, absolute/relative mouse, media keys, gamepad, on-screen keyboard, touch trackpad |
| **Panels** | Recordings, screenshots, virtual media, screen areas, profiles, diagnostics, live log |
| **The bar** | Up to 8 buttons: a key, a chord, a macro or a runbook, kept on the device |
| **Keys** | `F` full screen, `I` `M` `A` `R` panels, `?` the key list, `Ctrl+K` / `Ctrl+Shift+P` the command palette |
| **Status** | The dot next to "Online" says whether frames are arriving; the tab title and icon show "No signal" or "Unreachable" |
| **Languages** | English built in; other languages are JSON files, each viewer picks their own, and the device can keep one for everyone - see [docs/TRANSLATING.md](docs/TRANSLATING.md) |

While the target has control, every key goes to the target and `Esc` gives it
back. Alt+Tab, Ctrl+W and the Windows key reach the target in Chrome and Edge
when the page is full screen with the keyboard lock on.

## Settings worth knowing

Everything lives under **Settings** in the console. The ones people look for
first:

- **Video &rarr; Stream codec** - `mjpeg` or `h264`. If the picture never starts,
  set `mjpeg`: it is plain HTTP and does not need a trusted certificate.
- **Video &rarr; VNC server** - a VNC server for TigerVNC and Remmina, off by
  default, with its own password.
- **Security &rarr; Two-factor sign-in** - a TOTP app, with eight recovery codes.
- **Security &rarr; View-only sign-in** - a password for the user `viewer`, who
  can watch and read but not touch.
- **Security &rarr; Agent REST API** - off by default; without it the keyboard,
  pointer, gamepad, serial and snapshot endpoints answer 403.
- **Security &rarr; Redfish** - a small Redfish server for server-management
  tools, off by default, with its own password.
- **Storage** - virtual media, and which image the target sees.
- **Network &rarr; Safety net** - on by default: a network change goes on trial
  for 10 minutes and is put back if the device cannot still reach the network.
- **System &rarr; Updates** - check for and install a published build in one
  click; off by default.
- **VPN** - WireGuard or native Tailscale, off by default.

## Reaching it from outside

Two VPNs are built in, in **Settings &rarr; VPN**:

- **Tailscale** needs no port forward, no gateway and no VPS. Turn it on with
  the key field empty, approve the device in your browser, and it answers at its
  tailnet address or MagicDNS name. With **Trusted certificate (Let's Encrypt)**
  on, it also gets a real certificate for its tailnet name, so any browser on
  the tailnet trusts it with nothing imported. A self-hosted Headscale server
  works too.
- **WireGuard** is a split tunnel: the device makes its own key and shows the
  public half to register on your hub.

Only one may be active at a time - enabling one clears the other.

## Updating

Updates are installed from the console, so the cable is only needed if something
goes badly wrong. There are two app slots with automatic rollback: an image that
fails to come up puts the device back on the one that worked, and four crashes
in a row without one boot staying up do the same. That matters here, because
this is often the only way to reach the machine it is attached to.

Turn on **Settings &rarr; System &rarr; Updates &rarr; Offer firmware updates**
and the console tells you when a newer build is out. The browser does the
fetching - the device never reaches the internet on its own.

## API

Everything the console does is available over HTTP and two WebSockets, so a
dashboard, a script or an AI agent can drive the device. Sign in once for a
session cookie, then:

```sh
curl -sk -c jar -H 'Content-Type: application/json' \
  -d '{"user":"admin","password":"..."}' https://k7batkvm-secure.local/api/v1/auth/login
curl -sk -b jar https://k7batkvm-secure.local/api/v1/system/info
```

POST, PUT and DELETE must say they are meant, with a JSON body or the header
`X-K7BATKVM-Secure: 1`. The full endpoint list is in [docs/API.md](docs/API.md).

## If it does not work

[docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) covers the six things that
account for most of it, each with a way to tell it apart from the others. The
two most common:

- **The target never sees a keyboard or a mouse** - the cable is in the serial
  port, not the OTG port. On the Waveshare P4-ETH that is the MX1.25 header.
- **The keyboard does not work, or the picture never starts** - the certificate
  is not trusted, so the browser refuses the WebSocket. Set the codec to `mjpeg`
  to confirm, then install the CA.

## Building from source

ESP-IDF **6.1** is required.

```sh
. tools/env.sh                 # ESP-IDF 6.1 env for esp32p4 (installs via tools/install-idf.sh)
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
idf.py menuconfig              # settings live under the "K7BATKVM-Secure" menu
```

`sdkconfig` is gitignored; defaults come from `sdkconfig.defaults` plus Kconfig.
Board pins are Kconfig options under **menuconfig &rarr; K7BATKVM-Secure**. Other boards
are built from overlays in [boards/](boards/README.md), each into its own build
directory.

The web console lives in [web/](web/README.md). **After changing anything under
`web/`, rebuild it and then rebuild the firmware** so the new bundle is embedded:

```sh
cd web
npm run typecheck
npm run build        # writes ../components/kvm_web/assets/index.html.gz
```

[AGENTS.md](AGENTS.md) has the layout, the conventions and the hard-won gotchas.

## Documentation

| | |
|---|---|
| [docs/BOARDS.md](docs/BOARDS.md) | Every board it runs on, the capture boards, and the extras |
| [docs/FLASHING.md](docs/FLASHING.md) | Flashing, revisions, and checking a download |
| [docs/SETUP.md](docs/SETUP.md) | Certificates, the network, VPNs, the first sign-in |
| [docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md) | What works, in detail, and how each part does it |
| [docs/API.md](docs/API.md) | Every endpoint and WebSocket |
| [docs/SCRIPTS.md](docs/SCRIPTS.md) | The macro and runbook language |
| [docs/NOTIFICATIONS.md](docs/NOTIFICATIONS.md) | Telegram, Web Push, ntfy, webhooks |
| [docs/wiring.md](docs/wiring.md) | ATX power, buttons, KVM switches, serial console |
| [docs/TROUBLESHOOTING.md](docs/TROUBLESHOOTING.md) | When it does not work |
| [docs/HARDWARE-NOTES.md](docs/HARDWARE-NOTES.md) | What was measured, and what turned out to be false |
| [docs/PORTING.md](docs/PORTING.md) | Bringing it up on another ESP32-P4 board |
| [docs/TRANSLATING.md](docs/TRANSLATING.md) | Translating the console |
| [CHANGELOG.md](CHANGELOG.md) | What changed, release by release |
| [FUTURE.md](FUTURE.md) | Features and ideas being evaluated |

## Licence

Apache-2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).