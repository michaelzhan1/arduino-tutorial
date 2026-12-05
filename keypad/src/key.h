#ifndef KEY_H
#define KEY_H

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
};

#endif