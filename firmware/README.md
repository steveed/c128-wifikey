# WiFiKey firmware

ESP-IDF 5.4 project for the ESP32-S3.  It types on a C128 through the CH446Q crosspoint on the
keyboard lines, from four ways in that share one core (`main/core.c`): the serial console, the
web page, MCP for AI clients, and a USB keyboard.  It joins Wi-Fi from a phone (setup mode),
signs in with a password, and updates itself over Wi-Fi from this repo's releases.

It has two builds, which differ only in pins and the board's own parts (`main/pins.h`):

- **The devkit build** (`make build`): an ESP32-S3-DevKitC-1 and a CH446Q on a breadboard
  ([bench/README.md](../bench/README.md)).  App `c128-wifikey.bin`, in `build/`.
- **The board build** (`make build BOARD=wifikey`, and `BOARD=wifikey` on `flash`, `ota`,
  `menuconfig` and `clean` too): the WiFiKey board's pins and crosspoint order, its USB switch
  (USB-C or USB-A), the USB-A's power, the MODE button and the status light (`main/board.h`).
  Revision 1 and revision 2 boards have the same pins, so this build runs on both.
  App `c128-wifikey-board.bin`, in `build-wifikey/`.  Its own project name means an update
  for one build is refused by the other.

## Building

Nothing installs on the host except Docker Desktop and, for flashing, a Python venv with
`esptool` that the Makefile makes itself.

1. Install Docker Desktop and start it.
2. From this directory: `make build`.  The first run pulls Espressif's `espressif/idf` image
   (about 2 GB); later builds take under a minute with the ccache volume.  It writes
   `build/c128-wifikey.bin`.
3. Plug the devkit in by its **USB** port (the board: its USB-C).  `make flash` writes the bootloader, the partition
   table, a blank `otadata` and the app (`build/flash_args`).  If it doesn't enter download mode
   by itself, hold BOOT, tap RESET, let go of BOOT, then flash.
4. `make monitor` opens the console (screen, 115200; quit with ctrl-a then k).  `ctrl-] ?`
   lists the commands.

After the first USB flash, updates go over Wi-Fi: `make ota TOKEN=<key>`, the web page's
*Firmware* panel, or the `update` command ([docs/ota.md](../docs/ota.md)).  `make test` runs the
host tests in the container: the typist, the protocol, the USB key map and MCP.

`make menuconfig` opens ESP-IDF's configuration UI in the container; the settings that matter
are pinned in `sdkconfig.defaults`, so a fresh checkout builds the same.  Builds and the
toolchain live in the container so the host never drifts from CI; Docker Desktop on macOS can't
pass a USB device into a container, so flashing and the monitor run a host-side esptool.

## Releases

Pushing a tag `v*` runs `.github/workflows/firmware-release.yml`: it builds in
`espressif/idf:release-v5.4`, checks the build reports the tag as its version, and publishes
`c128-wifikey.bin` (the app, which `update` fetches; the name must stay) and
`c128-wifikey-full.bin` (the whole flash, for USB at 0x0), and the board build's
`c128-wifikey-board.bin` and `c128-wifikey-board-full.bin`.

## Files

| File | What |
|---|---|
| `main/main.c` | starts everything; the serial console (raw keys and `ctrl-]` commands) and the line protocol's transport |
| `main/core.c` | the command core: typing, keys held, locks, RESTORE and the typing settings, behind one lock so the ways in never interleave keys |
| `main/typist.c` | terminal bytes (letters, symbols, escape sequences, UTF-8 £ and π, listing tokens such as `{CLR}` `{RED}` `{CBM-A}` `{3 DOWN}`) to C128 keys and modifiers; no ESP-IDF calls, tested on the host |
| `main/proto.c` | the line protocol for programs (`ctrl-] p`): one command per line, `ok`/`err` replies; tested on the host |
| `main/keymap.h` | the C128's matrix in its own order: each key's legend and crosspoint |
| `main/ch446q.c`, `main/crosspoint_map.h` | the CH446Q's serial-mode driver, and which of its pins carries each C128 row and column |
| `main/locks.c` | SHIFT LOCK (the left-shift crosspoint held), CAPS LOCK and 40/80 (open-drain gates), saved in NVS; RESTORE sense and press |
| `main/pins.h` | the GPIO plans: the devkit build's and the board's |
| `main/board.c` | the board build's own parts: the USB switch and the USB-A's power, the MODE button, and the status light (colours in `main/board.h`) |
| `main/wifi.c` | Wi-Fi: joins the saved network as `c128-wifikey.local` (espressif/mdns), and setup mode's own network |
| `main/setup.c`, `main/web/setup.html` | setup mode: an open network of its own and a captive page to join Wi-Fi and set the password from a phone (PAIR held 3 s, or no network saved) |
| `main/web.c`, `main/web/index.html` | the web page and `POST /api/cmd` (protocol lines in, `ok`/`err` lines streamed back) |
| `main/web/keymap.html` | `/keymap`: the USB keyboard's map drawn as both keyboards; live keys on the `/api/live` WebSocket |
| `main/auth.c` | the key for the web page, `/api` and `/mcp`, made on first boot and kept in NVS, and the password that signs in for it (PBKDF2-SHA256, salted) |
| `main/mcp.c` | MCP (`POST /mcp`): JSON-RPC, the typing tools onto the core; tested on the host with ESP-IDF's cJSON |
| `main/usbkbd.c` | a USB keyboard (`ctrl-] U`, host mode): the USB host stack with hub support and Espressif's HID host driver, boot protocol |
| `main/hidmap.c` | the USB keyboard's maps (symbolic, positional) and the engine that turns each report into crosspoints; tested on the host |
| `main/ota.c` | updates over Wi-Fi: `POST /api/ota` uploads, `update` fetches the latest release, and a new app is kept only once it is back on Wi-Fi |
| `sdkconfig.defaults`, `partitions.csv` | ESP32-S3, 8 MB flash, the UART console with USB as a second output, two app slots and rollback |
| `tools/c128.py` | the protocol from the Mac (`make c128 ARGS='file game.bas'`): types a listing line by line, waiting for each `ok` |
| `tools/ultimate_mcp.py` | an MCP server for an Ultimate-II+ / II+L / Ultimate 64 (REST API): run PRGs, mount disks, reset, and `read_screen` to see the 40-column screen; standard library only |

The shared drivers (`ch446q.c`, `locks.c`, `keymap.h`, `typist.c`) started in the
[C128 LED keyboard](https://github.com/steveed/c128-led-keyboard)'s firmware, where the same
crosspoint circuit sits on the keyboard.
