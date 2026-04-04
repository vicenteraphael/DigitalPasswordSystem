#include "DisplayManager.h"

#define WARNING_DELAY (100)

void DisplayManager::setLiquidCrystal(LiquidCrystal &lcd) {
    _lcd = &lcd;
}

void DisplayManager::setCursor(const uint8_t columns, const uint8_t rows, const uint8_t startX, const uint8_t startY) {
    _cursor = new Cursor(columns, rows, *_lcd);
    _cursor->begin(startX, startY);
}

DisplayManager::DisplayManager(LiquidCrystal &lcd, const uint8_t columns, const uint8_t rows, const uint8_t startX, const uint8_t startY) {
    setLiquidCrystal(lcd);
    setCursor(columns, rows, startX, startY);
}

void DisplayManager::print(const char *line1, const char *line2) {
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
    _cursor->reset();
}

void DisplayManager::putChar(char ch) {
    _lcd->print(ch);
    _cursor->increase();
}

void DisplayManager::_delete() {
    _cursor->decrease();
    _cursor->decrease();
    _lcd->print(' ');
}

void DisplayManager::clear() {
    _lcd->clear();
    _cursor->reset();
}

void DisplayManager::showInitialText(const char *initialText) {
    _lcd->clear();
    _lcd->setCursor(0, 0);
    _lcd->print(initialText);
    _cursor->reset();
    _lcd->blink();
}

void DisplayManager::showEnterPassword() {
    print("ENTER PASSWORD");
    _lcd->clear();
}

void DisplayManager::showIncorrect() {
    print("INCORRECT");
    _lcd->clear();
}

void DisplayManager::showUnlocked() {
    print("UNLOCKED");
    _lcd->clear();
}

void DisplayManager::showEnterCurrentPassword() {
    print("ENTER CURRENT", "PASSWORD");
    _lcd->clear();
}

void DisplayManager::showEnterNewPassword() {
    print("ENTER NEW", "PASSWORD");
    _lcd->clear();
}

void DisplayManager::showConfirmNewPassword() {
    print("CONFIRM NEW", "PASSWORD");
    _lcd->clear();
}

void DisplayManager::showPasswordsDontMatch() {
    print("PASSWORDS", "DON'T MATCH");
    _lcd->clear();
}

void DisplayManager::showSuccess() {
    print("SUCCESS");
    _lcd->clear();
}