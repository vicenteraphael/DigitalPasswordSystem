#include "Buzzer.h"

Buzzer::Buzzer(int buzzerPin) : _pin(buzzerPin) {}

void Buzzer::buzz(uint16_t note, unsigned long duration) {
    _duration = duration;
    _lastBuzzTime = millis();
    
    if (_state == ON) {
        unbuzz();
        delay(10);
    }

    tone(_pin, note, duration);   
}

void Buzzer::unbuzz() {
    noTone(_pin);
}

void Buzzer::update() {
    if (_state == ON && (millis() - _lastBuzzTime >= _duration)) {
        unbuzz();
    }
}