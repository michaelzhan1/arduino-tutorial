#include "key.h"

Key::Key(char keyChar)
    : kchar(keyChar),
      kstate(IDLE),
      rawPressed(false),
      stablePressed(false),
      lastDebounceTime(0) {}

char Key::get_char() const { return kchar; }
KeyState Key::get_state() const { return kstate; }

void Key::update_state(boolean pressed) {
    unsigned long now = millis();

    if (pressed != rawPressed) {
        rawPressed = pressed;
        lastDebounceTime = now;
    }

    if (now - lastDebounceTime > DEBOUNCE_MS) {
        stablePressed = pressed;
    }

    switch (kstate) {
        case IDLE:
        case RELEASED:
            kstate = stablePressed ? PRESSED : IDLE;
            break;
        case HOLD:
        case PRESSED:
            kstate = stablePressed ? HOLD : RELEASED;
            break;
    }
}
