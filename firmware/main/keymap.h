// The C128's keyboard matrix in its own ROW/COL order, with the three lock keys as column 11.
// KEY_NAMES[row][col]: the key's legend.  KEY_HOST[row][col]: what it does on the C128:
// HOST(row, col) is a crosspoint, HOST_LOCK_* a lock line, HOST_NONE no key.  Written once by
// the LED keyboard's generator (c128-led-keyboard, firmware/tools/gen_keymap.py); edit it here.
#pragma once
#include <stddef.h>
#include <stdint.h>
#define HOST_COLS 11
#define HOST(r, c) ((r) << 4 | (c))
#define HOST_LOCK_SHIFT 0xF0
#define HOST_LOCK_CAPS 0xF1
#define HOST_LOCK_4080 0xF2
#define HOST_NONE 0xFF
#define MATRIX_ROWS 8
#define MATRIX_COLS 12
static const char *const KEY_NAMES[MATRIX_ROWS][MATRIX_COLS] = {
    {"Inst/Del", "3", "5", "7", "9", "+", "£", "1", "Help", "Esc", "Alt", "ShiftLock"},
    {"Return", "W", "R", "Y", "I", "P", "*", "LeftArrow", "Num8", "Num+", "Num0", "CapsLock"},
    {"Crsr Horiz", "A", "D", "G", "J", "L", ";", "Ctrl", "Num5", "Num-", "Num.", "40/80"},
    {"F7", "4", "6", "8", "0", "-", "Clr/Home", "2", "Tab", "LineFeed", "Crsr-Up", NULL},
    {"F1", "Z", "C", "B", "M", ".", "R-Shift", "Space", "Num2", "NumEnter", "Crsr-Down", NULL},
    {"F3", "S", "F", "H", "K", ":", "=", "C=", "Num4", "Num6", "Crsr-Left", NULL},
    {"F5", "E", "T", "U", "O", "@", "UpArrow", "Q", "Num7", "Num9", "Crsr-Right", NULL},
    {"Crsr Vert", "L-Shift", "X", "V", "N", ",", "/", "Run/Stop", "Num1", "Num3", "NoScroll", NULL},
};
static const uint8_t KEY_HOST[MATRIX_ROWS][MATRIX_COLS] = {
    {HOST(0, 0), HOST(0, 1), HOST(0, 2), HOST(0, 3), HOST(0, 4), HOST(0, 5), HOST(0, 6), HOST(0, 7), HOST(0, 8), HOST(0, 9), HOST(0, 10), HOST_LOCK_SHIFT},
    {HOST(1, 0), HOST(1, 1), HOST(1, 2), HOST(1, 3), HOST(1, 4), HOST(1, 5), HOST(1, 6), HOST(1, 7), HOST(1, 8), HOST(1, 9), HOST(1, 10), HOST_LOCK_CAPS},
    {HOST(2, 0), HOST(2, 1), HOST(2, 2), HOST(2, 3), HOST(2, 4), HOST(2, 5), HOST(2, 6), HOST(2, 7), HOST(2, 8), HOST(2, 9), HOST(2, 10), HOST_LOCK_4080},
    {HOST(3, 0), HOST(3, 1), HOST(3, 2), HOST(3, 3), HOST(3, 4), HOST(3, 5), HOST(3, 6), HOST(3, 7), HOST(3, 8), HOST(3, 9), HOST(3, 10), HOST_NONE},
    {HOST(4, 0), HOST(4, 1), HOST(4, 2), HOST(4, 3), HOST(4, 4), HOST(4, 5), HOST(4, 6), HOST(4, 7), HOST(4, 8), HOST(4, 9), HOST(4, 10), HOST_NONE},
    {HOST(5, 0), HOST(5, 1), HOST(5, 2), HOST(5, 3), HOST(5, 4), HOST(5, 5), HOST(5, 6), HOST(5, 7), HOST(5, 8), HOST(5, 9), HOST(5, 10), HOST_NONE},
    {HOST(6, 0), HOST(6, 1), HOST(6, 2), HOST(6, 3), HOST(6, 4), HOST(6, 5), HOST(6, 6), HOST(6, 7), HOST(6, 8), HOST(6, 9), HOST(6, 10), HOST_NONE},
    {HOST(7, 0), HOST(7, 1), HOST(7, 2), HOST(7, 3), HOST(7, 4), HOST(7, 5), HOST(7, 6), HOST(7, 7), HOST(7, 8), HOST(7, 9), HOST(7, 10), HOST_NONE},
};
