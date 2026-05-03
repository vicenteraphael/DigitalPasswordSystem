#include "KeypadManager.h"


KeypadManager::KeypadManager(Keypad &keypad) : _keypad(keypad) {};

char KeypadManager::readKey() {
    return _keypad.getKey();
}