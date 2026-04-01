#include "Cursor.h"

Cursor::Cursor(uint8_t startY, uint8_t startX, LiquidCrystal &lcd) : _startY(startY), _startX(startY), _lcd(lcd) {
    _y = _startY;
    _x = _startX;
}

void Cursor::resetCursor(){
    _y = _startY;
    _x = _startX;
  
    _lastY = _startY;
    _lastX = _startX;
  }
  
void Cursor::increaseCursor(){
    _lastY = _y;
    _lastX = _x;

    // Increase normally
    if (_y < Y_MAX) {
        ++_y;
    }

    // Go to next line
    else if (_x == X_MIN){
        _y = _startY;
        ++_x;
    }

    _lcd.setCursor(_y, _x);
}

void Cursor::decreaseCursor(){
    // Go to previous line
    if (_x > X_MIN && _y == _startY) {
        --_x;
        _y = Y_MAX;

        _lastX = 0;
        _lastY = Y_MAX - 1;
    }
    // Decrease normally
    else if (_y > _startY) {
        --_y;
        _lastY = _y - 1;
    }

    _lcd.setCursor(_y, _x);
}