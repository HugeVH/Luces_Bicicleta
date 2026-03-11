#ifndef STATE_MACHINE_H
#define STATE_MACHINE_H

#include "ButtonModule.h"
#include "AnimationEngine.h"

class StateMachine {
public:
    StateMachine(AnimationEngine* engine);
    void processEvents(ButtonEvent evL, ButtonEvent evR, ButtonState stL, ButtonState stR);

private:
    AnimationEngine* _engine;
};

#endif
