#include "Input.h"

void Input::add(char key){
    string[index++] = key;
    ++size;
}

void Input::pop(){
    string[index--] = '\0';
    --size;
}

void Input::clear(){
    string[0] = '\0';
    size = 0;
    index = 0;
}

void Input::finish(){
    string[index--] = '\0';
}