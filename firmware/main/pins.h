// GPIO plan of the devkit build: a DevKitC-1 wired to a CH446Q on its adapter and to the 128D's
// keyboard socket (bench/README.md).  The board (pcb/tools/gen_sch.py, GPIO) puts these on
// other pins; its build comes with the boards.
#pragma once

// CH446Q crosspoint, serial address mode
#define PIN_XP_CK       12     // CS/CK
#define PIN_XP_DAT      38
#define PIN_XP_STB      39
#define PIN_XP_RST      40

// lock lines and RESTORE
#define PIN_4080_GATE   42     // high = pull 40/80 low = 80 columns
#define PIN_CAPLK_GATE  2      // high = CAPS LOCK down
#define PIN_RESTORE_SENSE 1    // input, internal pull-up; low = RESTORE pressed (diode D3)
#define PIN_RESTORE_GATE 13    // high = press RESTORE (Q3)
