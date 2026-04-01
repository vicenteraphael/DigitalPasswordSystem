#ifndef DIGITALPASSWORDSYSTEM_H
#define DIGITALPASSWORDSYSTEM_H

#include <Arduino.h>

#define MAX_SIZE (28)

struct Input {
    char string[MAX_SIZE];
    uint8_t size = strlen(string);
    uint8_t index = 0;

    void addChar(char key);
    void removeChar(char key);
    void clearInput();
};

class DigitalPasswordSystem {
    private:
        uint8_t _passwordSize = 5;
        char _password[5] = "5792";

        Input input;
        char _key;

        bool read_key(const char text[]);
        bool print_key(char key, const char text[]);
        void check_unlocked(const char[]);

    public:
        DigitalPasswordSystem(char password[]);

        void enter();
        void change_password();
        void clear(const char text[]);
        void _delete();
        void update_input();

};

#endif