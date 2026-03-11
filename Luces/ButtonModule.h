#ifndef BUTTON_MODULE_H
#define BUTTON_MODULE_H

#include <stdint.h>
#include <stdbool.h>

typedef enum { BTN_STATE_NOT_PRESSED, BTN_STATE_PRESSED, BTN_STATE_HELD } ButtonState;
typedef enum { BTN_EVENT_NONE, BTN_EVENT_PRESS, BTN_EVENT_RELEASE, BTN_EVENT_DOUBLE_PRESS, BTN_EVENT_HOLD } ButtonEvent;

typedef struct {
    bool activeLow;
    uint32_t debounceMs;
    uint32_t holdThresholdMs;
    uint32_t doublePressMs;
} ButtonConfig;

typedef struct {
    ButtonState state;
    bool lastRawSignal;
    bool debouncedSignal;
    uint32_t lastTransitionTime;
    uint32_t lastPressTime;
    bool waitingForDouble;
    bool holdReported;
} ButtonData;

void Button_Init(ButtonData* data);
ButtonEvent Button_Process(ButtonData* data, const ButtonConfig* config, bool rawSignal, uint32_t currentTicks);

#endif
