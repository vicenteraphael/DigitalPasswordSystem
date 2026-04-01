#ifndef CURSOR_H
#define CURSOR_H

#include <LiquidCrystal.h>

#define Y_MIN (0)
#define X_MIN (0)

#define Y_MAX (15)
#define X_MAX (1)

class Cursor {
    public:
        LiquidCrystal &_lcd;

        Cursor(uint8_t startY, uint8_t startX, LiquidCrystal &lcd);
    private:
        const uint8_t _startY;
        const uint8_t _startX;

        uint8_t _y;
        uint8_t _x;

        uint8_t _lastY;
        uint8_t _lastX;


        void resetCursor();
        void increaseCursor();
        void decreaseCursor();
};

#endif