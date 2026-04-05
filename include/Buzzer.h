#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

enum State {
    ON = true,
    OFF = false
};

class Buzzer {

    private:
        const int _pin;
        unsigned long _lastBuzzTime = 0;
        unsigned long _duration = 0;
        State _state = OFF;

    public:
        Buzzer(const int buzzerPin);
        
        void update();
        void start(uint16_t note, unsigned long duration);
        void stop();
};

#endif