#include "DigitalPasswordSystem.h"

#define G4 (523)
#define BUZZ_DURATION (2000)


// ================================ Custom Constructors ================================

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


// ================================ Constructors ================================

DigitalPasswordSystem::DigitalPasswordSystem() = default;

DigitalPasswordSystem::DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) {
    set(password, lcd, keypad, buzzerPin);
}

// Destructor
DigitalPasswordSystem::~DigitalPasswordSystem() {
    if (_buzzer) delete _buzzer;
}

void DigitalPasswordSystem::begin(const uint8_t columns, const uint8_t rows) {
    _displayManager->begin(columns, rows);
}


// ================================ INPUT ================================


//apply state machine
Input DigitalPasswordSystem::readInput() {
    while (true) {
        _key = _keypadManager->readKey();
        KeyType operation = handleKey();
        if (operation == ENTER)
            return _input;
    }
}

KeyType DigitalPasswordSystem::handleKey() {
  
    switch (_key) {
        case ENTER:
            enter();
            return ENTER;
        case CHANGE_PASSWORD:
            changePassword();
            return CHANGE_PASSWORD;
        case DELETE:
            _delete();
            return DELETE;
        case CLEAR:
            clear();
            return CLEAR;
        default:
            if (_input.index < MAX_SIZE - 1) {
                updateInput();
                return DIGIT;
            }
    }

    _buzzer->start(G4, BUZZ_DURATION);
    
    return NONE;
}

// password manager
void DigitalPasswordSystem::checkUnlocked() {
  _displayManager->clear();
  
  if (_passwordManager->check(_input.string))
    _displayManager->showUnlocked();
  else
    _displayManager->showIncorrect();
  
  clear();
}


// ================================ FUNCTIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

bool DigitalPasswordSystem::handleCurrentPassword() {
    _displayManager->showEnterCurrentPassword();

    _displayManager->showInitialText("C:");

    return strcmp(readInput().string, _passwordManager->getPassword()) == 0;
}

char *DigitalPasswordSystem::readNewPassword() {
    _displayManager->showEnterNewPassword();

    _displayManager->showInitialText("N:");

    return readInput().string;
}

bool DigitalPasswordSystem::handleConfirmNewPassword(char *newPassword) {
    _displayManager->showConfirmNewPassword();
    
    _displayManager->showInitialText("N:");

    return strcmp(readInput().string, newPassword) == 0;
}

void DigitalPasswordSystem::changePassword() {

    if (!handleCurrentPassword()) {
        _displayManager->showIncorrect();
        return;
    }

    char newPassword[MAX_SIZE];
    strcpy(newPassword, readNewPassword());

    if (!handleConfirmNewPassword(newPassword)) {
        _displayManager->showPasswordsDontMatch();
    }
    else {
        _passwordManager->set(newPassword);
        _displayManager->showSuccess();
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