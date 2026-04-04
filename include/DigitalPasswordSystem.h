#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include <Keypad.h>
#include "Input.h"
#include "Buzzer.h"
#include "PasswordManager.h"
#include "KeypadManager.h"
#include "DisplayManager.h"

/*
Add verification for complete initialization
*/

class DigitalPasswordSystem {

    private:

        PasswordManager *passwordManager;
        KeypadManager *keypadManager;
        DisplayManager *displayManager;

        Input _input;

        Buzzer *_buzzer;

        KeyType handleKey();

        void checkUnlocked();

        bool handleCurrentPassword();
        char *readNewPassword();
        bool handleConfirmNewPassword(char *newPassword);

    public:

        void setPassword(const char *password);
        void setLiquidCrystal(LiquidCrystal &lcd);
        void setKeypad(Keypad &keypad);
        void setBuzzer(int buzzerPin);
        void set(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);

        DigitalPasswordSystem();
        DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);

        ~DigitalPasswordSystem();

        void begin(const uint8_t columns, const uint8_t rows, const uint8_t startY, const uint8_t startX);

        Input readInput();

        void enter();
        void changePassword();
        void clear();
        void _delete();
        void updateInput();
};

#endif