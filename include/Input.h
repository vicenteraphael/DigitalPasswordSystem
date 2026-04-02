#ifndef INPUT_H
#define INPUT_H

#include <Arduino.h>

#define MAX_SIZE (28)

struct Input {
    char string[MAX_SIZE];
    uint8_t size = 0;
    uint8_t index = 0;

    void add(char key);
    void pop();
    void clear();
    void finish();
};

#endif