#include "ChangePasswordManager.h"
#include <EqualStrings.h>
#include <KeyType.h>

ChangePasswordManager::ChangePasswordManager(
    DisplayManager &displayManager,
    KeypadManager &keypadManager,
    PasswordManager &passwordManager,
    Input &input
    ): 
    _displayManager(displayManager),
    _keypadManager(keypadManager),
    _passwordManager(passwordManager),
    _input(input) {
        _stateMachineManager.onEnterState(onEnterState);
    }

void ChangePasswordManager::onEnterState() {
    switch(_stateMachineManager._state) {
        case READING_NEW_PASSWORD:
        case CONFIRMING_NEW_PASSWORD:
            _displayManager.showInitialText("N:");
            break;
        default:
            break;
    }
}

void ChangePasswordManager::handleReadingCurrentPassword() {
    if (_keypadManager.readKey() == KEY_ENTER) {
        checkCurrentPassword();
    }
}

void ChangePasswordManager::checkCurrentPassword() {
    if (!equalStrings(_input.string, _passwordManager.getPassword())) {
        _displayManager.showIncorrect();
        _stateMachineManager.startTransitionTo(READING_PASSWORD);
    }
    else {
        _displayManager.showEnterNewPassword();
        _stateMachineManager.startTransitionTo(READING_NEW_PASSWORD);
    }
}

void ChangePasswordManager::handleReadingNewPassword() {
    if (_keypadManager.readKey() == KEY_ENTER) {
        setNewPassword(_input.string);
        _displayManager.showConfirmNewPassword();
        _stateMachineManager.startTransitionTo(CONFIRMING_NEW_PASSWORD);
    }
}

void ChangePasswordManager::handleConfirmingNewPassword() {
    if (_keypadManager.readKey() == KEY_ENTER) {
        checkConfirmNewPassword();
    }
}

void ChangePasswordManager::checkConfirmNewPassword() {
    if (!equalStrings(_input.string, _newPassword)) {
        _displayManager.showPasswordsDontMatch();
        _stateMachineManager.startTransitionTo(READING_PASSWORD);
    }
    else {
        _passwordManager.set(_newPassword);
        _displayManager.showSuccess();
        _stateMachineManager.startTransitionTo(READING_PASSWORD);
    }
}

void ChangePasswordManager::setNewPassword(const char *string) {
    strcpy(_newPassword, string);
}