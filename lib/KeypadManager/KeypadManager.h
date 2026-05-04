#ifndef KEYPADMANAGER_H
#define KEYPADMANAGER_H

#include <Arduino.h>
#include <Keypad.h>
#include <KeyType.h>

#define KEYMAP_SIZE (256)

class KeypadManager {
    
    private:
        Keypad &_keypad;
        char _key;
    
    public:
        KeypadManager(Keypad &keypad);
        
        char _keymap[KEYMAP_SIZE];

        void setKeymap();
        KeyType readKey();
};

#endif