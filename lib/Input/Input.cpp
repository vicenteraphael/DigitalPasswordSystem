#include "Input.h"

void Input::add(char key){
    if (index < LCD_MAX_SIZE - 1) {
        string[index++] = key;
        string[index] = '\0';
        ++size;
    }
}

void Input::pop(){
    if (index > 0) {
        string[--index] = '\0';
        --size;
    }
}

void Input::clear(){
    string[0] = '\0';
    size = 0;
    index = 0;
}

void Input::finish(){
    string[index] = '\0';
}