#include <Adafruit_NeoPixel.h>
#include "ButtonModule.h"

#define PIN_LEDS    6
#define NUM_LEDS    64
#define PIN_BTN_L   2
#define PIN_BTN_R   3

Adafruit_NeoPixel matrix(NUM_LEDS, PIN_LEDS, NEO_GRB + NEO_KHZ800);

ButtonData btnL, btnR;
ButtonConfig configGral = {
    .activeLow = true,
    .debounceMs = 50,
    .holdThresholdMs = 600,
    .doublePressMs = 300,
    .repeatIntervalMs = 0
};

void setup() {
    matrix.begin();
    matrix.setBrightness(40);
    pinMode(PIN_BTN_L, INPUT_PULLUP);
    pinMode(PIN_BTN_R, INPUT_PULLUP);
    
    Button_Init(&btnL);
    Button_Init(&btnR);
}

void loop() {
    uint32_t now = millis();
    
    // Procesar botones con señales crudas
    Button_Process(&btnL, &configGral, digitalRead(PIN_BTN_L), now);
    Button_Process(&btnR, &configGral, digitalRead(PIN_BTN_R), now);
    
    // Máquina de estados de la aplicación
    if (btnL.state != BTN_STATE_NOT_PRESSED) {
        animarGiro(true);
    } else if (btnR.state != BTN_STATE_NOT_PRESSED) {
        animarGiro(false);
    } else {
        mostrarStop();
    }
}

void mostrarStop() {
    // Encender toda la matriz en rojo
    for(int i=0; i<NUM_LEDS; i++) matrix.setPixelColor(i, matrix.Color(200, 0, 0));
    matrix.show();
}

void animarGiro(bool esIzquierda) {
    static uint32_t lastFrame = 0;
    static int colIndex = 0;
    
    if (millis() - lastFrame < 80) return;
    lastFrame = millis();
    
    matrix.clear();
    uint32_t amber = matrix.Color(255, 120, 0);
    
    // Animación de barrido por columnas (Asumiendo matriz 8x8)
    for (int row = 0; row < 8; row++) {
        for (int c = 0; c <= colIndex; c++) {
            int targetCol = esIzquierda ? (7 - c) : c;
            matrix.setPixelColor(row * 8 + targetCol, amber);
        }
    }
    matrix.show();
    colIndex = (colIndex + 1) % 8;
}
