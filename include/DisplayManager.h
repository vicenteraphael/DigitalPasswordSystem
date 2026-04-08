#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H

#include <Arduino.h>
#include <LiquidCrystal.h>
#include "Cursor.h"

class DisplayManager {
    
    private:
        LiquidCrystal *_lcd;
        Cursor *_cursor;

        unsigned long _timeStartDisplaying;
        bool _isDisplaying;

        void updateCursorDisplay();
        
    public:
        void setDisplay(LiquidCrystal &_lcd);

        DisplayManager(LiquidCrystal &lcd);

        void begin(const uint8_t columns, const uint8_t rows);

        bool update();

        void print(const char *line1, const char *line2 = "");
        void putChar(char ch);
        void _delete();
        void clear();

        void showInitialText(const char *initialText);

        void showEnterPassword();
        void showIncorrect();
        void showUnlocked();

        void showEnterCurrentPassword();
        void showEnterNewPassword();
        void showConfirmNewPassword();
        void showPasswordsDontMatch();
        void showSuccess();

};

#endif