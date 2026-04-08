#include "DigitalPasswordSystem.h"
#include "EqualStrings.h"

#define G4 (523)
#define BUZZ_DURATION (2000)


// ================================ CUSTOM CONSTRUCTORS ================================

void DigitalPasswordSystem::setPassword(const char* password) {
    _passwordManager->set(password);
}

void DigitalPasswordSystem::setDisplay(LiquidCrystal &lcd) {
    _displayManager->setDisplay(lcd);
}

void DigitalPasswordSystem::setKeypad(Keypad &keypad) {
    _keypadManager->set(keypad);
}

void DigitalPasswordSystem::setBuzzer(int buzzerPin) {
    _buzzer = new Buzzer(buzzerPin);
}

void DigitalPasswordSystem::set(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) {
    setPassword(password);
    setDisplay(lcd);
    setKeypad(keypad);
    setBuzzer(buzzerPin);
}


// ================================ CONSTRUCTORS ================================

DigitalPasswordSystem::DigitalPasswordSystem() = default;

DigitalPasswordSystem::DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) {
    set(password, lcd, keypad, buzzerPin);
}

// Destructor
DigitalPasswordSystem::~DigitalPasswordSystem() {
    if (_buzzer) delete _buzzer;
}


// ================================ INITIALIZATION ================================

void DigitalPasswordSystem::begin(const uint8_t columns, const uint8_t rows) {
    if (!_passwordManager || !_displayManager || !_keypadManager || !_buzzer) {
        while(true);
    }

    _displayManager->begin(columns, rows);
    setKeymap();
    _begun = true;
}

inline void DigitalPasswordSystem::assertBegun() {
    if (!_begun) while(true);
}


// ================================ KEYMAP ================================

void DigitalPasswordSystem::setKeymap() {
    for (uint8_t i = 0; i < 256; ++i) {
        _keymap[i] = KEY_NONE;
    }
    for (char ch = '0'; ch <= '9'; ++ch) {
        _keymap[(uint8_t)ch] = KEY_DIGIT;
    }
    setKeyEnter('A');
    setKeyChangePassword('B');
    setKeyClear('C');
    setKeyDelete('D');
}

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
    _keymap[(uint8_t)key] = action;
}


// ================================ STATE MACHINE ================================

// -------------------------------- TRANSITIONS --------------------------------

void DigitalPasswordSystem::goTo(State state) {
    _state = state;
    onEnterState(state);
}

void DigitalPasswordSystem::startTransitionTo(State nextState) {
    _input.clear();
    _state = WAITING_UI;
    _nextState = nextState;
}

void DigitalPasswordSystem::UItransitionTo(State state) {
    _state = state;
    _nextState = NONE;
    onEnterState(state);           
}

void DigitalPasswordSystem::onEnterState(State state) {
    switch(state) {
        case READING_CURRENT_PASSWORD:
            _displayManager->showInitialText("C:");
            break;
        case READING_NEW_PASSWORD:
        case CONFIRMING_NEW_PASSWORD:
            _displayManager->showInitialText("N:");
            break;
    }
}

// -------------------------------- READING PASSWORD --------------------------------

void DigitalPasswordSystem::handleReadingPassword() {
    KeyType keytype = readKey();
    if (keytype == KEY_ENTER) {
        goTo(CHECKING_PASSWORD);
    }
    else if (keytype == KEY_CHANGE_PASSWORD) {
        _displayManager->showEnterCurrentPassword();
        startTransitionTo(READING_CURRENT_PASSWORD);
    }
}

void DigitalPasswordSystem::handleCheckingPassword() {
    if (_passwordManager->check(_input.string)) {
        _displayManager->showUnlocked();
        startTransitionTo(UNLOCKED);
    }
    else {
        _displayManager->showIncorrect();
        startTransitionTo(READING_PASSWORD);
    }
}

// -------------------------------- CHANGING PASSWORD --------------------------------

void DigitalPasswordSystem::handleReadingCurrentPassword() {
    if (readKey() == KEY_ENTER) {
        handleCheckingCurrentPassword();
    }
}

void DigitalPasswordSystem::handleCheckingCurrentPassword() {
    if (!equalStrings(_input.string, _passwordManager->getPassword())) {
        _displayManager->showIncorrect();
        startTransitionTo(READING_PASSWORD);
    }
    else {
        _displayManager->showEnterNewPassword();
        startTransitionTo(READING_NEW_PASSWORD);
    }
}

void DigitalPasswordSystem::handleReadingNewPassword() {
    if (readKey() == KEY_ENTER) {
        strcpy(_newPassword, _input.string);
        _displayManager->showConfirmNewPassword();
        startTransitionTo(CONFIRMING_NEW_PASSWORD);
    }
}

void DigitalPasswordSystem::handleConfirmingNewPassword() {
    if (readKey() == KEY_ENTER) {
        handleCheckingConfirmNewPassword();
    }
}

void DigitalPasswordSystem::handleCheckingConfirmNewPassword() {
    if (!equalStrings(_input.string, _newPassword)) {
        _displayManager->showPasswordsDontMatch();
        startTransitionTo(READING_PASSWORD);
    }
    else {
        _passwordManager->set(_newPassword);
        _displayManager->showSuccess();
        startTransitionTo(READING_PASSWORD);
    }
}

// -------------------------------- UPDATEING STATES --------------------------------

void DigitalPasswordSystem::update() {
    assertBegun();

    switch (_state) {
        case READING_PASSWORD:
            handleReadingPassword();
            break;

        case CHECKING_PASSWORD:
            handleCheckingPassword();
            break;

        case READING_CURRENT_PASSWORD:
            handleReadingCurrentPassword();
            break;

        case READING_NEW_PASSWORD:
            handleReadingNewPassword();
            break;
            
        case CONFIRMING_NEW_PASSWORD:
            handleConfirmingNewPassword();
            break;

        case WAITING_UI:
            if (_displayManager->update())
                UItransitionTo(_nextState);
            break;
    }

    _buzzer->update();

    return;
}

// ================================ HANDLING CHARACTER READING ================================

KeyType DigitalPasswordSystem::readKey() {
    _key = _keypadManager->readKey();
    KeyType operation = handleKey();
    return operation;
}

KeyType DigitalPasswordSystem::handleKey() {
  
    switch (_keymap[(uint8_t)_key]) {
        case KEY_ENTER:
            enter();
            return KEY_ENTER;
        case KEY_CHANGE_PASSWORD:
            return KEY_CHANGE_PASSWORD;
        case KEY_DELETE:
            _delete();
            return KEY_DELETE;
        case KEY_CLEAR:
            clear();
            return KEY_CLEAR;
        default:
            if (_input.index < MAX_SIZE - 1) {
                updateInput();
                return KEY_DIGIT;
            }
    }

    _buzzer->start(G4, BUZZ_DURATION);
    
    return KEY_NONE;
}


// ================================ OPERATIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

void DigitalPasswordSystem::clear(){
    _displayManager->clear();
    _input.clear();
}

void DigitalPasswordSystem::_delete(){  
    _input.pop();
    _displayManager->_delete();
}

void DigitalPasswordSystem::updateInput(){
    _input.add(_key);
    _displayManager->putChar(_key);
}