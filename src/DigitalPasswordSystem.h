#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include <LCD_MaxSize.h>
#include <Input.h>
#include <Buzzer.h>
#include <KeyType.h>
#include <StateMachineManager.h>
#include <PasswordManager.h>
#include <KeypadManager.h>
#include <DisplayManager.h>

/**
 * TODO:
 * Ensure password length fits the LCD size
 * Add SHA-256
 * Add EEPROM password storage
 * Add increasing blocking timeout
 * Add event functions
 */

class DigitalPasswordSystem {

    private:
        PasswordManager _passwordManager;
        DisplayManager _displayManager;
        KeypadManager _keypadManager;
        Buzzer _buzzer;
        StateMachineManager _stateMachineManager;

        char _key;
        Input _input;

        bool _initialized = false;

        bool assertInitialized();
        
        void setKeyAction(char key, KeyType action);

        void onEnterState();

        void handleCheckingPassword();
        void handleReadingPassword();

        void enter();
        void clear();
        void _delete();
        void updateInput();

    public:
        DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin);

        void begin(const uint8_t columns, const uint8_t rows);

        void update();

        void setKeyEnter(char key);
        void setKeyDelete(char key);
        void setKeyClear(char key);
        void setKeyChangePassword(char key);
};

#endif