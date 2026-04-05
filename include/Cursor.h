#ifndef CURSOR_H
#define CURSOR_H

#include <LiquidCrystal.h>

struct Cursor {

    const uint8_t _maxX = 28;
    const uint8_t _maxY = 28;

    const uint8_t _startX = 2;
    const uint8_t _startY = 2;

    uint8_t _x = _startX;
    uint8_t _y = _startY;

    Cursor(const uint8_t maxX, const uint8_t maxY);

    void reset();
    void increase();
    void decrease();
};

#endif