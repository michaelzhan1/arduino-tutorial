#ifndef KEY_H
#define KEY_H

#define DEBOUNCE_MS 50

#include <Arduino.h>

const char NO_KEY = '\0';
enum KeyState : byte { IDLE, PRESSED, HOLD, RELEASED };

class Key {
   public:
    explicit Key(char keyChar);
    char get_char() const;
    KeyState get_state() const;
    void update_state(boolean change);

   private:
    const char kchar;
    KeyState kstate;

    boolean rawPressed;
    boolean stablePressed;
    unsigned long lastDebounceTime;
};

#endif