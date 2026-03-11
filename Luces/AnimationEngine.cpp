#include "AnimationEngine.h"

AnimationEngine::AnimationEngine(Adafruit_NeoPixel* pixels) : _pixels(pixels) {
    _currentAnim = ANIM_IDLE;
    _lastStepTime = 0;
    _lastBlinkTime = 0;
    _currentFrame = 0;
    _blinkState = false;
}

void AnimationEngine::setAnimation(AnimationType type) {
    if (_currentAnim != type) {
        _currentAnim = type;
        _currentFrame = 0;
        _pixels->clear();
    }
}

void AnimationEngine::update(uint32_t now) {
    switch (_currentAnim) {
        case ANIM_IDLE:
        case ANIM_STOP_SOLID:
            renderStop();
            break;
        case ANIM_LEFT_SWIPE:
            renderSwipe(true, now);
            break;
        case ANIM_RIGHT_SWIPE:
            renderSwipe(false, now);
            break;
        case ANIM_HAZARD:
            renderHazard(now);
            break;
    }
}

void AnimationEngine::renderStop() {
    for (int i = 0; i < NUM_LEDS; i++) {
        _pixels->setPixelColor(i, COLOR_STOP);
    }
    _pixels->show();
}

void AnimationEngine::renderSwipe(bool left, uint32_t now) {
    // Control de parpadeo global (1.5 Hz)
    if (now - _lastBlinkTime >= BLINK_PERIOD_MS / 2) {
        _lastBlinkTime = now;
        _blinkState = !_blinkState;
        if (!_blinkState) {
            _pixels->clear();
            _pixels->show();
            _currentFrame = 0;
            return;
        }
    }

    if (!_blinkState) return;

    // Control de velocidad de barrido
    if (now - _lastStepTime >= ANIM_STEP_MS) {
        _lastStepTime = now;
        _pixels->clear();
        for (int r = 0; r < MATRIX_ROWS; r++) {
            for (int c = 0; c <= _currentFrame; c++) {
                int targetCol = left ? (MATRIX_COLS - 1 - c) : c;
                _pixels->setPixelColor(r * MATRIX_COLS + targetCol, COLOR_TURN_ON);
            }
        }
        _pixels->show();
        _currentFrame = (_currentFrame + 1) % MATRIX_COLS;
    }
}

void AnimationEngine::renderHazard(uint32_t now) {
    if (now - _lastBlinkTime >= BLINK_PERIOD_MS / 2) {
        _lastBlinkTime = now;
        _blinkState = !_blinkState;
        uint32_t color = _blinkState ? COLOR_TURN_ON : 0;
        for (int i = 0; i < NUM_LEDS; i++) _pixels->setPixelColor(i, color);
        _pixels->show();
    }
}
