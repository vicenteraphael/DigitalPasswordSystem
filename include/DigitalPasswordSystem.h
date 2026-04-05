#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include "Input.h"
#include "Buzzer.h"
#include "KeyType.h"
#include "PasswordManager.h"
#include "KeypadManager.h"
#include "DisplayManager.h"

/**
 * TODO:
 * Ensure password length fits the LCD size
 * Add SHA-256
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

        bool _begun = false;

        char _key;
        Input _input;
        
        char _keymap[256];

        void setKeymap();
        void setKeyAction(char key, KeyType action);
        KeyType handleKey();

        inline void assertBegun();

        void checkUnlocked();

        bool handleCurrentPassword();
        char *readNewPassword();
        bool handleConfirmNewPassword(char *newPassword);

    public:
        void setPassword(const char *password);
        void setDisplay(LiquidCrystal &lcd);
        void setKeypad(Keypad &keypad);
        void setBuzzer(int buzzerPin);
        void set(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);

        void begin(const uint8_t columns, const uint8_t rows);

        void setKeyEnter(char key);
        void setKeyDelete(char key);
        void setKeyClear(char key);
        void setKeyChangePassword(char key);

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