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


// ================================ INPUT ================================


void DigitalPasswordSystem::update() {
    assertBegun();

    switch (_state) {
        case READING_PASSWORD:
            if (readKey() == KEY_ENTER) {
                _state = CHECKING_PASSWORD;
            }
            if (readKey() == KEY_CHANGE_PASSWORD) {
                _state = SHOWING_ENTER_CURRENT_PASSWORD;
                _displayManager->showEnterCurrentPassword();
            }
            break;

        case CHECKING_PASSWORD:
            checkUnlocked();
            _state = READING_PASSWORD;
            break;


        case READING_CURRENT_PASSWORD:
            if (readKey() == KEY_ENTER) {
                handleCurrentPassword();
                _displayManager->showEnterNewPassword();
            }
            break;

        case READING_NEW_PASSWORD:
            if (readKey() == KEY_ENTER) {
                _state = SHOWING_CONFIRM_NEW_PASSWORD;
                _displayManager->showConfirmNewPassword();
            }
            break;
            
        case CONFIRMING_NEW_PASSWORD:
            char *newPassword;
            strcpy(newPassword, _input.string);

            if (readKey() == KEY_ENTER) {
                handleConfirmNewPassword(newPassword);            
            }
            break;
        
        case UNLOCKED:
        case SHOWING_SUCCESS:
        case SHOWING_PASSWORDS_DONT_MATCH:
        case SHOWING_INCORRECT:
            if (_displayManager->update()) {
                _state = READING_PASSWORD;
            }
            break;

        case SHOWING_UNLOCKED:
            if (_displayManager->update()) {
                _state = UNLOCKED;
            }
            break;

        case SHOWING_ENTER_CURRENT_PASSWORD:
            if (_displayManager->update()) {
                _state = READING_CURRENT_PASSWORD;
                _displayManager->showInitialText("C:");
            }
            break;

        case SHOWING_ENTER_NEW_PASSWORD:
            if (_displayManager->update()) {
                _state = READING_NEW_PASSWORD;
                _displayManager->showInitialText("N:");
            }
            break;

        case SHOWING_CONFIRM_NEW_PASSWORD:
            if (_displayManager->update()) {
                _state = CONFIRMING_NEW_PASSWORD;
                _displayManager->showInitialText("N:");
            }
            break;
    }
    _buzzer->update();

    return;
}

//apply state machine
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
            changePassword();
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


// ================================ SECURITY CHECKS ================================

void DigitalPasswordSystem::checkUnlocked() {
  _displayManager->clear();
  
  if (_passwordManager->check(_input.string))
    _displayManager->showUnlocked();
  else
    _displayManager->showIncorrect();
  
  clear();
}


// ================================ OPERATIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

void DigitalPasswordSystem::handleCurrentPassword() {
    if (!equalStrings(_input.string, _passwordManager->getPassword())) {
        _displayManager->showIncorrect();
        _state = SHOWING_INCORRECT;
    }
    else {
        _state = READING_NEW_PASSWORD;
    }
}

void DigitalPasswordSystem::handleConfirmNewPassword(char *newPassword) {
    if (!equalStrings(_input.string, newPassword)) {
        _displayManager->showPasswordsDontMatch();
        _state = SHOWING_PASSWORDS_DONT_MATCH;
    }
    else {
        _passwordManager->set(newPassword);
        _displayManager->showSuccess();
        _state = SHOWING_SUCCESS;
    }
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