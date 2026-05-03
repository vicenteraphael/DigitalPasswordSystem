#ifndef INPUT_H
#define INPUT_H

#include <stdint.h>
#include <LCD_MaxSize.h>

struct Input {
    char string[LCD_MAX_SIZE];
    uint8_t size = 0;
    uint8_t index = 0;

    void add(char key);
    void pop();
    void clear();
    void finish();
};

#endif