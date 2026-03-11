# BOM (Bill of Materials) — Proyecto SafeCycle
## Sistema de Iluminación Inteligente para Bicicletas

> **Revisión:** 1.1
> **Fecha:** 24 de Febrero, 2026
> **Unidades:** Para 1 prototipo funcional

---

## 1. Módulo de Control Principal

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 1 | Microcontrolador (MCU) | ESP32-WROOM-32E (Wi-Fi + BLE integrado, Deep Sleep < 10µA) | 1 | Espressif ESP32-WROOM-32E | $3.50 |
| 2 | Placa de desarrollo (prototipado) | ESP32 DevKit V1 (para desarrollo de firmware en paralelo a PCB) | 1 | ESP32-DevKitC-32E | $8.00 |
| 3 | Regulador de voltaje | LDO 3.3V, 500mA (alimentación del MCU desde batería LiPo) | 1 | AMS1117-3.3 o ME6211 | $0.30 |
| 4 | Cristal oscilador | 40 MHz (si se usa módulo sin cristal integrado) | 1 | HC-49S 40MHz | $0.15 |
| 5 | Capacitores de desacoplo | 100nF cerámicos MLCC (0805) | 6 | Genérico C0805 | $0.10 |
| 6 | Capacitores bulk | 10µF electrolíticos / cerámicos (filtro de alimentación) | 4 | Genérico 10µF 16V | $0.20 |

---

## 2. Matriz LED (Unidad Trasera) — MAX7219 8x8

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 7 | Módulo Matriz 8x8 MAX7219 | Módulo LED 8x8 con driver MAX7219 integrado, comunicación SPI, cascadeable | 1 | Módulo MAX7219 Dot Matrix (rojo) | $2.50 |
| 8 | Capacitor de desacoplo MAX7219 | 100nF cerámico MLCC (bypass VCC del IC) | 1 | Genérico C0805 100nF | $0.02 |
| 9 | Capacitor electrolítico MAX7219 | 10µF 16V (filtro de alimentación del módulo) | 1 | Genérico 10µF 16V | $0.05 |
| 10 | Resistencia ISET | Resistencia para configurar corriente de segmentos (RSET pin 18) | 1 | 10kΩ 0805 (ajustar según brillo deseado) | $0.02 |

> **Nota sobre MAX7219:**
> - Comunicación **SPI** (3 pines: DIN, CS, CLK) — simplifica el cableado vs WS2812B.
> - Voltaje de operación: **5V** (alimentar directamente desde batería LiPo vía boost converter o desde VBUS USB).
> - Los módulos comerciales ya incluyen el IC MAX7219, la matriz 8x8, resistencia RSET y capacitores. Los ítems 8-10 son para diseño en PCB custom.
> - Es **cascadeable**: se pueden conectar múltiples módulos en serie para ampliar la matriz (ej. 2 módulos = 8x16).
> - Color único (generalmente **rojo**), no es RGB. Ideal para señalización vial de alta visibilidad.

---

## 3. Comunicación Inalámbrica (BLE — integrado en ESP32)

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 11 | Antena PCB/cerámica | Antena 2.4GHz para BLE (si se diseña PCB custom) | 1 | Rainsun AN2051 o pista PCB | $0.50 |
| 12 | Conector U.FL | Conector coaxial (alternativa a antena PCB) | 1 | Hirose U.FL-R-SMT | $0.30 |

> **Nota:** El ESP32-WROOM-32E incluye antena PCB integrada. Los ítems 11-12 son opcionales si se usa el módulo completo.

---

## 4. Alimentación y Gestión de Energía

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 13 | Batería LiPo | 3.7V 2000mAh (autonomía ≥ 10 horas) | 1 | Celda 103450 LiPo | $5.00 |
| 14 | Módulo cargador | TP4056 con protección DW01A + MOSFET (carga USB-C) | 1 | TP4056 Type-C module | $0.80 |
| 15 | Conector USB-C | Puerto de carga (hembra, SMD) | 1 | USB-C 16pin SMD | $0.40 |
| 16 | Interruptor ON/OFF | Interruptor deslizante SPDT (corte de alimentación) | 1 | SS12D00 o similar | $0.15 |
| 17 | Diodo de protección | Diodo Schottky (protección contra inversión de polaridad) | 1 | SS14 (1N5819) | $0.10 |
| 18 | MOSFET de potencia | Canal N, control de carga de LEDs (si se requiere corte) | 1 | AO3400 (N-Ch SOT-23) | $0.20 |
| 19 | Indicador de carga | LED rojo + LED verde (estado de carga) | 2 | LED 0805 Rojo/Verde | $0.10 |
| 20 | Resistencias indicadores | 1kΩ ¼W para LEDs indicadores | 2 | Genérico 1kΩ 0805 | $0.02 |

---

## 5. Sensores

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 21 | Acelerómetro | ADXL345 o MPU6050 (detección de frenado y movimiento) | 1 | ADXL345 breakout / MPU6050 | $1.50 |
| 22 | Resistencias pull-up I2C | 4.7kΩ (SDA y SCL) | 2 | Genérico 4.7kΩ 0805 | $0.02 |

---

