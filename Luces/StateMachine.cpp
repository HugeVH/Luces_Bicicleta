#include "StateMachine.h"

StateMachine::StateMachine(AnimationEngine* engine) : _engine(engine) {}

void StateMachine::processEvents(ButtonEvent evL, ButtonEvent evR, ButtonState stL, ButtonState stR) {
    // Lógica de prioridad
    if (stL == BTN_STATE_PRESSED || stL == BTN_STATE_HELD) {
        _engine->setAnimation(ANIM_LEFT_SWIPE);
    } 
    else if (stR == BTN_STATE_PRESSED || stR == BTN_STATE_HELD) {
        _engine->setAnimation(ANIM_RIGHT_SWIPE);
    } 
    else if (evL == BTN_EVENT_DOUBLE_PRESS || evR == BTN_EVENT_DOUBLE_PRESS) {
        // Ejemplo de modo futuro
        _engine->setAnimation(ANIM_HAZARD);
    }
    else {
        _engine->setAnimation(ANIM_STOP_SOLID);
    }
}
