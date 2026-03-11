#ifndef ANIMATION_ENGINE_H
#define ANIMATION_ENGINE_H

#include <Adafruit_NeoPixel.h>
#include "SystemConfig.h"

typedef enum { 
    ANIM_IDLE, 
    ANIM_LEFT_SWIPE, 
    ANIM_RIGHT_SWIPE, 
    ANIM_STOP_SOLID, 
    ANIM_HAZARD 
} AnimationType;

class AnimationEngine {
public:
    AnimationEngine(Adafruit_NeoPixel* pixels);
    void setAnimation(AnimationType type);
    void update(uint32_t now);

private:
    Adafruit_NeoPixel* _pixels;
    AnimationType _currentAnim;
    uint32_t _lastStepTime;
    uint32_t _lastBlinkTime;
    int _currentFrame;
    bool _blinkState;
    
    void renderStop();
    void renderSwipe(bool left, uint32_t now);
    void renderHazard(uint32_t now);
};

#endif
