#include <Arduino.h>

#include "sr04.h"

#define TRIG_PIN 3
#define ECHO_PIN 8

SR04 sr04 = SR04(ECHO_PIN, TRIG_PIN);

void setup() {
    Serial.begin(9600);
    delay(1000);
}

long d;

void loop() {
    d = sr04.distance();
    Serial.print(d);
    Serial.println(" cm");
    delay(250);
}