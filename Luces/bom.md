# Bill of Materials (BOM) - Sistema de Luces Direccionales Profesional

Este documento detalla los componentes necesarios para construir el sistema de luces direccionales y de freno basado en la arquitectura de software refactorizada.

## 1. Componentes Principales

| Cantidad | Componente | Descripción Técnica | Función en el Proyecto |
| :--- | :--- | :--- | :--- |
| 1 | **Microcontrolador** | Arduino Nano, Uno o ESP32 | Cerebro del sistema (Control de FSM y Animaciones) |
| 1 | **Matriz de LEDs** | Matriz 8x8 WS2812B (NeoPixel) | Interfaz visual de señalización (Ámbar/Rojo) |
| 2 | **Pulsadores** | Push Button NA (Normalmente Abiertos) | Control de giro (Izquierda / Derecha) |

## 2. Componentes de Protección y Estabilidad

| Cantidad | Componente | Valor / Especificación | Función en el Proyecto |
| :--- | :--- | :--- | :--- |
| 1 | **Capacitor Electrolítico** | 1000 µF / 10V (mínimo) | Protección contra picos de corriente en los LEDs |
| 1 | **Resistencia (Protección)** | 330Ω o 470Ω | Protección del pin de datos (DIN) del primer LED |
| 1 | **Fuente de Alimentación** | 5V DC / 2A (mínimo) | Suministro de energía para matriz y MCU |

## 3. Accesorios y Montaje

| Cantidad | Componente | Función |
| :--- | :--- | :--- |
| 1 | **Protoboard o Placa** | Base para el montaje del circuito |
| 1 | **Set de Cables Jumper** | Conexiones entre componentes |
| 1 | **Conector Jack DC** | (Opcional) Para conectar la fuente de 5V fácilmente |

## 4. Notas Técnicas Importantes

1.  **Tierra Común (GND):** Es crítico que el pin GND de la matriz LED, el GND del microcontrolador y el GND de la fuente de alimentación estén unidos en un solo punto.
2.  **Consumo de Corriente:** Aunque el software limita el brillo global a un nivel seguro, una matriz de 64 LEDs puede consumir picos altos. No alimentes la matriz directamente desde el pin de 5V del Arduino; conéctala directamente a la fuente de alimentación externa.
3.  **Resistencia de Datos:** Coloca la resistencia lo más cerca posible del pin `DIN` de la matriz LED para filtrar el ruido en la línea de señal.
