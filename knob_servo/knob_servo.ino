#include <Arduino.h>
#include <Servo.h>

#define POT_PIN 0
#define SERVO_PIN 9

Servo servo;

void setup() {
    servo.attach(SERVO_PIN);
}

int val;
int deg;

void loop() {
    val = analogRead(POT_PIN);
    deg = map(val, 0, 1023, 0, 180);
    servo.write(deg);
    delay(15);
}