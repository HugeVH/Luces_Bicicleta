Matriz de Riesgos: Proyecto "SafeCycle"

He clasificado los riesgos utilizando una escala de Bajo, Medio y Alto para Probabilidad e Impacto.
#	Riesgo	Categoría	Probabilidad	Impacto
1	Quiebre de Stock de Microcontroladores: Falta de disponibilidad del MCU seleccionado (ej. ESP32 o STM32).	Suministros	Alta	Alto
2	Consumo Excesivo de Batería: El sistema agota la batería en menos de 2 horas debido a mala optimización del firmware.	Técnico	Media	Alto
3	Interferencia de Señal (RF/BLE): Pérdida de conexión entre el control del manubrio y las luces traseras en zonas urbanas.	Técnico	Alta	Alto
4	Falla de Estanqueidad (IP65): Filtración de agua en la carcasa durante lluvia, causando cortocircuito.	Calidad	Media	Crítico
5	Incumplimiento de Normativa Vial: Que el color o intensidad de los LEDs no sea legal en mercados clave (EE.UU./UE).	Legal	Baja	Alto
6	Retrasos en Certificaciones: Demora en obtener sellos CE/FCC necesarios para la venta legal.	Regulatorio	Media	Medio
7	Aumento en Costo de Materiales (BOM): El costo de fabricación supera el precio de venta proyectado.	Financiero	Alta	Crítico
8	Fuga de Talento Clave: Renuncia del único ingeniero de firmware en medio del desarrollo.	RRHH	Media	Alto
9	Defectos en Soldadura (Reflow): Fallas intermitentes en la PCB debido a una mala manufactura inicial.	Producción	Media	Medio
10	Sobrecalentamiento de la Matriz LED: Los LEDs se degradan o derriten la carcasa tras uso prolongado.	Seguridad	Baja	Alto
11	Robo de Propiedad Intelectual: Copia del diseño por parte de un competidor más grande antes del lanzamiento.	Estratégico	Baja	Medio
12	Mala Ergonomía del Control: El ciclista no puede activar las luces cómodamente sin soltar el manubrio.	Diseño	Media	Baja
13	Incompatibilidad de Montaje: El soporte no se ajusta a diferentes diámetros de tubos de bicicleta.	Diseño	Alta	Medio
14	Agotamiento de Capital (Burn Rate): La startup se queda sin fondos antes de terminar el prototipo funcional.	Financiero	Media	Crítico
15	Bugs en la App de Configuración: Fallos constantes en la interfaz móvil que frustran al usuario.	Software	Alta	Baja
Análisis de los Riesgos Críticos (Top 3)

Como PM, estos son los tres puntos donde debemos poner el 80% de nuestra atención ahora mismo:

    El Costo de Materiales (BOM): En una startup, el margen es vida. Si el hardware sale más caro de lo planeado, el modelo de negocio muere.

        Acción: Validar costos con al menos 3 proveedores chinos y locales desde la fase de diseño.

    Falla de Estanqueidad: Un producto que se quema con la primera lluvia genera devoluciones masivas y destruye la reputación de una marca nueva.

        Acción: Realizar pruebas de inmersión y estrés térmico en los primeros prototipos 3D.

    Disponibilidad de Componentes: El mercado de semiconductores sigue siendo volátil.

        Acción: Comprar el stock crítico (chips, drivers de LED) apenas se valide el diseño esquemático, incluso antes de mandar a fabricar la PCB final.

    Consejo de PM: En una startup, los riesgos de "Impacto Crítico" deben tener un plan de respuesta inmediato (Plan B).