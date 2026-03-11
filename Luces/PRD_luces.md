Desarrolla un proyecto electrónico para un sistema de luces direccionales usando una matriz de LEDs direccionables.

Objetivo del sistema:
Crear un sistema que simule las luces direccionales y de stop de un vehículo utilizando una matriz de LEDs direccionables y dos botones físicos para el control.

Hardware base:

* Microcontrolador (Arduino, ESP32 o similar).
* Matriz de LEDs direccionables (por ejemplo WS2812B / NeoPixel).
* Dos botones físicos (izquierda y derecha).
* Fuente de alimentación adecuada.

Funcionamiento del sistema:

1. Botón izquierdo:
   Al presionarlo se activará la direccional izquierda.
   Los LEDs del lado izquierdo de la matriz deben encenderse con una animación secuencial (tipo desplazamiento) simulando la direccional de un vehículo.

2. Botón derecho:
   Al presionarlo se activará la direccional derecha.
   Los LEDs del lado derecho deben encenderse con una animación secuencial en dirección opuesta.

3. Estado STOP:
   Cuando ningún botón esté presionado, el sistema mostrará una señal de STOP encendiendo los LEDs centrales o toda la matriz en color rojo.

Arquitectura del manejo de botones:

Implementar un módulo reutilizable de procesamiento de botones que convierta la señal cruda del botón en estados y eventos estables. Este módulo debe:

* Procesar la señal cruda (pressed / not pressed).
* Utilizar un tiempo de referencia proporcionado por el sistema (ticks o timestamp).
* Aplicar debounce por software para eliminar rebotes mecánicos.
* Generar estados estables del botón como:

  * Not Pressed
  * Pressed
  * Held

Eventos detectados:

* Press
* Release
* Double Press (opcional)
* Hold (opcional)
* Repeat (opcional)

Características del módulo de botones:

* Debe ser independiente del hardware (no leer directamente pines GPIO).
* No debe usar variables globales ni estado interno oculto.
* Todo el estado del botón debe almacenarse en una estructura externa administrada por el programa principal.
* La lógica debe ser determinística, portable y reutilizable.
* Los parámetros de comportamiento deben configurarse mediante una tabla de configuración que incluya:

  * Polaridad activa
  * Tiempo de debounce
  * Ventana de doble presión
  * Umbral de hold
  * Intervalo de repetición

El módulo debe garantizar que rebotes o transiciones rápidas no generen eventos falsos.

Entrega esperada:

* Explicación del diseño del sistema.
* Arquitectura del software.
* Lista de componentes.
* Diagrama de conexión.
* Código completo comentado.
* Implementación del módulo de botones reutilizable.
* Ejemplo de integración del módulo con el control de las direccionales.
