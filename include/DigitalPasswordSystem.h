#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include "Input.h"
#include "Buzzer.h"
#include "PasswordManager.h"
#include "KeypadManager.h"
#include "DisplayManager.h"


/**
 * TODO:
 * Add initialization verification
 * Ensure password length fits the LCD size
 * Add SHA-256
 * Add functions to define keytypes (operations)
 * Add EEPROM password storage
 * Add state machine
 * Add increasing blocking timeout
 * Add event functions
 */


class DigitalPasswordSystem {

    private:
        PasswordManager *_passwordManager;
        KeypadManager *_keypadManager;
        DisplayManager *_displayManager;
        Buzzer *_buzzer;

        KeyType handleKey();

        void checkUnlocked();

        bool handleCurrentPassword();
        char *readNewPassword();
        bool handleConfirmNewPassword(char *newPassword);

    public:
        char _key;
        Input _input;

        void setPassword(const char *password);
        void setDisplay(LiquidCrystal &lcd);
        void setKeypad(Keypad &keypad);
        void setBuzzer(int buzzerPin);
        void set(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);

        void begin(const uint8_t columns, const uint8_t rows);

        DigitalPasswordSystem();
        DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);
        ~DigitalPasswordSystem();

        Input readInput();

        void enter();
        void changePassword();
        void clear();
        void _delete();
        void updateInput();
};

#endif