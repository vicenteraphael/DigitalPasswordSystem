#include "DigitalPasswordSystem.h"

#define WARNING_DELAY (100)

#define G4 (523)
#define BUZZ_DURATION (2000)

static inline bool equal_strings(const char *string1, const char *string2) {
    return strcmp(string1, string2) == 0;
}

// ================================ Custom Constructors ================================

void DigitalPasswordSystem::setPassword(const char* password) {
    strncpy(_password, password, strlen(password) - 1);
    _password[strlen(password) - 1] = '\0';
}

void DigitalPasswordSystem::setLiquidCrystal(LiquidCrystal &lcd) {
    _lcd = &lcd;
}

void DigitalPasswordSystem::setKeypad(Keypad &keypad) {
    _keypad = &keypad;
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


// ================================ Constructors ================================

DigitalPasswordSystem::DigitalPasswordSystem() = default;

DigitalPasswordSystem::DigitalPasswordSystem(const char *password, LiquidCrystal &lcd, Keypad &keypad, int buzzerPin) {
    set(password, lcd, keypad, buzzerPin);
}

void DigitalPasswordSystem::begin(const uint8_t columns, const uint8_t rows, const uint8_t startX, const uint8_t startY) {
    _cursor = new Cursor(columns, rows, *_lcd);
    _cursor->begin(startX, startY);
}

DigitalPasswordSystem::~DigitalPasswordSystem() {
    if (_cursor) delete _cursor;
    if (_buzzer) delete _buzzer;
}


// ================================ INPUT ================================

Operation DigitalPasswordSystem::read_key() {
  _key = _keypad->getKey();

  if (_key) return handle_key();

  _buzzer->update();

  return NONE;
}

Operation DigitalPasswordSystem::handle_key() {
  
    if (_key == ENTER) {
        enter();
        return ENTER;
    }
    else if (_key == CHANGE_PASSWORD){
        change_password();
        return CHANGE_PASSWORD;
    }
    else if (_key == DELETE && _input.index > 0){
        _delete();
        return DELETE;
    } 
    else if (_key == CLEAR) {
        clear();
        return CLEAR;
    } 
    else if (_input.index < _passwordSize - 1) {
        update_input();
    }

    _buzzer->buzz(G4, BUZZ_DURATION);
    
    return DIGIT;
}

// apply state machine!
Input DigitalPasswordSystem::readInput() {
    while (true)
        if (read_key() == ENTER)
            return _input;
}

// password manager
void DigitalPasswordSystem::check_unlocked() {
  _lcd->clear();
  
  if (equal_strings(_input.string, _password)) warning("UNLOCKED");
  else warning("INCORRECT");
  
  clear();
}

// WARNING

void DigitalPasswordSystem::warning(const char *line1, const char *line2) {
  _lcd->clear();
  _lcd->noBlink();

  _lcd->setCursor((16 - strlen(line1)) / 2, 0);
  _lcd->print(line1);

  if (line2 && line2[0] != '\0') {
    _lcd->setCursor((16 - strlen(line2)) / 2, 1);
    _lcd->print(line2);
  }

  delay(WARNING_DELAY);
  _lcd->blink();
}


// ================================ FUNCTIONS ================================

void DigitalPasswordSystem::enter() {
  _input.finish();
}

bool DigitalPasswordSystem::handleCurrentPassword() {
    warning("ENTER CURRENT", "PASSWORD");
    clear();
    _lcd->print("C:");

    return equal_strings(readInput().string, _password);
}

char *DigitalPasswordSystem::readNewPassword() {
    warning("INFORM NEW", "PASSWORD");
    
    _lcd->clear();
    _lcd->print("N:");

    return readInput().string;
}

bool DigitalPasswordSystem::handleConfirmNewPassword(char *newPassword) {
    warning("CONFIRM NEW", "PASSWORD");
    _lcd->clear();
    _lcd->print("N:");

    return equal_strings(readInput().string, newPassword);
}

void DigitalPasswordSystem::change_password() {

    if (!handleCurrentPassword()) {
        warning("INCORRECT");
        clear();
        return;
    }

    char *newPassword = readNewPassword();

    if (!handleConfirmNewPassword(newPassword)) {
        warning("PASSWORDS", "DON'T MATCH");
    }
    else {
        strcpy(_password, newPassword);
        warning("SUCCESS");
    }
}

void DigitalPasswordSystem::clear(){
    _lcd->clear();
    _cursor->reset();

    _input.clear();
}

void DigitalPasswordSystem::_delete(){  
    _input.pop();

    _cursor->decrease();
    _cursor->decrease();
    _lcd->print(' ');
}

void DigitalPasswordSystem::update_input(){
    _input.add(_key);
    _lcd->print(_key);
    
    _cursor->increase();
}