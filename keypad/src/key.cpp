#include "key.h"

Key::Key(char keyChar) : kchar(keyChar), kstate(IDLE) {}

char Key::get_char() const { return kchar; }
KeyState Key::get_state() const { return kstate; }

void Key::update_state(boolean pressed) {
    switch (kstate) {
        case IDLE:
        case RELEASED:
            kstate = pressed ? PRESSED : IDLE;
            break;
        case HOLD:
        case PRESSED:
            kstate = pressed ? HOLD : RELEASED;
            break;
    }
}
