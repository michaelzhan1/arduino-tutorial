#ifndef SR04_H
#define SR04_H

#include <Arduino.h>

#define PULSE_TIMEOUT 100000L	// 100ms
#define DEFAULT_DELAY 10
#define DEFAULT_PINGS 5

class SR04 {
public:
    SR04(int echoPin, int triggerPin);

    long distance();

    long distanceAvg(int wait=DEFAULT_DELAY, int count=DEFAULT_PINGS);

    void ping();

    long getDistance();

private:
    long usToCm(long duration);

    long _curDist;
    int _echoPin, _triggerPin;
    long _duration, _distance;
    bool _autoMode;
};

#endif