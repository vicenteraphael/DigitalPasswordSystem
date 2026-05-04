#ifndef STATEMACHINEMANAGER_H
#define STATEMACHINEMANAGER_H

enum State {
    READING_PASSWORD,
    CHECKING_PASSWORD,

    READING_CURRENT_PASSWORD,
    READING_NEW_PASSWORD,
    CONFIRMING_NEW_PASSWORD,

    UNLOCKED,
    WAITING_UI,

    ERROR_STATE,

    NONE
};

struct StateMachineManager {
    State _state = NONE;
    State _nextState = NONE;

    void (*_onEnter)() = nullptr;

    void onEnterState(void (*func)());

    void goTo(State state);
    void startTransitionTo(State state);
    void UItransitionTo(State state);
};


#endif