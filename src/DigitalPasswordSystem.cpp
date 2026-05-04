#include "DigitalPasswordSystem.h"
#include "EqualStrings.h"

#define G4 (523)
#define BUZZ_DURATION (2000)


// ================================ CONSTRUCTOR ================================

DigitalPasswordSystem::DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) :
    _passwordManager(password),
    _displayManager(lcd),
    _keypadManager(keypad),
    _buzzer(buzzerPin) {
        _initialized = true;
        _stateMachineManager.onEnterState(onEnterState);
    }


// ================================ INITIALIZATION ================================

inline void printInitializationError() {
    Serial.println("Fatal: uninitialized...");
    Serial.println("Call DigitalPasswordSystem()");
}

bool DigitalPasswordSystem::assertInitialized() {
    if (!_initialized) {
        printInitializationError();
        _stateMachineManager.goTo(ERROR_STATE);
        return false;
    }
    return !(_stateMachineManager._state == ERROR_STATE);
}

void DigitalPasswordSystem::begin(const uint8_t columns, const uint8_t rows) {
    if (!assertInitialized()) return;
    _displayManager.begin(columns, rows);
    _keypadManager.setKeymap();
    _stateMachineManager.goTo(READING_PASSWORD);
}


// ================================ KEYMAP ================================

void DigitalPasswordSystem::setKeyEnter(char key) {
    setKeyAction(key, KEY_ENTER);
}

void DigitalPasswordSystem::setKeyChangePassword(char key) {
    setKeyAction(key, KEY_CHANGE_PASSWORD);
}

void DigitalPasswordSystem::setKeyClear(char key) {
    setKeyAction(key, KEY_CLEAR);
}

void DigitalPasswordSystem::setKeyDelete(char key) {
    setKeyAction(key, KEY_DELETE);
}

void DigitalPasswordSystem::setKeyAction(char key, KeyType action) {
    _keypadManager._keymap[(uint8_t)key] = action;
}


// ================================ STATE MACHINE ================================

// -------------------------------- TRANSITIONS --------------------------------

void DigitalPasswordSystem::onEnterState() {
    switch(_stateMachineManager._state) {
        case READING_PASSWORD:
            _displayManager.showInitialText("P:");
            break;
        default:
            break;
    }
}

// -------------------------------- READING PASSWORD --------------------------------

void DigitalPasswordSystem::handleReadingPassword() {
    KeyType keytype = _keypadManager.readKey();

    _buzzer.start(G4, BUZZ_DURATION);

    switch (keytype) {
        case KEY_ENTER:
            enter();
            _stateMachineManager.goTo(CHECKING_PASSWORD);
            break;

        case KEY_CHANGE_PASSWORD:
            _displayManager.showEnterCurrentPassword();
            _stateMachineManager.startTransitionTo(READING_CURRENT_PASSWORD);
            break;

        case KEY_DELETE:
            _delete();
            break;

        case KEY_CLEAR:
            clear();
            break;

        case KEY_DIGIT:
            if (_input.index < LCD_MAX_SIZE - 1)
                updateInput();
            break;

        default:
            break;
    }
}

void DigitalPasswordSystem::handleCheckingPassword() {
    if (_passwordManager.check(_input.string)) {
        _displayManager.showUnlocked();
        _stateMachineManager.startTransitionTo(UNLOCKED);
    }
    else {
        _displayManager.showIncorrect();
        _stateMachineManager.startTransitionTo(READING_PASSWORD);
    }
}



// -------------------------------- UPDATING STATES --------------------------------

void DigitalPasswordSystem::update() {
    if (!assertInitialized()) return;

    switch (_stateMachineManager._state) {
        case READING_PASSWORD:
            handleReadingPassword();
            break;

        case CHECKING_PASSWORD:
            handleCheckingPassword();
            break;

        /** TODO:
        * Add change password case
        */

        case WAITING_UI:
            if (_displayManager.update())
                _stateMachineManager.UItransitionTo(_stateMachineManager._nextState);

        default:
            break;
    }

    _buzzer.update();

    return;
}


// ================================ OPERATIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

void DigitalPasswordSystem::clear(){
    _displayManager.clear();
    _input.clear();
}

void DigitalPasswordSystem::_delete(){  
    _input.pop();
    _displayManager._delete();
}

void DigitalPasswordSystem::updateInput(){
    _input.add(_key);
    _displayManager.putChar(_key);
}