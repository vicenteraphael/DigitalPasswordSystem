#include <Arduino.h>
#include "DigitalPasswordSystem.h"

// ------------- CONSTANTS -------------

#define ROWS (4)
#define COLUMNS (4)

#define BUZZER_PIN (A5)


// ------------- INSTANCES -------------

byte row_pin[ROWS] = {12, 11, 10, 9};
byte column_pin[COLUMNS] = {8, 7, 6, 5};

char keys[ROWS][COLUMNS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

Keypad keypad = Keypad(makeKeymap(keys), row_pin, column_pin, ROWS, COLUMNS);

LiquidCrystal lcd(4, 3, A0, A1, A2, A3);

DigitalPasswordSystem dps("1234", lcd, keypad, BUZZER_PIN);

// ------------- PROGRAM -------------

void setup() {
  dps.begin(16, 2);
}

void loop() {
  dps.update();
}