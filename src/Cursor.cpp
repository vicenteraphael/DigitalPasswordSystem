#include "Cursor.h"

Cursor::Cursor(const uint8_t maxX, const uint8_t maxY)
    : _maxX(maxX), _maxY(maxY) {
    _x = _startX;
    _y = _startY;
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
    else if (_y == _startY){
        _x = _startX;
        ++_y;
    }
}

void Cursor::decrease(){
    // Go to previous line
    if (_y > _startY && _x == _startX) {
        --_y;
        _x = _maxX;
    }
    // Decrease normally
    else if (_x > _startX) {
        --_x;
    }
}