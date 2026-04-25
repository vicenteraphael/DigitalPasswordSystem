#include "Buzzer.h"

Buzzer::Buzzer(const int buzzerPin) : _pin(buzzerPin) {}

void Buzzer::start(uint16_t note, unsigned long duration) {
    _duration = duration;
    _lastBuzzTime = millis();
    
    if (_isBuzzing) {
        stop();
        delay(10); //needs to be non-blocking
    }

    _isBuzzing = true;
    tone(_pin, note, duration);   
}

void Buzzer::stop() {
    noTone(_pin);
    _isBuzzing = false;
}

void Buzzer::update() {
    if (!_isBuzzing) return;

    if (millis() - _lastBuzzTime >= _duration) stop();
}