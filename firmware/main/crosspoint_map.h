// CH446Q pin for each host line: XP_X_OF_COL[host column] is the X pin, XP_Y_OF_ROW[host row]
// the Y pin.  The devkit build wires them in order (bench/README.md); the board uses the LED
// keyboard's order, the one that routes cleanly (pcb/tools/rev3_sch.py, XP_X_OF_COL / XP_Y_OF_ROW).
#pragma once
#include <stdint.h>
#ifdef BOARD_WIFIKEY
static const uint8_t XP_X_OF_COL[11] = {15, 10, 11, 13, 12, 5, 4, 9, 8, 7, 6};
static const uint8_t XP_Y_OF_ROW[8] = {7, 6, 5, 0, 3, 2, 1, 4};
#else
static const uint8_t XP_X_OF_COL[11] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const uint8_t XP_Y_OF_ROW[8] = {0, 1, 2, 3, 4, 5, 6, 7};
#endif
