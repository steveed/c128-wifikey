# C128 WiFiKey

A small board for the keyboard port of a Commodore 128D or 128DCR that types on the C128 from
anywhere: a web page, an AI over MCP, a program on a Mac, or a USB keyboard.  The computer's own
keyboard plugs into it and passes straight through, so nothing changes until something types.

![The WiFiKey board, revision 2](pcb/wifikey.png)

An ESP32-S3 drives a CH446Q analog crosspoint across the keyboard lines, so a key it closes is
the same to the C128 as a key pressed by hand: every key, SHIFT, CTRL and C= chords, RUN/STOP +
RESTORE, the cursor and function keys, and the CAPS LOCK and 40/80 lines.

- **Web page** at `c128-wifikey.local`: paste a listing (with tokens such as `{CLR}` and
  `{RED}`), key buttons, the locks, typing speed, and a line for any command.
- **MCP**: an AI client (Claude Code, for one) types on the C128 with tools such as
  `type_text` and `press_keys`.
- **USB keyboard**: a PC keyboard types live, mapped by symbol or by position, and remapped on
  the `/keymap` page, which draws both keyboards.
- **Setup from a phone**: a new WiFiKey runs its own network; join it, pick your Wi-Fi and set
  a password.
- **Updates over Wi-Fi** from this repo's releases, rolled back by themselves if a new build
  can't get back online.

## Getting started

1. **Flash it once over USB** (a new board is blank): the latest release's
   `c128-wifikey-full.bin` at 0x0 (`esptool --chip esp32s3 write-flash 0x0
   c128-wifikey-full.bin`), or `make build flash` from `firmware/`.
2. **Set it up from a phone.**  With no network saved it starts setup mode by itself (later,
   hold PAIR for 3 seconds).  Join the `C128-WiFiKey-XXXX` network; the setup page opens.  Pick
   your Wi-Fi, give its password and a password for the WiFiKey, and *Join*.
3. **Open `http://c128-wifikey.local/`** on any computer on that network and sign in with the
   WiFiKey's password.
4. **For MCP and scripts**, the page's *Access* panel shows the key they send:

   ```
   claude mcp add --transport http c128 http://c128-wifikey.local/mcp --header "Authorization: Bearer <key>"
   ```

   Changing the password makes a new key.

The firmware runs today on a revision 1 board, reworked for USB-C power
([pcb/README.md](pcb/README.md), *Power: USB-C only*), and on the devkit build, a DevKitC-1 and
a CH446Q on a breadboard ([bench/README.md](bench/README.md)).  Revision 2 is next to order; it
keeps revision 1's pins, so the same board build runs on both.

## What's here

| Folder | What |
|---|---|
| [firmware/](firmware/) | the ESP-IDF firmware: the core, web page, MCP, setup, USB keyboard and updates |
| [bench/](bench/) | the breadboard build: wiring, the console, the line protocol, the web page, MCP, the USB keyboard, tests |
| [pcb/](pcb/) | the board: generated schematic, layout, footprints and the JLCPCB order files |
| [case/](case/) | the printed two-piece case (OpenSCAD, STLs committed); still revision 1's, a case for revision 2 is to be done |
| [docs/](docs/) | the design and its decisions (`design.md`), and updates over Wi-Fi (`ota.md`) |

## Which C128

There are three C128s, and the WiFiKey is for the two with an external keyboard:

| Model | What it is | Keyboard | The WiFiKey |
|---|---|---|---|
| C128 (the flat or wedge 128) | all-in-one: the keyboard is the case | an internal connector, +5 V on pin 4 | doesn't fit: no DB25 for the splitter |
| C128D | plastic desktop, the flat C128's mainboard; a built-in 1571 drive on its own board | external, on a DB25 | fits; whether its DB25 carries +5 V on pin 4 hasn't been checked |
| C128DCR | metal desktop, a new mainboard that has the built-in drive's electronics on it too | the same external keyboard and DB25 | fits; pin 4 isn't connected, so no 5 V (measured 2026-12-15) |

The WiFiKey runs from its own USB-C, so the missing 5 V doesn't matter to it; where pin 4 does
have 5 V, the WiFiKey runs from that too, with no USB-C needed.  It has been
built and run on a 128DCR.  In these docs "the 128D" often means either desktop; lines about
power or measurements name the model.

Everything builds in containers (`docker-compose.yml`): ESP-IDF for the firmware, KiCad for the
board, OpenSCAD for the case.

The WiFiKey grew out of the [C128 LED keyboard](https://github.com/steveed/c128-led-keyboard),
a replacement C128 keyboard with an LED under every key, and shares its crosspoint
circuit and drivers.  Its history before the split is kept here.

## License

[CC BY-SA 4.0](LICENSE.md).
