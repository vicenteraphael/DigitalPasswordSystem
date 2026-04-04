#include "DigitalPasswordSystem.h"

#define G4 (523)
#define BUZZ_DURATION (2000)


// ================================ Custom Constructors ================================

void DigitalPasswordSystem::setPassword(const char* password) {
    passwordManager->set(password);
}

void DigitalPasswordSystem::setLiquidCrystal(LiquidCrystal &lcd) {
    displayManager->setLiquidCrystal(lcd);
}

void DigitalPasswordSystem::setKeypad(Keypad &keypad) {
    keypadManager->set(keypad);
}

void DigitalPasswordSystem::setBuzzer(int buzzerPin) {
    _buzzer = new Buzzer(buzzerPin);
}

void DigitalPasswordSystem::set(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) {
    setPassword(password);
    setLiquidCrystal(lcd);
    setKeypad(keypad);
    setBuzzer(buzzerPin);
}

void DigitalPasswordSystem::begin(const uint8_t columns, const uint8_t rows, const uint8_t startX, const uint8_t startY) {
    displayManager->setCursor(columns, rows, startX, startY);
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


// ================================ INPUT ================================

Input DigitalPasswordSystem::readInput() {
    while (true)
        if (keypadManager->readKey() == ENTER)
            return _input;
}

KeyType DigitalPasswordSystem::handleKey() {
  
    switch (keypadManager->_key) {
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
            if (_input.index < passwordManager->getPasswordSize() - 1) {
                updateInput();
                return DIGIT;
            }
    }

    _buzzer->buzz(G4, BUZZ_DURATION);
    
    return NONE;
}

// password manager
void DigitalPasswordSystem::checkUnlocked() {
  displayManager->clear();
  
  if (passwordManager->check(_input.string))
    displayManager->showUnlocked();
  else
    displayManager->showIncorrect();
  
  clear();
}


// ================================ FUNCTIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

bool DigitalPasswordSystem::handleCurrentPassword() {
    displayManager->showEnterCurrentPassword();

    displayManager->showInitialText("C:");

    return strcmp(readInput().string, passwordManager->getPassword()) == 0;
}

char *DigitalPasswordSystem::readNewPassword() {
    displayManager->showEnterNewPassword();

    displayManager->showInitialText("N:");

    return readInput().string;
}

bool DigitalPasswordSystem::handleConfirmNewPassword(char *newPassword) {
    displayManager->showConfirmNewPassword();
    
    displayManager->showInitialText("N:");

    return strcmp(readInput().string, newPassword) == 0;
}

void DigitalPasswordSystem::changePassword() {

    if (!handleCurrentPassword()) {
        displayManager->showIncorrect();
        return;
    }

    char *newPassword = readNewPassword();

    if (!handleConfirmNewPassword(newPassword)) {
        displayManager->showPasswordsDontMatch();
    }
    else {
        passwordManager->set(newPassword);
        displayManager->showSuccess();
    }
}

void DigitalPasswordSystem::clear(){
    displayManager->clear();
    _input.clear();
}

void DigitalPasswordSystem::_delete(){  
    _input.pop();
    displayManager->_delete();
}

void DigitalPasswordSystem::updateInput(){
    _input.add(keypadManager->_key);
    displayManager->putChar(keypadManager->_key);
}