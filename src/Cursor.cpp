#include "Cursor.h"

Cursor::Cursor(const uint8_t columns, const uint8_t rows, LiquidCrystal &lcd) : _maxX(columns), _maxY(rows), _lcd(lcd){
    _x = _startX;
    _y = _startY;
}

void Cursor::begin(const uint8_t columns, const uint8_t rows){
    _lcd.begin(columns, rows);
    _lcd.setCursor(_startX, _startY);
    _lcd.blink();
}

void Cursor::reset(){
    _x = _startX;
    _y = _startY;
}
  
void Cursor::increase(){
    // Increase normally
    if (_x < _maxX) {
        ++_x;
    }

    // Go to next line
    else if (_y == Y_MIN){
        _x = _startX;
        ++_y;
    }

    _lcd.setCursor(_x, _y);
}

void Cursor::decrease(){
    // Go to previous line
    if (_y > X_MIN && _x == _startX) {
        --_y;
        _x = _maxX;
    }
    // Decrease normally
    else if (_x > _startX) {
        --_x;
    }
    _lcd.setCursor(_y, _x);
}