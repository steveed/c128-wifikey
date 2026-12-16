# The WiFiKey: design

The plan the WiFiKey came from, first written in the [C128 LED keyboard](https://github.com/steveed/c128-led-keyboard)'s
repository and kept here with its history.  The WiFiKey has since been designed, built on a
breadboard and ordered (pcb/README.md).

The WiFiKey sits on the 128D's or 128DCR's keyboard line and types on the computer: from Wi-Fi
(its web page, MCP), from a Mac over USB-C, or from a USB keyboard on its USB-A.  The real
keyboard stays plugged in through the splitter and works as it always has.

Of the three C128s, the flat (wedge) C128 is all-in-one, its keyboard on an internal connector;
the 128D is a plastic desktop with the flat C128's mainboard, a built-in 1571 on a board of its
own, and an external keyboard on a DB25; the 128DCR is a metal desktop with a new mainboard that
takes in the drive's electronics too, and the same external keyboard.  The
WiFiKey is for the two desktops.  Below, "the 128D" means either one unless a line names the
DCR; the WiFiKey was built and tested on a 128DCR.

| Part | What it is | Power |
|---|---|---|
| WiFiKey | on a ribbon from a splitter in a 128D's or 128DCR's DB25 keyboard port: an ESP32-S3 and a copy of the rev 3 keyboard's crosspoint sheet (CH446Q, the RESTORE and lock-line FETs, 3.3 V regulator) | its USB-C, OR'd with the keyboard port's pin 4 where that has 5 V: the 128DCR's has none (measured 2026-12-15), and the 128D's is unchecked |
| Splitter | a passive board: male DB25 into the 128D, female DB25 for the keyboard, a 2x13 header for the WiFiKey's ribbon | none |

## Why a WiFiKey works

The C128 scans its keyboard by driving the matrix lines and reading them back.  The CH446Q
answers that scan by closing analog switches between lines, and holds that state on its own,
so the ESP32 only has to change it when a key goes down or up.  The C128 sees switches closing
between its matrix lines, the same as a key, so the WiFiKey and the real keyboard can type
side by side.

## WiFiKey hardware

Revision 2 (the user's direction, 2026-12-14): the WiFiKey is on a branch of the keyboard
line, not inline.  A small passive **splitter** plugs into the 128D's keyboard socket and takes
the keyboard; a standard 26-way IDC ribbon runs from its header to the WiFiKey's.  Every
assembled part is on the WiFiKey's top side.

```
  128D side             splitter                       keyboard cable
  socket  <== DB25 male [ J1 ]
                        [ J3 2x13 ] -- IDC-26 ribbon --> WiFiKey J2
                        [ J2 ] DB25 female <== keyboard plug
```

```
              north: J2 host header (right-angle 2x13)
        +---------------------------------------+
        |  CH446Q        power                  |== USB-C
 west   |                                       |   east
        |  MODE  LED     ESP32-S3     BOOT/PAIR |== USB-A
        +---------------------------------------+
              south: antenna over the edge, light pipe, buttons
```

Revision 1 (2026-11-27, ordered 2026-12-01) had the pass-through on the WiFiKey itself: a
solder-cup DB25 straddling each end of a 65 x 45 mm board, male to the computer and female for
the keyboard, the discretes on the bottom side.  It worked, but the two D-subs set the board's
length, the 25 through-lines between them made the routing the hardest part of the board,
assembly on both sides cost more, and JLCPCB found vias in pads (U8's solder wicked into them).
Routing it again with every part on top, the options compared were two right-angle headers
(86 x 46 mm), two upright headers back to back (52 x 66 mm), and one header with the
pass-through moved off the board (66 x 46 mm, the smallest and the easiest to route, then
66 x 38 with the header's box hanging off the edge); see
[pcb/README.md](../pcb/README.md).

### The splitter

- **J1: right-angle male DB25,** into the 128D's keyboard socket (female, on the computer's
  right side about halfway back), its jackscrew holes free for screws into the socket's posts.
- **J2: right-angle female DB25,** on the opposite edge, for the keyboard cable's male plug,
  so the keyboard plugs into the splitter exactly as it would into the computer.
- **J3: upright 2x13 box header** between them, for an IDC-26 ribbon to the WiFiKey.  Pin n is
  ribbon conductor n; odd pins carry D-sub 1-13, even pins 14-25, pin 26 is open: the LED
  keyboard's host-header order, so the same table (`HOST_PINS`) serves all three boards.
- **Pass-through:** all 25 pins straight through J1 to J2, +5 V and GND included, so a wired
  keyboard is powered as normal and works with the WiFiKey unplugged.  The CH446Q taps the
  lines in parallel through the ribbon, the way the rev 3 board's crosspoint sits on the
  host lines.
- **Board:** 56 x 44 mm, 2 layers, no assembly.  With pin 1 of all three connectors on the
  same side every line runs J1 to J3 to J2 in order, D-sub 1-13 on the top, 14-25 on the
  bottom, no vias.  The D shells are tied to each other, not to GND.
- **Instead of the splitter,** one 26-way ribbon with a male DB25, a 2x13 socket and a female
  DB25 pressed on does the same (pcb/README.md, *Instead: one ribbon, three connectors*).

### How it sits on the 128D

The splitter sticks straight out of the computer's right side, its female DB25 facing out to
the right for the keyboard cable.  The WiFiKey sits wherever its ribbon reaches, its header on
the north edge toward the ribbon, its USB ports east, and its status light and buttons on the
south edge.

### The WiFiKey board

- **Size:** 66 x 38 mm, 4 layers: F.Cu signals and every part, In1 a solid GND plane, In2 a
  solid +3V3 plane, B.Cu signals.
- **Host header: J2, a right-angle 2x13 box header** on the north edge, only its pin rows
  on the board and its box hanging off the edge, held by the case.  Keyed; through-hole,
  soldered by the builder.
- **No via in a pad:** a design rule keeps every via's hole off SMD pads (JLCPCB's standard
  vias are open holes).

### East and south

- **Two USB ports on the east edge** (decided 2026-11-27, moved from north in revision 2): a
  USB-C for the Mac and for flashing, and a USB-A for a USB keyboard.  Both can stay plugged
  in; a mode button picks which one the S3 talks to (see *USB: two ports, one switch* below).
  The USB-C powers the whole board, the CH446Q too (D2 into +5V_SYS), OR'd through F1 and D1
  with D-sub 4 for a computer that has 5 V there: the 128DCR's DB25 has none, unlike the flat
  C128's internal connector, and the 128D's is unchecked (pcb/README.md, *Power: USB-C, or pin 4
  where it has 5 V*).
- **Status light on the south edge: one SK6812 MINI behind a light pipe** (the user's choice,
  2026-11-27: simplest to make and cheapest).  It is the keyboard's own LED (LCSC C2886570,
  already in the BOM and stocked by JLCPCB), placed by the fab like any other part, and its
  colour shows power, Wi-Fi, mode and key activity.  The light pipe is part of the case: a short
  clear-printed rod, or a standard press-fit pipe in a hole above the LED.
  - **Data level: a 74AHCT1G125 buffer** (decided 2026-11-27), as on the keyboard (U4 there,
    LCSC C7484).  At 5 V the SK6812 wants its data above about 3.5 V and the ESP32 drives
    3.3 V; the AHCT input reads 3.3 V as high and drives the LED at a full 5 V.
- **Module: ESP32-S3-MINI-1** (decided 2026-11-27), the PCB-antenna version of the
  keyboard's S3-MINI-1U, chosen over a C3 because its USB can also host a USB keyboard.
- **Antenna:** over the south edge, away from the USB shells on the east and the header on
  the north, copper kept clear under it.
- **BOOT / PAIR button:** reachable through the case (a printed cap over a tact switch), the
  S3's BOOT button on IO0: held at reset it enters download mode; held for 3 seconds while
  running it starts setup mode (a network of its own and a page to join Wi-Fi).  The name is
  left from the keyboard pairing it was first meant for (*Set aside*, below).

### Case

- **WiFiKey:** a printed box round the board with openings for the header on the north
  side, the USB-C and USB-A on the east, and the buttons and light pipe on the south.  Plastic
  is fine for the radio.  The ribbon's socket takes the plugging force on the header, which is
  through-hole.
- **Splitter:** J1's flange screws to the 128D's socket; J2's takes the keyboard plug's
  jackscrews.  A cover over the board is optional.

## USB: two ports, one switch

The S3 has one USB transceiver: its USB is a device or a host, never both at once.  So the
WiFiKey has two ports and routes the S3 to one of them.

- **USB-C, device mode (the default):** the Mac app (USB serial) and flashing.  The port is
  only ever a device, so its CC pins carry plain 5.1 k pull-downs, as on the keyboard.
- **USB-A, host mode:** a USB keyboard.  Its 5 V comes through a current-limited power switch
  (about 500 mA), turned on in host mode only.
- **Both lie flat** (decided 2026-11-27): a right-angle USB-A beside the right-angle USB-C on
  the east edge, both opening the same way.  That keeps the
  clamshell low, and both cables leave together.
- **The switch:** a USB 2.0 analog switch chip routes the S3's D+/D- to one port or the
  other, so both can stay connected and the mode button toggles between them.
- **Mode button:** a second tact switch through the clamshell.  The status light shows the
  mode: for example cyan for the Mac and flashing, amber for the USB keyboard.  The mode is
  saved, and the simplest firmware saves it and restarts in the new mode, which takes under a
  second.
- **Flashing always wins:** holding BOOT / PAIR at reset puts the S3 into
  download mode on the USB-C, whatever mode is saved, so a bad setting can never stop a
  reflash.
- Considered and set aside: one USB-C that swaps roles (needs an adapter for a USB-A keyboard
  and a switched CC pull-up), and a separate USB-host chip (keyboard and Mac at once, but more
  parts and cost than the use needs).
## Typing from other sources

The WiFiKey does not care where key states come from: the C128 only sees switches closing
between its matrix lines.  So anything that can tell the WiFiKey's ESP32 "these keys are down"
can type on the computer: an app on a Mac or PC, a USB keyboard, or a script over MCP.

### How an app talks to it

- **USB serial:** the simplest.  The ESP32 shows up as a serial port, and the app sends
  commands such as `type 10 PRINT "HI"`, `press RETURN` or `hold SHIFT`.  The S3 has USB
  built in, so no extra chip is needed.
- **Wi-Fi:** a small TCP or WebSocket server on the ESP32, so the app works across the room
  with only a USB charger powering the WiFiKey.
- **A USB keyboard plugged straight in:** the S3's USB can act as a host and read a USB
  keyboard on the WiFiKey's USB-A, with no computer involved.  This is why the WiFiKey uses the
  S3 rather than a C3.

### What it is good for

- Pasting text: BASIC listings, or long commands typed from a file.
- A Mac's or PC's keyboard as the C128's keyboard: the app forwards key presses.
- Scripting: automated tests of software, reproducible key sequences, demos.
- Controls the C128's own keyboard lacks: RESTORE, CAPS LOCK and 40/80 are lines the WiFiKey
  drives, so the app can set them too.

### Limits

- **Typing speed:** the KERNAL reads the keyboard once per 60 Hz tick and buffers only 10
  characters.  A paste has to hold each key for about two ticks and release between repeated
  letters, so it types at about 15-25 characters a second at most.  Programs that read the
  matrix themselves (most games) see key presses directly.
- **Character mapping:** PETSCII becomes matrix keys plus SHIFT or C= combinations, including
  the graphics characters.  The WiFiKey's key map (`firmware/main/keymap.h`, from the keyboard's
  `gen_keymap.py`) has the C128's matrix.
