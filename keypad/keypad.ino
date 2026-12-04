#include <Arduino.h>

#define ROWS 4
#define COLS 4
#define KEYS (ROWS*COLS)
#define SIZE ((KEYS + 7) / 8)

#define ROW_START_PIN 11  // decreasing
#define COL_START_PIN 7   // decreasing

byte bitmap[SIZE] = {};

const char keypad[KEYS] = {'1', '2', '3', 'A', '4', '5', '6', 'B',
                                  '7', '8', '9', 'C', '*', '0', '#', 'D'};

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
        if (bitRead(bitmap[idx / 8], idx % 8)) {
            Serial.println(keypad[idx]);
        }
    }
}

void getKeys() {
    for (byte c = 0; c < COLS; c++) {
        pinMode(COL_START_PIN - c, OUTPUT);
        byte idx = c;
        for (byte r = 0; r < ROWS; r++, idx += COLS) {
            bitWrite(bitmap[idx / 8], idx % 8,
                     digitalRead(ROW_START_PIN - r) == LOW);
        }
        pinMode(COL_START_PIN - c, INPUT); // resets to LOW
    }
}