## 6. Control Remoto (Unidad de Manubrio)

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 23 | MCU control remoto | ESP32-C3 Mini (BLE, ultra bajo consumo) | 1 | ESP32-C3-MINI-1 | $2.50 |
| 24 | Pulsadores táctiles | Botones de 12mm con tapa (Izquierda, Derecha, Hazard) | 3 | Omron B3F-4055 o similar | $0.60 |
| 25 | Resistencias pull-up botones | 10kΩ ¼W (pull-up para GPIO) | 3 | Genérico 10kΩ 0805 | $0.03 |
| 26 | Batería control remoto | LiPo 3.7V 500mAh (celda pequeña) | 1 | Celda 602030 LiPo | $2.50 |
| 27 | Módulo cargador remoto | TP4056 mini con USB-C | 1 | TP4056 Type-C mini | $0.80 |
| 28 | LED indicador estado | LED azul SMD (estado de conexión BLE) | 1 | LED 0805 Azul | $0.05 |
| 29 | Regulador 3.3V remoto | LDO para alimentar ESP32-C3 | 1 | ME6211C33 SOT-23-5 | $0.20 |

---

## 7. PCB y Conectores

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 30 | PCB principal | PCB 2 capas, FR4, 1.6mm (fabricación JLCPCB/PCBWay) | 5 | Lote mínimo 5 uds | $5.00 |
| 31 | PCB control remoto | PCB 2 capas, FR4, 1.0mm | 5 | Lote mínimo 5 uds | $5.00 |
| 32 | Conector JST 2pin | Conexión batería (PH 2.0mm) | 2 | JST-PH 2P | $0.30 |
| 33 | Header pines | Pines macho/hembra 2.54mm (programación/debug) | 2 | Header 1x6 2.54mm | $0.20 |
| 34 | Conector de programación | Puerto UART/USB para flash de firmware | 1 | CP2102 USB-UART o CH340G | $1.50 |

---

## 8. Carcasa y Montaje Mecánico

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 35 | Filamento PLA/PETG | Material para impresión 3D de carcasas (prototipos) | 100g | PETG transparente/negro | $2.00 |
| 36 | Junta tórica (O-ring) | Sello IP65 para carcasa principal | 2 | Silicona 50x2mm | $0.50 |
| 37 | Tornillos M2x8 | Fijación de PCB a carcasa | 8 | Acero inoxidable M2x8 | $0.40 |
| 38 | Insertos roscados M2 | Insertos térmicos para impresión 3D | 8 | Latón M2x3.5 | $0.50 |
| 39 | Lente difusor | Acrílico opal/difuso para homogenizar luz LED | 1 | Acrílico opal 3mm cortado | $1.00 |
| 40 | Correa de montaje | Silicona industrial (montaje universal 22-35mm) | 2 | Correa silicona ajustable | $1.50 |
| 41 | Adhesivo sellador | Silicona RTV para sellado adicional IP65 | 1 | Silicona RTV transparente | $2.00 |

---

## 9. Herramientas y Consumibles (No recurrentes)

| # | Componente | Descripción | Cantidad | Referencia Sugerida | Precio Est. (USD) |
|---|-----------|-------------|----------|---------------------|--------------------|
| 42 | Pasta de soldadura | Para ensamble SMD (jeringa) | 1 | Sn63/Pb37 o lead-free | $3.00 |
| 43 | Flux | Flux líquido para retrabajo | 1 | Amtech NC-559 | $2.00 |
| 44 | Cable AWG 26 | Cableado interno y conexiones | 2m | Silicona AWG26 multicolor | $1.00 |
| 45 | Termocontraíble | Aislamiento de conexiones | 1 set | Tubos 2-5mm surtido | $1.00 |

---

## Resumen de Costos

| Categoría | Costo Est. (USD) |
|-----------|-------------------|
| 1. Módulo de Control Principal | $12.25 |
| 2. Matriz LED (MAX7219 8x8) | $2.59 |
| 3. Comunicación Inalámbrica | $0.80 |
| 4. Alimentación y Energía | $9.77 |
| 5. Sensores | $1.52 |
| 6. Control Remoto (Manubrio) | $6.68 |
| 7. PCB y Conectores | $12.00 |
| 8. Carcasa y Montaje | $7.90 |
| 9. Herramientas y Consumibles | $7.00 |
| **TOTAL por prototipo** | **~$60.51 USD** |

---

## Proveedores Recomendados

| Proveedor | Tipo | Región |
|-----------|------|--------|
| LCSC Electronics | Componentes electrónicos | China (envío global) |
| JLCPCB / PCBWay | Fabricación de PCB + PCBA | China |
| DigiKey / Mouser | Componentes (stock garantizado) | USA/Global |
| Amazon / AliExpress | Módulos de desarrollo, baterías | Global |
| MercadoLibre | Componentes locales, filamento 3D | LATAM |

---

> **Notas:**
> - Los precios son estimados y pueden variar según proveedor y volumen.
> - Se recomienda comprar un **20% extra** de componentes SMD pasivos (resistencias, capacitores) por mermas en soldadura.
> - El ESP32-DevKitC es para desarrollo; la PCB final usará el módulo ESP32-WROOM-32E directamente.
> - El módulo MAX7219 opera a **5V**; el ESP32 usa 3.3V. La señal SPI del ESP32 (3.3V) es suficiente para el umbral lógico del MAX7219 (VIH = 3.5V típico), pero si hay problemas, agregar un **level shifter** (ej. 74HCT125).
> - Para ampliar la señalización, se pueden cascadear **2 o más módulos MAX7219** sin cambiar el firmware (misma línea SPI, solo se extiende la cadena de datos).
