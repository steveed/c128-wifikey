// CH446Q pin for each host line: XP_X_OF_COL[host column] is the X pin, XP_Y_OF_ROW[host row]
// the Y pin.  The devkit build wires them in order (bench/README.md).  The board's own order
// comes with its pin plan (pcb/tools/gen_sch.py), when the boards are here.
#pragma once
#include <stdint.h>
static const uint8_t XP_X_OF_COL[11] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
static const uint8_t XP_Y_OF_ROW[8] = {0, 1, 2, 3, 4, 5, 6, 7};
