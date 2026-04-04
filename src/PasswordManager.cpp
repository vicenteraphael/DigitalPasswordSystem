#include "PasswordManager.h"

void PasswordManager::set(const char *password) {
    strncpy(_password, password, strlen(password));
    _password[strlen(password)] = '\0';
    _passwordSize = strlen(password);
}

PasswordManager::PasswordManager(const char *password) {
    set(password);
}


char *PasswordManager::getPassword() {
    return _password;
}
uint8_t PasswordManager::getPasswordSize() {
    return _passwordSize;
}


static inline bool equalStrings(const char *string1, const char *string2) {
    return strcmp(string1, string2) == 0;
}

bool PasswordManager::check(const char *string) {
    return equalStrings(string, _password);
}