#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include <LCD_MaxSize.h>
#include <Input.h>
#include <Buzzer.h>
#include <KeyType.h>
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

enum State {
    READING_PASSWORD,
    CHECKING_PASSWORD,

    READING_CURRENT_PASSWORD,
    READING_NEW_PASSWORD,
    CONFIRMING_NEW_PASSWORD,

    UNLOCKED,
    WAITING_UI,

    ERROR_STATE,

    NONE
};

#define KEYMAP_SIZE (256)


class DigitalPasswordSystem {

    private:
        PasswordManager _passwordManager;
        DisplayManager _displayManager;
        KeypadManager _keypadManager;
        Buzzer _buzzer;

        char _key;
        Input _input;
        char _newPassword[LCD_MAX_SIZE];

        bool _initialized = false;

        State _state = NONE;
        State _nextState = NONE;
        
        char _keymap[KEYMAP_SIZE];

        void setKeymap();
        void setKeyAction(char key, KeyType action);

        KeyType readKey();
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