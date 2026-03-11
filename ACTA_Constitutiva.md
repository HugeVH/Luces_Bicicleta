Project Charter: Sistema de Iluminación Inteligente para Bicicletas (Project "SafeCycle")
1. Propósito y Justificación

El proyecto surge de la necesidad de mejorar la seguridad vial de los ciclistas urbanos. Actualmente, las señales manuales son poco visibles de noche o en condiciones climáticas adversas. Este sistema embebido permitirá al usuario indicar giros y frenado mediante una matriz LED de alta visibilidad, controlada de forma inalámbrica.
2. Objetivos del Proyecto (SMART)

    Técnico: Desarrollar un prototipo funcional de sistema embebido que controle una matriz LED con una latencia de respuesta menor a 200ms.

    Operativo: Lograr una autonomía de batería de al menos 10 horas de uso continuo.

    Comercial: Finalizar el diseño de hardware y el firmware base en un plazo de [Insertar Semanas] semanas.

    Calidad: Cumplir con la norma de estanqueidad IP65 para resistencia a lluvia y polvo.

3. Entregables Principales

Para que el proyecto se considere exitoso, se deben entregar:

    Hardware: PCB diseñado y ensamblado (Microcontrolador + Driver de LED + Módulo de comunicación).

    Firmware: Código fuente documentado con lógica de control de luces, estados de parpadeo y gestión de energía.

    Interfaz de Control: Control remoto físico (montado en manubrio) o Aplicación móvil funcional.

    Carcasa (Enclosure): Diseño 3D optimizado para montaje universal en bicicletas.

    Documentación Técnica: Manual de usuario, diagrama de arquitectura y reporte de pruebas de estrés.

4. Stakeholders Clave (Interesados)
Rol	Responsabilidad
Project Manager	Gestión de tiempos, recursos y mitigación de riesgos.
Ingeniero de Firmware	Desarrollo de la lógica en C/C++ y optimización de periféricos.
Diseñador de Hardware	Diseño del esquemático y layout de la PCB.
Usuario Final (Ciclista)	Validación de la ergonomía y visibilidad del producto.
Patrocinador (Sponsor)	Aprobación de presupuesto y visión comercial.
5. Riesgos Iniciales

Es vital identificar qué podría salir mal para planear respuestas oportunas:

    Interferencia Inalámbrica: Riesgo de pérdida de conexión entre el control y las luces.

        Mitigación: Implementar protocolos con salto de frecuencia o Bluetooth Low Energy (BLE).

    Gestión Térmica: La matriz LED puede generar calor excesivo en espacios reducidos.

        Mitigación: Selección de componentes de bajo consumo y diseño de disipación en la carcasa.

    Escasez de Componentes: Retrasos en la cadena de suministro de microcontroladores específicos.

        Mitigación: Seleccionar componentes con stock disponible en múltiples proveedores (ej. ESP32 o STM32).

    Consumo Energético: Que la batería se agote más rápido de lo previsto.

        Mitigación: Implementar modos de "Deep Sleep" en el firmware cuando el sistema no detecte movimiento.

6. Cronograma de Hitos (Milestones)

    M1: Definición de requerimientos y selección de componentes.

    M2: Prototipo en Breadboard (Prueba de concepto).

    M3: Diseño y fabricación de la primera versión de la PCB.

    M4: Pruebas de integración (Hardware + Firmware + Carcasa).

    M5: Cierre del proyecto y lecciones aprendidas.