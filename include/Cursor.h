#ifndef CURSOR_H
#define CURSOR_H

#include <LiquidCrystal.h>

#define Y_MIN (0)
#define X_MIN (0)

class Cursor {

    private:

        const uint8_t _maxX;
        const uint8_t _maxY;

        uint8_t _startX;
        uint8_t _startY;

        LiquidCrystal &_lcd;

        uint8_t _x;
        uint8_t _y;

    public:
        Cursor(const uint8_t columns, const uint8_t rows, LiquidCrystal &lcd);

        void begin(const uint8_t _startX, const uint8_t _startY);

        void reset();
        void increase();
        void decrease();
};

#endif