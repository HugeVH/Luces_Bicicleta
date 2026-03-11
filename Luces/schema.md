# Esquema de Conexión y Plan de Pruebas

Este documento describe la interconexión física de los componentes y el protocolo de validación para asegurar el correcto funcionamiento del sistema de luces.

## 1. Diagrama de Conexión (Esquemático ASCII)

```text
                                +-----------------------+
        [ Fuente 5V DC ]        |   Microcontrolador    |
             |                  |   (Arduino / ESP32)   |
             +-----------[5V]---| VIN / 5V              |
             |           |      |                       |
             |      [Capacitor] |          [PIN 6]------+----[Resistencia 470Ω]----( DIN Matriz )
             |      [ 1000uF  ] |                       |
             +----------[GND]---| GND      [PIN 2]------+----[Boton Izq]----( GND )
             |                  |                       |
             |                  |          [PIN 3]------+----[Boton Der]----( GND )
             |                  +-----------------------+
             |
             +--------------------------------------------------------------( GND Matriz )
             |
             +--------------------------------------------------------------( 5V Matriz  )
```

## 2. Tabla de Asignación de Pines

| Componente | Pin Microcontrolador | Pin Componente | Notas |
| :--- | :--- | :--- | :--- |
| **Matriz LED** | D6 (PWM) | DIN | Usar resistencia de 470Ω en serie |
| **Botón Izquierdo** | D2 (Interrupt) | Pin A | Configurado como INPUT_PULLUP |
| **Botón Derecho** | D3 (Interrupt) | Pin A | Configurado como INPUT_PULLUP |
| **Alimentación** | VIN / 5V | VCC | Fuente externa de 5V/2A recomendada |
| **Tierra** | GND | GND | **Común** para Fuente, MCU y Matriz |

## 3. Mejores Prácticas de Montaje

1.  **Protección de Datos:** La resistencia entre el Pin 6 y el DIN de la matriz evita que los picos de voltaje dañen el primer LED direccionable.
2.  **Estabilización de Energía:** El capacitor de 1000uF debe estar lo más cerca posible de los pines de alimentación (VCC/GND) de la matriz LED para compensar los cambios bruscos de corriente durante las animaciones.
3.  **Tierra Común:** Asegúrate de que todas las tierras (GND) estén interconectadas; de lo contrario, la señal de datos será errática.

---

## 4. Plan de Pruebas (Validación de Software y Hardware)

Para asegurar que el sistema cumple con los requisitos, realiza las siguientes pruebas:

### Prueba A: Validación de Encendido (IDLE)
*   **Acción:** Conectar la alimentación sin presionar ningún botón.
*   **Resultado Esperado:** La matriz debe encenderse completamente en **ROJO** (Estado STOP/IDLE) con el brillo configurado.

### Prueba B: Direccional Izquierda (Básico)
*   **Acción:** Presionar y mantener el Botón Izquierdo.
*   **Resultado Esperado:**
    *   La luz roja se apaga.
    *   Inicia animación secuencial ámbar hacia la izquierda.
    *   La animación debe seguir el ritmo de **1.5 Hz** (parpadeo automotriz).

### Prueba C: Prioridad de Señal
*   **Acción:** Mientras mantienes el Botón Izquierdo, presiona el Botón Derecho.
*   **Resultado Esperado:** El sistema debe priorizar una de las señales o detenerse (según la lógica definida en `StateMachine.cpp`) para evitar señales ambiguas.

### Prueba D: Detección de Evento Doble Presión (HAZARD)
*   **Acción:** Presionar rápidamente dos veces cualquiera de los botones.
*   **Resultado Esperado:** La matriz debe entrar en modo de emergencia (toda la matriz parpadeando en ámbar al unísono).

### Prueba E: Retorno a STOP
*   **Acción:** Liberar todos los botones.
*   **Resultado Esperado:** La matriz debe volver instantáneamente al color **ROJO** sólido.