- **Power:** on a 128DCR the WiFiKey runs from its USB-C alone, the DCR's keyboard port having
  no 5 V; where pin 4 has 5 V the ribbon powers it too.

### With a real keyboard as well

The C128's matrix is wired together, so the WiFiKey's switches and a real keyboard's switches
can sit on the same lines at once.

- **On a 128D or 128DCR:** the splitter passes the keyboard through, so the normal keyboard plugs into
  its female DB25.
- **On a flat C128:** the same circuit can sit on a small board at the internal keyboard
  header, alongside the stock keyboard.

Two keys pressed at once from the two sources can ghost, just as three keys on one keyboard
can.

### Firmware

Mostly the rev 3 firmware's CH446Q driver and crosspoint map, plus a command parser for the
app (firmware/README.md).


## Set aside: a wireless keyboard

The plan began as a way to use the rev 3 keyboard on a 128D without its cable: the keyboard
would send its key states over ESP-NOW to the WiFiKey (sequence numbers, a full-state resend
every few hundred milliseconds, every key released if the link went quiet), paired by pressing
PAIR and then RETURN, and run from a battery board in its case (one LiPo, a power-path charger,
a 5 V boost, two USB-C ports).

Set aside on 2026-12-16: a battery keyboard gains little for the charging, the cell and the
board it costs, and without the battery the keyboard still needs a power cable, so a radio
link removes no wires.  The WiFiKey hardware needs nothing for either: the ESP32's radio is the
one Wi-Fi uses, and PAIR is the setup button.  The full plan, with the battery safety notes,
the test module (Adafruit PowerBoost 1000C) and the pairing flow, is at commit 85feb29
(`git show 85feb29:docs/design.md`).
