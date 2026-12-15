# Wireless 128D / DCR: WiFiKey and battery board

The plan the WiFiKey came from, written in the [C128 LED keyboard](https://github.com/steveed/c128-led-keyboard)'s
repository, kept here with its history.  The WiFiKey has since been designed, built on a breadboard
and ordered (pcb/README.md); the keyboard's side, its radio link and the battery board are
still ideas.

A way to use the rev 3 keyboard with a 128D or 128DCR without the cable.  Nothing here is
drawn yet.  The rule that shapes it: **the keyboard board stays the same**.  Every build, flat
or 128D, wired or wireless, uses the one PCB; the wireless parts live in a WiFiKey and in a
battery board that is part of the case.

## The three parts

| Part | What it is | Power |
|---|---|---|
| Keyboard | the rev 3 board, unchanged; new firmware only | 5 V into its USB-C (J1) from the battery board |
| WiFiKey | on a ribbon from a splitter in the 128D's DB25 keyboard port: an ESP32-S3 and a copy of the rev 3 crosspoint sheet (CH446Q, the RESTORE and lock-line FETs, 3.3 V regulator) | its USB-C: the 128D's keyboard port has no 5 V |
| Battery board | in the keyboard's case: a LiPo, a power-path charger, a 5 V boost, two USB-C ports | its cell, or USB when plugged in |

The WiFiKey and the battery board are separate boards that know nothing of each other.  The
WiFiKey is powered by its own USB-C (the 128D's keyboard port carries no 5 V, measured
2026-12-15); the battery board only ever feeds the
keyboard.  The radio link between the keyboard and the WiFiKey is all they share, and either
can be built without the other: a WiFiKey with a wired keyboard, or a battery keyboard with a
WiFiKey on a second 128D.

## Why a WiFiKey works

The 128D scans its keyboard by driving the matrix lines and reading them back.  The CH446Q
answers that scan by closing analog switches between lines, and holds that state on its own,
so the keyboard only has to send "these keys are down" when something changes.  The WiFiKey
copies that into its own CH446Q.  A few milliseconds of radio delay is far shorter than the
time between the computer's scans.

**Link: ESP-NOW,** not Bluetooth.  No pairing stack, about 1-2 ms delivery, simple retries.

- Each change of key state carries a sequence number.
- A full-state resend goes out every few hundred milliseconds, so a lost packet cannot leave a
  key stuck down.
- If the link goes quiet, the WiFiKey releases every key.
- RESTORE, CAPS LOCK and 40/80 are sent as state like any other key; the WiFiKey drives those
  lines with its FETs, as the keyboard does today.

What a wireless build gives up: the WiFiKey powers up on its own, after the computer, and
there is no hard guarantee of zero latency.  Typing will not notice; joystick-style games on
the keyboard are worth a test.

## Battery board

Feeding the keyboard through its own USB-C keeps the keyboard unchanged and keeps USB data
for flashing.  The board has two USB-C ports.

### Basics: one cell and a boost

- **Boost, not buck.**  One lithium cell (a LiPo pouch or an 18650) sits between 4.2 V full and
  about 3.0 V empty, always below the keyboard's 5 V, so the board needs a boost converter
  (steps up), not a buck (steps down).  Two cells in series (7.4 V) would take a buck, but
  charging them from USB needs a balancing charger and a boost of its own.  One cell and a
  boost is the standard way.
- **Rough currents:** a boost is about 90 % efficient, so 1 A out at 5 V draws about 1.5 A from
  a 3.7 V cell.

### Safety rules for one lithium cell

- **Charge with a proper charger chip:** constant current, then constant voltage, stopping at
  exactly 4.2 V.  Never connect 5 V straight to a cell.
- **Charge current at or below the cell's rating,** usually 0.5-1 times its capacity (0.5-1 C):
  1 A is gentle for a 5000 mAh pack.
- **Cells with a built-in protection board.**  Most pouch cells sold with wires have one: it
  cuts the cell off on overcharge, over-discharge, overcurrent and short circuit.
- **Temperature:** no charging below about 0 C or above about 45 C.  Better chargers read a
  thermistor on the pack.
- **Mechanics:** a pouch cell must not be punctured, crushed or squeezed, and needs a little
  room to swell with age.  A printed tray with soft padding is the usual fix.
- **Connector polarity:** JST-PH battery plugs are wired with opposite polarity by different
  sellers.  Check every pack with a meter before plugging it in.

### Step 1: measure

Before choosing the cell or the boost, run the keyboard from USB through an in-line USB power
meter (a USB-A to USB-C type with a current display, about 15 USD) and note its draw with the
LEDs off and idle, while typing, and with the LEDs at a usual brightness.  Those numbers set the
battery size and the boost rating, and show whether a low-load auto-off (below) would bite.

### Step 2: test with an off-the-shelf module

**Adafruit PowerBoost 1000C** (Adafruit product 2465, about 20 USD; stocked by Jameco and The
Pi Hut, among others, when checked on 2026-11-27).  It is built the way the final board is: a
Microchip MCP73871 power-path charger feeding a TI TPS61090 5 V boost.  It switches to USB power
whenever USB is plugged in, so the keyboard runs from a charging pack.

- **Output:** a USB-A socket at 5 V, about 1 A continuous, into the keyboard's J1 with an
  ordinary USB-A to USB-C cable.  Charging is from its micro-USB input, up to 1.8 A.
- **Limits:** 1 A rather than 2 A, so set the firmware's LED current cap to about 600-700 mA
  while testing on it.  No USB data pass-through: flash the keyboard by plugging it into the Mac
  directly.  Keep the cell connected: it absorbs the load spikes.
- **Cell:** a protected LiPo with a JST-PH plug of Adafruit's polarity (Adafruit's own packs are
  the safe choice; check any other with a meter), about 2500 mAh for tests.
