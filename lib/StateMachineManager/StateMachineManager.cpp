#include "StateMachineManager.h"

void StateMachineManager::goTo(State state) {
    _state = state;
    if (_onEnter) _onEnter();
}

void StateMachineManager::startTransitionTo(State nextState) {
    //_input.clear();
    _state = WAITING_UI;
    _nextState = nextState;
}

void StateMachineManager::UItransitionTo(State state) {
    _state = state;
    _nextState = NONE;
    if (_onEnter) _onEnter();
}

void StateMachineManager::onEnterState(void (*func)()) {
    _onEnter = func;
}