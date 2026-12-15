// GPIO plans.  The devkit build (make build): a DevKitC-1 wired to a CH446Q on its adapter and
// to the 128D's keyboard socket (bench/README.md).  The board build (make build BOARD=wifikey,
// BOARD_WIFIKEY): the WiFiKey's own pins (pcb/tools/gen_sch.py, GPIO).
#pragma once

#ifdef BOARD_WIFIKEY

// CH446Q crosspoint, serial address mode
#define PIN_XP_CK       11     // CS/CK
#define PIN_XP_DAT      12
#define PIN_XP_STB      10
#define PIN_XP_RST      13     // R10 pulls it high through boot

// lock lines and RESTORE
#define PIN_4080_GATE   7      // high = pull 40/80 low = 80 columns (Q1)
#define PIN_CAPLK_GATE  8      // high = CAPS LOCK down (Q2)
#define PIN_RESTORE_GATE 9     // high = press RESTORE (Q3)
#define PIN_RESTORE_SENSE 14   // input, internal pull-up; low = RESTORE pressed (D3)

// the board's own (main/board.c)
#define PIN_MODE        1      // SW2 MODE, R8 pull-up; low = pressed
#define PIN_USB_SEL     2      // U5 CH442E IN: low = USB-C (device), high = USB-A (host); R14 pulls low
#define PIN_USBA_EN     4      // U6 SY6280 EN: USB-A power, host mode only; R13 pulls low
#define PIN_LED         35     // LED1 SK6812 MINI data, through U4 74AHCT1G125

#else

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

#endif
