#ifndef PASSWORDMANAGER_H
#define PASSWORDMANAGER_H

#include <Arduino.h>
#include <LCD_MaxSize.h>

class PasswordManager {
    
    private:
        char _password[LCD_MAX_SIZE];
        uint8_t _passwordSize = 0;

    public:
        PasswordManager(const char *password);
        char *getPassword();
        uint8_t getPasswordSize();

        void set(const char *password);
        bool check(const char *string);
};

#endif