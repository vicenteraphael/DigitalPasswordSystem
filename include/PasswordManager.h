#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <Arduino.h>

#define MAX_SIZE (28)

class PasswordManager {
    
    private:
        char _password[MAX_SIZE];
        uint8_t _passwordSize = strlen(_password);

    public:
        PasswordManager(const char *password);
        char *getPassword();
        uint8_t getPasswordSize();

        void set(const char *password);
        bool check(const char *string);
};

#endif