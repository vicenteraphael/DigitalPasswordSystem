#ifndef KEYPADMANAGER_H
#define KEYPADMANAGER_H

#include <Arduino.h>
#include <Keypad.h>

class KeypadManager {
    
    private:
        Keypad *_keypad;
    
    public:
        KeypadManager(Keypad &keypad);

        void set(Keypad &keypad);

        char readKey();
};

#endif