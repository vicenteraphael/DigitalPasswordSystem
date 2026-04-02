#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include <Keypad.h>
#include "Cursor.h"
#include "Input.h"
#include "Buzzer.h"

enum Operation {
    ENTER = 'A',
    CHANGE_PASSWORD = 'B',
    CLEAR = 'C',
    DELETE = 'D',
    DIGIT,
    NONE
};

class DigitalPasswordSystem {

    private:

        char _password[MAX_SIZE];
        uint8_t _passwordSize = strlen(_password);

        Input _input;
        char _key;

        LiquidCrystal *_lcd;
        Cursor *_cursor;
        Keypad *_keypad;
        Buzzer *_buzzer;

        Operation handle_key();

        void check_unlocked();

        void warning(const char *line1, const char *line2 = "");

        Input readInput();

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

        Operation read_key();

        void enter();
        void change_password();
        void clear();
        void _delete();
        void update_input();
};

#endif