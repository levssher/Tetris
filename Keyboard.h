#pragma once
#include "Console.h"

// Reads whole key presses, so the codes of an arrow or function key never look like several keys.
class Keyboard {
    static constexpr int WIN_KEY_PREFIX = 224;   // first code of an arrow/function key on Windows
    static constexpr int CSI_FINAL_MIN = 0x40;   // an ANSI "ESC [" sequence ends with a byte in this range
    static constexpr int CSI_FINAL_MAX = 0x7E;

public:
    static constexpr int ESC_KEY = 27;
    static constexpr int NO_KEY = 0;         // an arrow or function key, which the game does not use
    static constexpr int END_OF_INPUT = -1;

    // Waits for a key and returns its code, or NO_KEY / END_OF_INPUT.
    static int readKey() {
        int key = get_single_char();
        if (key == 0 || key == WIN_KEY_PREFIX) {   // Windows: a scan code follows the prefix
            if (check_kbhit()) {
                get_single_char();
            }
            return NO_KEY;
        }
        if (key != ESC_KEY || !check_kbhit()) {
            return key;
        }

        int next = get_single_char();
        if (next == '[') {   // ANSI CSI sequence, e.g. arrow keys and F5
            while (check_kbhit()) {
                int code = get_single_char();
                if (code == END_OF_INPUT || (code >= CSI_FINAL_MIN && code <= CSI_FINAL_MAX)) {
                    break;
                }
            }
            return NO_KEY;
        }
        if (next == 'O') {   // ANSI SS3 sequence, e.g. F1-F4: one more byte
            if (check_kbhit()) {
                get_single_char();
            }
            return NO_KEY;
        }
        return ESC_KEY;   // a real ESC, with another key pressed right after it
    }
};
