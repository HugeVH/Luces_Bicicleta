📅 Diagrama de Gantt Estructural: Proyecto SafeCycle (45 días)

Para visualizarlo, considera que la Fase 2 (HW) y la Fase 3 (FW) ocurren en paralelo.
Fragmento de código

gantt
    title Cronograma de Implementación - SafeCycle
    dateFormat  YYYY-MM-DD
    section Fase 1: Inicio
    Requerimientos y BOM       :a1, 2026-02-18, 5d
    section Fase 2: Hardware
    Diseño Esquemático y PCB   :a2, after a1, 7d
    Fabricación y Envío PCB    :a3, after a2, 5d
    section Fase 3: Firmware
    Lógica de Control y Luces  :f1, after a1, 10d
    Gestión de Energía         :f2, after f1, 5d
    section Fase 4: Integración
    Ensamble y Pruebas Lab     :i1, after a3, 8d
    section Fase 5: Validación
    Pruebas de Campo y Cierre  :v1, after i1, 5d

🔍 Análisis de la Ruta Crítica

Para este proyecto, la secuencia lógica que determina el éxito es:

    Definición de Requerimientos: Si esto cambia, todo lo demás se mueve.

    Diseño y Fabricación de PCB: No puedes probar el producto final sin la placa física. El tiempo de envío del fabricante es un factor externo inamovible.

    Ensamble e Integración: Es el punto donde el HW y el FW se unen; cualquier error aquí detiene las pruebas de campo.

📊 Desglose de Carga de Trabajo por Perfil
Perfil	Carga Principal	Horas Totales Estimadas
Ing. de Hardware	Diseño de PCB, BOM, Ensamble.	92h
Ing. de Firmware	Lógica de luces, Bluetooth, Power Management.	110h
Diseñador / PM	Carcasa 3D, Gestión, Pruebas de campo.	64h