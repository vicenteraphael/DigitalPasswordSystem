#ifndef KEYPADMANAGER_H
#define KEYPADMANAGER_H

#include <Arduino.h>
#include <Keypad.h>
#include "Input.h"

enum KeyType {
    ENTER = 'A',
    CHANGE_PASSWORD = 'B',
    CLEAR = 'C',
    DELETE = 'D',
    DIGIT,
    NONE
};

class KeypadManager {
    
    private:
        Keypad *_keypad;
    
    public:
        char _key;

        KeypadManager(Keypad &keypad);

        void set(Keypad &keypad);

        char readKey();
};

#endif