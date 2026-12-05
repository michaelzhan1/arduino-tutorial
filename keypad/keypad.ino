#include <Arduino.h>

#include "src/key.h"

#define ROWS 4
#define COLS 4
#define KEYS (ROWS * COLS)

#define ROW_START_PIN 11  // decreasing
#define COL_START_PIN 7   // decreasing

Key keys[KEYS] = {Key('1'), Key('2'), Key('3'), Key('A'), Key('4'), Key('5'),
                  Key('6'), Key('B'), Key('7'), Key('8'), Key('9'), Key('C'),
                  Key('*'), Key('0'), Key('#'), Key('D')};

void setup() {
    Serial.begin(9600);

    for (byte r = 0; r < ROWS; r++) {
        pinMode(ROW_START_PIN - r, INPUT_PULLUP);
    }

    for (byte c = 0; c < COLS; c++) {
        pinMode(COL_START_PIN - c, INPUT);
    }
}

void loop() {
    getKeys();
    for (byte idx = 0; idx < KEYS; idx++) {
        if (keys[idx].get_state() == PRESSED) {
            Serial.println(keys[idx].get_char());
        }
    }
}

void getKeys() {
    for (byte c = 0; c < COLS; c++) {
        pinMode(COL_START_PIN - c, OUTPUT);
        byte idx = c;
        for (byte r = 0; r < ROWS; r++, idx += COLS) {
            keys[idx].update_state(digitalRead(ROW_START_PIN - r) == LOW);
        }
        pinMode(COL_START_PIN - c, INPUT);  // resets to LOW
    }
}
