# Guía de Diseño de PCB en KiCad

Has inicializado con éxito el proyecto de KiCad para el sistema de luces. Sigue estos pasos para completar el diseño:

## 1. Importación de Componentes (Esquemático)
Abre `Luces.kicad_sch` y añade los siguientes componentes desde las librerías estándar (`A` para añadir):
*   **MCU:** Busca `Arduino_Nano` o `ESP32-DevKit-V1`.
*   **Matriz LED:** Si usas un módulo externo, usa un conector de 3 pines (`Conn_01x03_Male`). Si diseñas la matriz en la placa, usa el componente `WS2812B`.
*   **Botones:** Busca `SW_Push`.
*   **Capacitor:** Busca `C_Polarized_US` (1000uF).
*   **Resistencia:** Busca `R` (470Ω).

## 2. Asignación de Footprints
Asocia cada símbolo con su huella física:
*   Para el Arduino Nano: `Module:Arduino_Nano`.
*   Para los botones: `Button_Switch_THT:SW_PUSH_6mm`.
*   Para el capacitor: `Capacitor_THT:CP_Radial_D8.0mm_P3.50mm`.

## 3. Ruteo de la Placa
Abre `Luces.kicad_pcb` e importa los cambios del esquemático (`F8`).
*   **Ancho de pista:** Usa pistas de al menos **0.5mm** para las líneas de alimentación (5V y GND) debido al consumo de los LEDs. Para la línea de datos (D6), puedes usar **0.25mm**.
*   **Plano de Tierra:** Crea una zona de relleno (`Ctrl+Shift+Z`) para GND en ambas capas para reducir el ruido.

## 4. Notas de Fabricación
Si vas a fabricar la placa (JLCPCB, PCBWay, etc.), exporta los archivos **Gerber** y el archivo de perforaciones **Drill** desde el menú `File > Fabrication Outputs`.
