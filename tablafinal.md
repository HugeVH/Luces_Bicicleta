Matriz Integral de Riesgos y Mitigación: Proyecto "SafeCycle"
#	Riesgo Potencial	Probabilidad	Impacto	Estrategia de Mitigación (Plan de Acción)
1	Quiebre de Stock MCU	Alta	Alto	Diseño agnóstico: Mantener dos versiones del esquema de la PCB o comprar el 100% del stock crítico para la primera serie antes de finalizar el diseño.
2	Consumo de Batería	Media	Alto	Firmware Low-Power: Implementar modos de sueño profundo (Deep Sleep). El MCU solo debe "despertar" ante eventos del acelerómetro o comandos.
3	Interferencia de Señal	Alta	Alto	Salto de Frecuencia: Usar protocolos con Frequency Hopping y realizar pruebas de campo en zonas con alta densidad de redes Wi-Fi.
4	Falla de Estanqueidad	Media	Crítico	Sellado Mecánico: Usar juntas tóricas (O-rings) y realizar pruebas de vacío/presión en carcasas antes de la producción masiva.
5	Normativa Vial	Baja	Alto	Parametrización: Configurar color y frecuencia de parpadeo vía firmware para adaptar el mismo hardware a leyes de diferentes países.
6	Retrasos Certificación	Media	Medio	Pre-Certificación: Alquilar laboratorios de EMC por un día para detectar ruidos en la PCB y corregirlos antes del trámite oficial.
7	Aumento en BOM	Alta	Crítico	Optimización de Diseño: Negociar volumen desde el prototipo y sustituir componentes de marca por genéricos de alta calidad en partes no críticas.
8	Fuga de Talento	Media	Alto	Documentación Activa: Uso obligatorio de Git con comentarios detallados y diagramas de flujo de lógica actualizados semanalmente.
9	Defectos Soldadura	Media	Medio	Test Points: Diseñar puntos de prueba en la PCB para usar una "cama de agujas" que verifique la continuidad tras el ensamble.
10	Sobrecalentamiento	Baja	Alto	Control PWM: No alimentar LEDs al 100% de corriente constante; usar modulación por ancho de pulso para reducir la disipación térmica.
11	Robo de Propiedad	Baja	Medio	Read-out Protection: Activar los bits de seguridad en el MCU para evitar la extracción del binario del firmware directamente del chip.
12	Mala Ergonomía	Media	Baja	Prototipado 3D: Crear variantes de carcasas y entregarlas a ciclistas reales para pruebas de "tacto ciego" antes de fabricar moldes.
13	Incompatibilidad	Alta	Medio	Montaje Universal: Diseñar soportes basados en correas de silicona industrial que cubran diámetros desde 22mm hasta 35mm.
14	Agotamiento Capital	Media	Crítico	Hitos de Inversión: Dividir el proyecto en fases (MVP) para liberar fondos por etapas, evitando gastos masivos antes de validar el producto.
15	Bugs en la App	Alta	Baja	Beta Testing: Usar TestFlight o Firebase para lanzar versiones beta a un grupo cerrado y corregir fallos antes del lanzamiento público.