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

enum State {
    READING_PASSWORD,
    CHECKING_PASSWORD,

    READING_CURRENT_PASSWORD,
    READING_NEW_PASSWORD,
    CONFIRMING_NEW_PASSWORD,

    UNLOCKED,
    WAITING_UI,
    NONE
};


class DigitalPasswordSystem {

    private:
        PasswordManager *_passwordManager;
        KeypadManager *_keypadManager;
        DisplayManager *_displayManager;
        Buzzer *_buzzer;

        char _key;
        Input _input;
        char _newPassword[MAX_SIZE];

        bool _begun = false;

        State _state = READING_PASSWORD;
        State _nextState = NONE;
        
        char _keymap[256];

        void setKeymap();
        void setKeyAction(char key, KeyType action);
        KeyType handleKey();

        inline void assertBegun();

        void goTo(State state);
        void startTransitionTo(State nextState);
        void UItransitionTo(State state);
        void onEnterState(State state);

        void handleCheckingPassword();
        void handleReadingPassword();
        void handleReadingCurrentPassword();
        void handleCheckingCurrentPassword();
        void handleReadingNewPassword();
        void handleConfirmingNewPassword();
        void handleCheckingConfirmNewPassword();

        void handleCurrentPassword();
        void handleConfirmNewPassword(char *newPassword);

        void enter();
        void changePassword();
        void clear();
        void _delete();
        void updateInput();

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

        void update();

        KeyType readKey();
};

#endif