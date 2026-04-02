#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

enum State {
    ON = 1,
    OFF = 0
};

class Buzzer {

    private:
        int _pin;
        unsigned long _lastBuzzTime = 0;
        unsigned long _duration = 0;
        bool _state = OFF;

    public:
        Buzzer(int buzzerPin);
        
        void update();
        void buzz(uint16_t note, unsigned long duration);
        void unbuzz();
};

#endif