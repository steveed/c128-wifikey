# The WiFiKey's board

A small board on a branch of a 128D's or 128DCR's keyboard line: a passive splitter (`pcb/splitter/`)
plugs into the 128D's keyboard socket and passes the keyboard straight through, and an IDC-26
ribbon runs from its header to this board's.  An ESP32-S3 on the board drives a CH446Q
crosspoint on the host lines, so keys can come from Wi-Fi (the web page, MCP), from a Mac over USB-C, or from a
USB keyboard (USB-A).  The plan and every decision behind it are in
[docs/design.md](../docs/design.md).

Status: **revision 2, being finished.**  Every assembled part is on the top (single-sided
assembly), no via sits in a pad, and the two DB25s are gone for the one host header.  The
schematic is generated and ERC-clean; the board is placed and routed, DRC-clean and matching
the schematic, except the USB-C's D+ A6/B6 tie at J1, left for hand routing (as on revision 1).

Revision 1 was ordered from JLCPCB, assembled, on 2026-12-01 (as `c128-dongle`, the board's
name then; its files are at commit 9547acd): DB25s straddling the west and east edges, the
discretes underneath, vias in pads.  JLCPCB flagged U8 (the USB-A's ESD array): its pads had
vias in them, and reflow solder wicked down the open holes and starved the joints.  Reworked for
USB-C power (*Power: USB-C only*, below), a revision 1 board runs the firmware's board build:
the two revisions have the same ESP32 pins.

The breadboard version from the bench parts (a devkit and a CH446Q on its adapter, on a ribbon
to the 128D's DB25) runs the firmware today; wiring and tests are in
[bench/README.md](../bench/README.md).

![Revision 2, rendered by `make render`](wifikey.png)

The case for revision 2 is still to be done: `case/` holds revision 1's, built round the two
DB25s.

## Files

| File | What |
|---|---|
| `pcb/tools/gen_sch.py` | writes the schematic: `c128-wifikey.kicad_sch`, `mcu.kicad_sch`, `host.kicad_sch`, the project symbol library and both library tables |
| `pcb/c128-wifikey.kicad_sch` | root sheet |
| `pcb/mcu.kicad_sch` | ESP32-S3-MINI-1, USB-C and USB-A behind the CH442E switch, the SY6280AAC USB-A power switch, the 5 V entry and the 3.3 V LDO, status LED, buttons, UART pads |
| `pcb/host.kicad_sch` | the keyboard's crosspoint circuit (CH446Q, lock-line and RESTORE FETs, sense diode, LED buffer) and the host header |
| `pcb/c128rev3.kicad_sym`, `pcb/sym-lib-table` | project symbols: CH446Q, CH442E, SY6280AAC |
| `pcb/fp-lib-table` | the keyboard's footprint library (for the USB-C) and `wifikey.pretty` |
| `pcb/tools/gen_board.py` | writes `c128-wifikey.kicad_pro` and `.kicad_dru` from the keyboard's (same rules, the WiFiKey's sheets and power nets), and once a 4-layer board with its outline; it will not overwrite the board |
| `pcb/c128-wifikey.kicad_pro`, `.kicad_dru`, `.kicad_pcb` | the project, its rules (J1's pegs, U5's pad gap, no via in an SMD pad), and the board (hand-edited from here: F8 brings the parts in) |
| `pcb/tools/gen_splitter.py` | writes the splitter: `pcb/splitter/c128-splitter.kicad_sch`, `.kicad_pro` and `.kicad_pcb`, placed and routed |
| `pcb/splitter/` | the splitter: a right-angle male DB25, a 2x13 header and a right-angle female DB25 on a 2-layer board |
| `pcb/wifikey.pretty/` | the USB-A (JLCPCB's own C8328 footprint, via easyeda2kicad 1.0.1, checked against the datasheet; peg holes made non-plated, shell pads named SH) |

## The schematic is generated

```
docker compose run --rm -e KICAD_SYMBOLS=/usr/share/kicad/symbols kicad python3 pcb/tools/gen_sch.py
```

Change the script, not the sheets: every run rewrites them.  The host side is the LED
keyboard's circuit, called rather than redrawn: the script imports `rev3_sch.py` (the
[C128 LED keyboard](https://github.com/steveed/c128-led-keyboard)'s schematic generator, copied here) and runs its `crosspoint_core()`, so the CH446Q, the FETs, the sense diode and the LED buffer are the same
parts, references and nets on both boards, on the same ESP32 pins.  The host header takes the
keyboard's `HOST_PINS` table as it is: the LED keyboard has the same 2x13 header.

## The splitter

```
docker compose run --rm -e KICAD_SYMBOLS=/usr/share/kicad/symbols kicad python3 pcb/tools/gen_splitter.py --force
docker compose run --rm -e KICAD_CLI=kicad-cli kicad python3 pcb/tools/fab.py pcb/splitter/c128-splitter.kicad_pcb
```

A 56 x 44 mm 2-layer board, nothing on it for the fab to place:

- **J1,** a right-angle male DB25 on the north edge, into the 128D's keyboard socket;
- **J2,** a right-angle female DB25 on the south edge, for the keyboard's plug;
- **J3,** an upright 2x13 box header between them, a ready-made IDC-26 socket-to-socket ribbon
  to this board's J2.

Every D-sub pin runs J1 to J2 straight through, and J3 taps each in `HOST_PINS` order (pin n
is ribbon conductor n, odd pins D-sub 1-13, even pins 14-25, pin 26 open).  Pin 1 of all three
connectors is on the east, so each row keeps its order and the generator draws the lines
itself: D-sub 1-13 on F.Cu, 14-25 on B.Cu passing between the other row's pads, no vias.  The
two D shells are tied to each other only (SHIELD).  `--force` rewrites the board; without it
only the schematic and project are.

The D-subs are KiCad's `DSUB-25_*_Horizontal_P2.77x2.84mm_EdgePinOffset9.90mm_Housed_MountingHolesOffset11.32mm`:
pins 9.9 mm and 12.74 mm from the board edge, mounting holes 11.32 mm from it, 47.1 mm apart.
Check a part's drawing against those before buying; KiCad has other offsets
(`EdgePinOffset7.70mm`, `9.40mm`, `14.56mm`) if the parts at hand differ, and the generator
takes the footprint name and the edge offset (`EDGE`) at the top.

### Instead: one ribbon, three connectors

The same wiring as a cable: one length of 26-way ribbon with three IDC connectors pressed on,
in any order along it, a **male DB25** for the 128D, a **female DB25** for the keyboard and a
**2x13 socket** for J2.  The red stripe goes to pin 1 of each.  A DB25 IDC connector puts the
odd conductors on D-sub 1-13 and the even ones on 14-25, the order `HOST_PINS` is written in,
but takes only 25: cut conductor 26 back from under each DB25 before pressing it.

## The board

- **Outline:** 66 x 38 mm, 1 mm corners.  North: J2, the host header, a right-angle 2x13 box
  header with only its two pin rows on the board (the outer row 1.4 mm from the edge) and its
  box hanging about 9 mm off the edge: the case holds the box, so the ribbon's plugging force
  is not on the joints alone.  With the box on the board the outline was 66 x 46.  East: J1 USB-C and J4 USB-A.  South: the ESP32's antenna
  over the edge, MODE and the status LED west of it, BOOT / PAIR east.
- **Single-sided assembly:** every part JLCPCB places is on F.Cu, so one SMT side to pay for.
  The passives use KiCad's standard 0603 and 1206 pads, not the LED keyboard's hand-solder ones.
- **No via in a pad:** the rule `no via in an SMD pad` (`.kicad_dru`, from `gen_board.py`) keeps
  every via's hole 0.15 mm from any SMD pad, its own net's included.  JLCPCB's standard vias
  are open holes; a via-in-pad needs the paid epoxy-filled and capped process.
- **Stackup:** the standard four: F.Cu signals and the parts; In1.Cu a solid GND plane; In2.Cu
  a solid +3V3 plane; B.Cu signals.  The +5 V rails run as 0.5 mm tracks.  (Revision 1 had to
  give In2 to signals: with the 25 DB25 through-lines on the board, 21-28 nets would not route
  on two signal layers.  Without them, two are enough.)  160 vias, 0.6/0.3 mm but for one 0.8/0.4; tracks
  0.15 mm and up: JLCPCB's standard tier.
- **Plane taps:** every SMD pad on GND or +3V3 drops to its plane through its own short stub
  and via (the longest 5.6 mm, the ESP32's GND pads sharing a via three or four at a time),
  not through tracks to its neighbours.
- **Placement and routing:** revision 1's board with every part moved to the top and J3 taken
  out, re-placed by KiCadRoutingTools' placer (the `krt` service in `docker-compose.yml`) with
  the connectors, ESP32, buttons and LED fixed at their edges, then routed by its router:
  the GND and +3V3 pours on In1 and In2 (`route_planes.py`), `route_diff.py` for the USB pairs,
  `repair_planes.py` for the pads' taps into the planes, then `route.py` for the rest with the
  plane nets left out (`--nets '*' '!GND' '!+3V3'`; with them in, it wires GND pad to pad on
  the surface, a track being cheaper than a via, and taps only what is left), every step
  at the board's rules on JLCPCB's standard tier (`--escalation board --fab-tier standard`) and
  with vias kept off pads (`--same-net-pad-clearance 0.15`).  Seed 0 of 12, judged by a full
  route in that order.  Three layouts were compared first (routed with In2 as a third signal
  layer): two right-angle headers (86 x 46), two upright headers back to back (52 x 66), and
  one header (66 x 46), the smallest and the easiest to route; then that one with J2's box off
  the edge (66 x 38), with U3 square and with U3 turned 45 degrees.  The 45-degree U3 routed
  worse (two more nets open, 195 vias against 165, 1618 mm of track against 1218): the
  CH446Q's pins don't come out in the header's order, so its lines cross whichever way it
  faces, and the turned package crowds the strip between J2 and the ESP32.  The working files are in `build/single/` (not committed).
- **Hand routing left:** USBC_DP, J1's A6 to B6: the router does not tie a USB-C's A and B pins
  together.  Revision 1's crossing (`git show 9547acd:pcb/c128-wifikey.kicad_pcb`) put D- round
  the connector side of the pads and D+ round the board side, all on F.Cu; here D- (A7 to B7)
  is already joined.
- **Silkscreen:** `docker compose run --rm kicad python3 pcb/tools/silk.py
  pcb/c128-wifikey.kicad_pcb` (the LED keyboard's tool, shared) moved the references DRC flagged,
  put the pin-1 marks it found no room for on the fab layer, and trimmed J4's and J2's outlines
  where they run past the board edge.  So J4 no longer matches its library copy (a DRC warning):
  don't update it from the library, or rerun `silk.py` after.
- **U1 doesn't match its library copy either,** on purpose: KiCad has no ESP32-S3-MINI-1
  footprint, so U1 is the S2-MINI-1 (the same land pattern, antenna keep-out included) with
  Espressif's S3 model in place of the S2's (`make models` fetches it into `build/3dmodels/`).
  Updating it from the library would put the S2's model back.

## Ordering

```
docker compose run --rm -e KICAD_CLI=kicad-cli kicad python3 pcb/tools/fab.py
```

writes `pcb/fab/` (untracked): the gerbers zip, BOM and CPL (`fab.py` is the LED keyboard's,
shared).  J2, the through-hole host header, is left to the builder.  Order a 4-layer board with
assembly on the top side only, standard vias (no via-in-pad option needed).  For revision 1 the
rotations were checked in JLCPCB's placement preview on 2026-11-27, the top with the corrections
in `fab.py`'s `ROT_ADD_TOP` (U2-U8); the passives that were underneath are on top now, so check
them all in the preview.  In revision 2's preview (2026-12-14) Q1-Q3, the 2N7002s, needed 180
degrees on top (`ROT_ADD_TOP`); the diodes' cathodes looked right.  F1 (the 1812 polyfuse,
C142746) and D1 came after that preview: check them in the next one.

Quoted on 2026-12-14 for five WiFiKeys assembled on the top side and five splitter boards:
151 USD for the boards and assembly, about 98 USD shipping and tariffs, about 249 USD in all.
Revision 1, five boards assembled on both sides, was quoted at about 175 USD plus 127 USD.

## Parts this board adds

LCSC numbers are in the script; check each on lcsc.com before ordering.

| Part | LCSC | Datasheet checked |
|---|---|---|
| ESP32-S3-MINI-1-N8 (PCB antenna) | C2913206 | |
| WCH CH442E, USB 2.0 2:1 switch | C150097 | `pcb/datasheets/C150097.pdf` (WCH CH440/CH442 v3B): pins, select polarity, runs at 3.3 V |
| Silergy SY6280AAC, USB-A power switch | C55136 | `pcb/datasheets/C55136.pdf` (preliminary rev 0.3): pins, Ilim = 6800 / Rset, EN active high |
| USB-A receptacle, right angle (Jing Extension 904-131A2032S10100) | C8328 | `pcb/datasheets/C8328.pdf`: pins, outline, PCB layout (signal-pad width not dimensioned) |
| UNI-ROYAL 12 k, 0603, 1 % (the SY6280's Rset, about 0.57 A) | C22790 | `pcb/datasheets/C22790.pdf` (series sheet); value from the LCSC page |
| 2x13 right-angle box header, 2.54 mm | none | hand-soldered; KiCad's `IDC-Header_2x13_P2.54mm_Horizontal` |

## Firmware

The board build (`make build BOARD=wifikey` in `firmware/`) has the board's pins, the CH442E
switch, USB-A power, the MODE button and the status light.  The radio link from the keyboard
is set aside with the battery board (docs/design.md, *Set aside: a wireless keyboard*).

## Power: USB-C, or pin 4 where it has 5 V

The 128DCR's keyboard port carries no 5 V.  Measured on a 128DCR (2026-12-15), with nothing
plugged in: D-sub 1 and 2 at 0 V, D-sub 4 at 0 V, D-sub 20 (COL7, held low by the scan) at
0.02 V, D-sub 21-23 (COL8-10) at 3.8 V and every other line at 5 V, each through the DCR's
pull-ups.  With the DCR off, D-sub 1 to 4 measures open: pin 4 isn't connected inside.  The
flat C128's internal keyboard connector has +5 V on pin 4, and the plastic 128D has the flat
C128's mainboard, but whether its DB25 carries that 5 V hasn't been checked.  The LED
keyboard's [PR #35](https://github.com/steveed/c128-led-keyboard/pull/35) adds a DCR mod that
puts 5 V on pin 4.

- **Revision 2:** everything runs from +5V_SYS, the CH446Q (U3 pin 38) and C8 included.  Two
  sources feed it, each through its own Schottky: the USB-C's VBUS through D2, and header pin 7
  (D-sub 4, `+5V_KB`) through F1, a 1.1 A polyfuse, and D1 (both SS34s, so about 0.4 V down from
  either).  The diodes keep the USB's 5 V out of the computer and the computer's out of the Mac.
  - **On a 128DCR** pin 4 is open, so D1 never conducts and the USB-C powers it all.  Keep the
    USB-C plugged in whenever the WiFiKey is on the DCR: unpowered, the CH446Q is fed through its
    input diodes from the DCR's pull-ups (the lines sit near 1.7 V), which is no way to run it.
  - **Where pin 4 has 5 V** (a DCR with the mod above, or a 128D if it turns out to carry it)
    the ribbon alone powers the WiFiKey, and it comes up and goes down with the computer.  F1 is
    the keyboard's own fuse size: the WiFiKey shares pin 4 with the keyboard, so an LED keyboard
    at full brightness plus a USB keyboard on J4 can add up past it.  The USB-C can stay plugged
    in as well.
  - Revision 2 first left pin 7 unconnected, with F1 and D1 taken out; they came back
    (2026-12-16) on the shared rail, in the north-west corner beside the header.
- **Revision 1 boards** put the CH446Q on D-sub 4 only, behind F1 and D1, so it had no supply at
  all.  The rework: unsolder J2's and J3's pin 4 cups from their pads (and tape the pads), then
  take D1 off and bridge its pads with a wire.  The USB-C then feeds U3 back through F1.
