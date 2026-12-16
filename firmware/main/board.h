// The WiFiKey board's own parts (board build only, BOARD_WIFIKEY): the USB switch between the
// USB-C and the USB-A, the USB-A's power, the MODE button and the status light.
//
// The status light (one SK6812 MINI, behind the case's light pipe), in the USB mode's colour:
// cyan for USB-C (the Mac, flashing), amber for USB-A (a USB keyboard).
//   solid        on Wi-Fi
//   slow blink   joining the saved network, or none saved and not in setup
//   violet blink setup mode (PAIR held 3 s, or no network saved)
//   white        typing, or keys held from the USB keyboard
// MODE switches the USB mode (saved) and restarts, as ctrl-] U does on the console.  Held while
// the WiFiKey powers up, it starts in USB-C mode whatever was saved.
#pragma once
#include <stdbool.h>

bool board_mode_held(void);                  // MODE down at power-up: back to USB-C mode
void board_usb(bool host);                   // early: route the USB port, power the USB-A in host mode
void board_start(void (*mode_pressed)(void)); // after Wi-Fi and setup: the light and the MODE button
