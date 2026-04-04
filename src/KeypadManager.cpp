#include "KeypadManager.h"

void KeypadManager::set(Keypad &keypad) {
    _keypad = &keypad;
}

KeypadManager::KeypadManager(Keypad &keypad) {
    set(keypad);
}

char KeypadManager::readKey() {
    return _key = _keypad->getKey();
}