- **Other candidates found:** Pimoroni's MP2636 module (2.5 A charge and boost, but whether it
  powers the load while charging needs checking in its datasheet); Adafruit's bq25185 board
  (power path, but 1 A out and a 6-hour charge timer); SparkFun's boards (600 mA, or no power
  path).
- **The catch with cheap modules and power banks:** many switch themselves off when the load
  falls below roughly 50-100 mA, which a keyboard with its LEDs off can.  The PowerBoost 1000C
  does not do this.

### Step 3: the final board

A power-path charger and a separate 5 V boost, as on the PowerBoost 1000C, with the two USB-C
ports below.  Candidates: TI's BQ24074 or Microchip's MCP73871 for the charger, and a boost
such as TI's TPS61023 or TPS61088, sized from the step 1 numbers.  An all-in-one power-bank
chip (Injoinic's IP5306, as in M5Stack devices) is cheaper and smaller, but has the low-load
auto-off to work around.

### Port 1: on the outside of the case (charge and data in)

- **CC:** 5.1 k pull-downs (Rd), like the keyboard's R3 and R4, so a charger or PC supplies power.
- **VBUS:** into a **power-path charger**, not a plain charger.  With USB plugged in it runs
  the keyboard straight from USB and charges the cell with what is left; unplugged, the boost
  converter takes over with no gap.  Without power path the keyboard either shuts off or fights
  the charger while charging.  TI's BQ24074 and Microchip's MCP73871 are chips of this kind;
  check the chosen part's current limits against the LED load.
- **D+/D-:** straight through to port 2.  Full-speed USB (12 Mbps) is fine through two
  connectors and a short cable, so the one outside port does everything: charging, flashing
  the ESP32, USB keyboard mode and the console.

### Port 2: inside the case (power out to the keyboard's J1)

- **CC:** pull-ups (Rp), so this port is a source; the keyboard's 5.1 k pull-downs already make
  it a proper sink.
- **VBUS:** the power-path output, boosted to 5 V on battery, about 2 A for the LED peaks.  It
  enters the keyboard through D2, as USB power does today.
- **Cable:** a short USB-C to USB-C cable, or a right-angle plug if the two boards sit close.

### Other connections and settings

- **J4 stays available (decided 2026-11-27).**  The keyboard's 3-pin UART header (TX, RX,
  GND) is already on the board and is left as it is.  A battery board can use it later for two
  messages: the battery board reports its charge level, so the firmware can show it and warn
  when low; and the keyboard asks to be turned off after a long idle, with a power button on
  the case to turn it back on.  Until then J4 is the development console.  No keyboard change
  is needed either way.
- **LED current on battery:** the firmware's LED current cap should come down on battery,
  whatever the boost is rated for.  The firmware cannot see the source by itself; the J4 link
  or a lower LED setting in wireless mode covers it.
- **Idle drain:** the keyboard's LED power switch ([docs/led-power-switch.md](https://github.com/steveed/c128-led-keyboard/blob/main/docs/led-power-switch.md)) cuts the ~90 mA the dark
  LEDs draw, which leaves the ESP32 and its radio.  Roughly, with the LEDs off a 5000 mAh cell
  lasts several days of normal use; with the LEDs lit at a modest level, 6-10 hours.
- **Space:** the printed 128D case has about 31 mm of height at the rear, which fits a flat
  5000 mAh or larger pack.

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
  The USB-C powers the whole board, the CH446Q too (D2 into +5V_SYS): the 128D's DB25 has no 5 V
  on D-sub 4, unlike the flat C128's internal connector (pcb/README.md, *Power: USB-C only*).
