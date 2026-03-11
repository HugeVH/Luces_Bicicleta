# Plan de Proyecto: Sistema de Luces Direccionales y STOP

Este proyecto implementa un sistema de señalización electrónica para vehículos (como bicicletas o scooters) utilizando una matriz de LEDs direccionables (WS2812B) y un módulo de procesamiento de botones avanzado.

## 1. Diseño del Sistema

El sistema monitoriza dos botones físicos (Izquierdo y Derecho) para activar animaciones secuenciales en una matriz de LEDs. 
- **Reposo (STOP):** Cuando no se detecta giro, la matriz muestra un color rojo fijo (señal de freno/presencia).
- **Giro Izquierdo:** Animación de barrido ámbar hacia la izquierda.
- **Giro Derecho:** Animación de barrido ámbar hacia la derecha.
- **Seguridad:** El procesamiento de botones elimina rebotes y permite detectar presiones largas o dobles para futuras expansiones de funciones.

## 2. Arquitectura del Software

El software sigue un modelo de capas para maximizar la portabilidad:
1. **Capa de Aplicación (Main):** Gestiona el bucle principal, lee los pines físicos y controla las animaciones de los LEDs.
2. **Módulo de Botones (Core):** Librería independiente del hardware que procesa señales "crudas" para generar eventos y estados estables.
3. **Capa de Abstracción de Hardware (HAL):** Interacción directa con los registros o librerías del microcontrolador (Adafruit NeoPixel para LEDs, `digitalRead` para botones).

## 3. Lista de Componentes

| Componente | Cantidad | Descripción |
| :--- | :--- | :--- |
| Microcontrolador | 1 | Arduino Nano, Uno o ESP32 |
| Matriz LED WS2812B | 1 | Matriz 8x8 o tira direccionable |
| Botones Push | 2 | Pulsadores momentáneos NA |
| Fuente de Poder | 1 | 5V DC (mínimo 2A) |
| Resistencias | 2 | 10kΩ (opcional si se usa INPUT_PULLUP) |
| Capacitor | 1 | 1000uF para protección de LEDs |

## 4. Diagrama de Conexión

```text
       +-----------------------+
       |   Microcontrolador    |
       |     (ESP32/Arduino)   |
       +-------+-------+-------+
               |       |
      [Pin 6]--+       +--[Pin 2]----[Boton Izq]----(GND)
               |       |
      (Matriz) |       +--[Pin 3]----[Boton Der]----(GND)
      (WS2812B)|
               |
      [5V]-----+-------(Fuente 5V)
      [GND]----+-------(GND)
```

## 5. Módulo de Botones Reutilizable (`ButtonModule`)

### `ButtonModule.h`
```cpp
#ifndef BUTTON_MODULE_H
#define BUTTON_MODULE_H

#include <stdint.h>
#include <stdbool.h>

// Estados estables del botón
typedef enum {
    BTN_STATE_NOT_PRESSED,
    BTN_STATE_PRESSED,
    BTN_STATE_HELD
} ButtonState;

// Eventos generados
typedef enum {
    BTN_EVENT_NONE,
    BTN_EVENT_PRESS,
    BTN_EVENT_RELEASE,
    BTN_EVENT_DOUBLE_PRESS,
    BTN_EVENT_HOLD,
    BTN_EVENT_REPEAT
} ButtonEvent;

// Configuración configurable por el usuario
typedef struct {
    bool activeLow;          // true si el botón cierra a tierra
    uint32_t debounceMs;     // Tiempo de estabilización
    uint32_t holdThresholdMs; // Tiempo para considerar "presión larga"
    uint32_t doublePressMs;  // Ventana para doble presión
    uint32_t repeatIntervalMs; // Intervalo de repetición en HOLD
} ButtonConfig;

// Estructura de estado (administrada por el programa principal)
typedef struct {
    ButtonState state;
    bool lastRawSignal;
    bool debouncedSignal;
    uint32_t lastTransitionTime;
    uint32_t lastPressTime;
    uint32_t lastRepeatTime;
    bool waitingForDouble;
    bool holdReported;
} ButtonData;

void Button_Init(ButtonData* data);
ButtonEvent Button_Process(ButtonData* data, const ButtonConfig* config, bool rawSignal, uint32_t currentTicks);

#endif
```

### `ButtonModule.cpp`
```cpp
#include "ButtonModule.h"

void Button_Init(ButtonData* data) {
    data->state = BTN_STATE_NOT_PRESSED;
    data->lastRawSignal = false;
    data->debouncedSignal = false;
    data->lastTransitionTime = 0;
    data->lastPressTime = 0;
    data->lastRepeatTime = 0;
    data->waitingForDouble = false;
    data->holdReported = false;
}

ButtonEvent Button_Process(ButtonData* data, const ButtonConfig* config, bool rawSignal, uint32_t currentTicks) {
    ButtonEvent event = BTN_EVENT_NONE;
    bool active = config->activeLow ? !rawSignal : rawSignal;

    // Debounce: Solo procesamos si la señal es estable por N ms
    if (active != data->lastRawSignal) {
        data->lastTransitionTime = currentTicks;
    }

    if ((currentTicks - data->lastTransitionTime) >= config->debounceMs) {
        bool prevDebounced = data->debouncedSignal;
        data->debouncedSignal = active;

        // Detección de flanco ascendente (Presión)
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
            data->lastRepeatTime = currentTicks;
        } 
        // Detección de flanco descendente (Liberación)
        else if (!data->debouncedSignal && prevDebounced) {
            data->state = BTN_STATE_NOT_PRESSED;
            event = BTN_EVENT_RELEASE;
        }
    }

    // Lógica de Hold y Repeat
    if (data->debouncedSignal) {
        uint32_t timeActive = currentTicks - data->lastTransitionTime;
        
        if (!data->holdReported && timeActive >= config->holdThresholdMs) {
            data->state = BTN_STATE_HELD;
            event = BTN_EVENT_HOLD;
            data->holdReported = true;
            data->lastRepeatTime = currentTicks;
        }
        
        if (data->holdReported && config->repeatIntervalMs > 0) {
            if ((currentTicks - data->lastRepeatTime) >= config->repeatIntervalMs) {
                event = BTN_EVENT_REPEAT;
                data->lastRepeatTime = currentTicks;
            }
        }
    }

    if (data->waitingForDouble && (currentTicks - data->lastPressTime) > config->doublePressMs) {
        data->waitingForDouble = false;
    }

    data->lastRawSignal = active;
    return event;
}
```

## 6. Integración con el Sistema de Luces (`LucesDireccionales.ino`)

```cpp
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
```
