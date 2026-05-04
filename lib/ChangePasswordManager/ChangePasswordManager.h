#ifndef CHANGEPASSWORDCONTROLLER_H
#define CHANGEPASSWORDCONTROLLER_H

#include <KeypadManager.h>
#include <DisplayManager.h>
#include <PasswordManager.h>
#include <StateMachineManager.h>
#include <Input.h>
#include <LCD_MaxSize.h>

class ChangePasswordManager {
    private:
        char _newPassword[LCD_MAX_SIZE];

        DisplayManager _displayManager;
        KeypadManager _keypadManager;
        PasswordManager _passwordManager;
        Input _input;

        StateMachineManager _stateMachineManager;

    public:
        ChangePasswordManager(
            DisplayManager &displayManager,
            KeypadManager &keypadManager,
            PasswordManager &passwordManager,
            Input &input
        );

        void handleReadingCurrentPassword();
        void checkCurrentPassword();

        void handleReadingNewPassword();
        void handleConfirmingNewPassword();
        void checkConfirmNewPassword();

        void setNewPassword(const char *string);

        void onEnterState();
};

#endif