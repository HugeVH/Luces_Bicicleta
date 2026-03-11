#include "ButtonModule.h"

void Button_Init(ButtonData* data) {
    data->state = BTN_STATE_NOT_PRESSED;
    data->lastRawSignal = false;
    data->debouncedSignal = false;
    data->lastTransitionTime = 0;
    data->lastPressTime = 0;
    data->waitingForDouble = false;
    data->holdReported = false;
}

ButtonEvent Button_Process(ButtonData* data, const ButtonConfig* config, bool rawSignal, uint32_t currentTicks) {
    ButtonEvent event = BTN_EVENT_NONE;
    bool active = config->activeLow ? !rawSignal : rawSignal;

    if (active != data->lastRawSignal) {
        data->lastTransitionTime = currentTicks;
    }

    if ((currentTicks - data->lastTransitionTime) >= config->debounceMs) {
        bool prevDebounced = data->debouncedSignal;
        data->debouncedSignal = active;

        if (data->debouncedSignal && !prevDebounced) {
            data->state = BTN_STATE_PRESSED;
            event = BTN_EVENT_PRESS;
            if (data->waitingForDouble && (currentTicks - data->lastPressTime) <= config->doublePressMs) {
                event = BTN_EVENT_DOUBLE_PRESS;
                data->waitingForDouble = false;
            } else {
                data->waitingForDouble = true;
                data->lastPressTime = currentTicks;
            }
            data->holdReported = false;
        } else if (!data->debouncedSignal && prevDebounced) {
            data->state = BTN_STATE_NOT_PRESSED;
            event = BTN_EVENT_RELEASE;
        }
    }

    if (data->debouncedSignal && !data->holdReported) {
        if ((currentTicks - data->lastTransitionTime) >= config->holdThresholdMs) {
            data->state = BTN_STATE_HELD;
            event = BTN_EVENT_HOLD;
            data->holdReported = true;
        }
    }

    if (data->waitingForDouble && (currentTicks - data->lastPressTime) > config->doublePressMs) {
        data->waitingForDouble = false;
    }

    data->lastRawSignal = active;
    return event;
}
