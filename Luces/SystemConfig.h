#ifndef SYSTEM_CONFIG_H
#define SYSTEM_CONFIG_H

#include <stdint.h>

// Hardware Pins
#define PIN_LED_MATRIX 6
#define PIN_BTN_LEFT   2
#define PIN_BTN_RIGHT  3

// Matrix Config
#define MATRIX_ROWS    8
#define MATRIX_COLS    8
#define NUM_LEDS       (MATRIX_ROWS * MATRIX_COLS)
#define GLOBAL_BRIGHTNESS 60 

// Automotive Standards
#define BLINK_FREQ_HZ  1.5       
#define BLINK_PERIOD_MS (1000 / BLINK_FREQ_HZ)
#define ANIM_STEP_MS   60        

// Colors (RGB)
const uint32_t COLOR_TURN_OFF = 0x000000;
const uint32_t COLOR_TURN_ON  = 0xFF9600; 
const uint32_t COLOR_STOP     = 0xFF0000; 

#endif