- **Status light on the south edge: one SK6812 MINI behind a light pipe** (the user's choice,
  2026-11-27: simplest to make and cheapest).  It is the keyboard's own LED (LCSC C2886570,
  already in the BOM and stocked by JLCPCB), placed by the fab like any other part, and its
  colour shows power, link and key activity.  The light pipe is part of the case: a short
  clear-printed rod, or a standard press-fit pipe in a hole above the LED.
  - **Data level: a 74AHCT1G125 buffer** (decided 2026-11-27), as on the keyboard (U4 there,
    LCSC C7484).  At 5 V the SK6812 wants its data above about 3.5 V and the ESP32 drives
    3.3 V; the AHCT input reads 3.3 V as high and drives the LED at a full 5 V.
- **Module: ESP32-S3-MINI-1** (decided 2026-11-27), the PCB-antenna version of the
  keyboard's S3-MINI-1U, chosen over a C3 because its USB can also host a USB keyboard.
- **Antenna:** over the south edge, away from the USB shells on the east and the header on
  the north, copper kept clear under it.
- **Pairing button:** reachable through the case (a printed cap over a tact switch).  It
  can be the S3's BOOT button on IO0: held at reset it enters download mode, pressed while
  running it starts pairing, so one switch does both.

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
  the north edge, both opening the same way, toward the rear of the C128.  That keeps the
  clamshell low, and both cables leave together.
- **The switch:** a USB 2.0 analog switch chip routes the S3's D+/D- to one port or the
  other, so both can stay connected and the mode button toggles between them.
- **Mode button:** a second tact switch through the clamshell.  The status light shows the
  mode: for example cyan for the Mac and flashing, amber for the USB keyboard.  The mode is
  saved, and the simplest firmware saves it and restarts in the new mode, which takes under a
  second.
- **Flashing always wins:** holding BOOT (the pairing button) at reset puts the S3 into
  download mode on the USB-C, whatever mode is saved, so a bad setting can never stop a
  reflash.
- Considered and set aside: one USB-C that swaps roles (needs an adapter for a USB-A keyboard
  and a switched CC pull-up), and a separate USB-host chip (keyboard and Mac at once, but more
  parts and cost than the use needs).

## Pairing

The user's flow (2026-11-27): press the WiFiKey's pairing button, its light blinks, then press
RETURN on the keyboard.

1. **The button opens pairing** for about 30 seconds.  The status light blinks, and the
   WiFiKey broadcasts a "pairing open" beacon over ESP-NOW.
2. **The keyboard answers at the next RETURN** (or keypad ENTER).  A keyboard that hears the
   beacon sends a pairing request instead of the key.  The first request wins.
3. **Both sides store each other** (the other's MAC address and a shared ESP-NOW encryption
   key, in NVS), so they find each other after a power cycle.  The WiFiKey's light goes solid,
   and the keyboard can flash its own LEDs to confirm.
4. **The RETURN is not typed:** it is swallowed by the pairing, so the C128 never sees it.

Pairing again replaces the stored partner.  A timeout with no RETURN closes pairing and
leaves the old pairing in place.

## The WiFiKey on its own

The WiFiKey does not care where key states come from: the C128 only sees switches closing
between its matrix lines.  So anything that can tell the WiFiKey's ESP32 "these keys are down"
can type on the computer: the keyboard over ESP-NOW, or an app on a Mac or PC.

### How an app talks to it

- **USB serial:** the simplest.  The ESP32 shows up as a serial port, and the app sends
  commands such as `type 10 PRINT "HI"`, `press RETURN` or `hold SHIFT`.  The S3 has USB
  built in, so no extra chip is needed.
- **Wi-Fi:** a small TCP or WebSocket server on the ESP32, so the app works across the room
  with only the C128 powering the WiFiKey.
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
- **Power:** the WiFiKey runs from its USB-C alone; the 128D's keyboard port has no 5 V.

### With a real keyboard as well

The C128's matrix is wired together, so the WiFiKey's switches and a real keyboard's switches
can sit on the same lines at once.

- **On a 128D:** the splitter passes the keyboard through, so the normal keyboard plugs into
  its female DB25.
- **On a flat C128:** the same circuit can sit on a small board at the internal keyboard
  header, alongside the stock keyboard.

Two keys pressed at once from the two sources can ghost, just as three keys on one keyboard
can.

### Firmware

Mostly the rev 3 firmware's CH446Q driver and crosspoint map, plus a command parser for the
app and the ESP-NOW receiver for the keyboard.

## On the Commodore

None of this is used on a wired build.  The keyboard runs from J2's +5V_KB as now, and its
USB-C still works for flashing.

## Open questions

- The battery board's charger and boost parts, chosen from the step 1 measurements: compare
  current limits, quiescent draw and JLCPCB stock.
- The USB parts: which analog switch, and which current-limited power switch for the USB-A.
