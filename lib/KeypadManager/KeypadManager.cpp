#include "KeypadManager.h"


KeypadManager::KeypadManager(Keypad &keypad) : _keypad(keypad) {};

void KeypadManager::setKeymap() {
    for (uint8_t i = 0; i < sizeof(_keymap); ++i) {
        _keymap[i] = KEY_NONE;
    }
    for (char ch = '0'; ch <= '9'; ++ch) {
        _keymap[(uint8_t)ch] = KEY_DIGIT;
    }
    // setKeyEnter('A');
    // setKeyChangePassword('B');
    // setKeyClear('C');
    // setKeyDelete('D');
}

KeyType KeypadManager::readKey() {
    _key = _keypad.getKey();
    if (_key == NO_KEY) {
        return KEY_NONE;
    }
    return (KeyType)_keymap[(uint8_t)_key];
}