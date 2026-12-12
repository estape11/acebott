# Hardware del ACEBOTT QD001 V2

Qué sabemos de la placa y cómo se verificó. Estado de cada dato: **verificado** (probado en el coche) o
**sin verificar** (viene de un repo de terceros o de una búsqueda).

## Microcontrolador

| Dato | Valor | Estado |
|---|---|---|
| Chip | ESP32-D0WD-V3, rev v3.1, 240 MHz, dual core | verificado (`esptool`) |
| Flash | 4 MB (manufacturer `0x46`, device `0x4016`) | verificado |
| USB-serie | CH340 (`1a86:7523`) | verificado |
| Entrada a modo descarga | automática (RTS/DTR), sin pulsar BOOT | verificado |
| Velocidad serie fiable | 115200 (460800 falla) | verificado |

## Motores — verificado

Las 4 ruedas **no** se manejan por GPIO directos: van a una **placa de motores aparte** por **UART2**.

| Parámetro | Valor |
|---|---|
| UART | `Serial2`, 9600 baudios, 8N1 |
| Pines ESP32 | RX = GPIO 16, TX = GPIO 17 |
| Paquete | 5 bytes: `{motor, dir, velocidad, '\r', '\n'}` |
| `motor` | 1 a 4 |
| `dir` | 1 o 2 (sentido) |
| `velocidad` | `0` (parado) o `40..100` |

- Los **motores 3 y 4 están en espejo**: para ir hacia delante, motores 1 y 2 usan `dir=1` y motores 3 y 4 usan `dir=2`.
- Con velocidad 60–70 cada rueda da más o menos una vuelta en 0.6 s (prueba `hwtest_motores_ir`).

### Combinaciones de movimiento (signo por motor 1..4)

| Movimiento | M1 | M2 | M3 | M4 |
|---|---|---|---|---|
| Adelante | + | + | + | + |
| Atrás | − | − | − | − |
| Lateral izquierda | − | + | + | − |
| Lateral derecha | + | − | − | + |
| Giro antihorario | − | − | + | + |
| Giro horario | + | + | − | − |

Estas son las del firmware `acecar`; el movimiento lateral se confirmó en el coche.

## Receptor IR — verificado

| Dato | Valor |
|---|---|
| Pin | **GPIO 4** |
| Protocolo | NEC (IRremote 4.7.1 lo reporta como `proto=7`), dirección `0x00` |
| Librería | `IRremote@4.7.1` |

Los códigos coinciden con los del mando mini estándar de 21 teclas (NEC, dirección `0x00`). Códigos (`command`):

| Tecla | Código | Estado |
|---|---|---|
| ARRIBA | `0x46` | verificado |
| ABAJO | `0x15` | verificado |
| IZQUIERDA | `0x44` | verificado |
| DERECHA | `0x43` | verificado |
| OK | `0x40` | verificado |
| 1 | `0x0C` | verificado |
| 3 | `0x5E` | verificado |
| `*` / `0` / `#` | `0x16` / `0x19` / `0x0D` | capturados, sin uso |

Para capturar otras teclas: sube `firmware/irdecode` y mira la serie (`scripts/serial-capture.py <puerto> 40 --reset`).

## Servo, ultrasonido, buzzer y seguidor de línea — verificado

Pines tomados de [GregorHorvatH/esp32-car](https://github.com/GregorHorvatH/esp32-car) y
[bobbyvacco/acebott](https://github.com/bobbyvacco/acebott); **probados en esta unidad** con
`firmware/hwtest_perifericos` y `firmware/hwtest_linea`.

| Periférico | Pin(es) | Cómo se verificó |
|---|---|---|
| Servo | GPIO 25 | PWM 50 Hz, 16 bits (`ledcAttach`), pulso 500 us + grados·2000/180: se mueve a 45° / 90° / 135° |
| Ultrasonido (TRIG / ECHO) | GPIO 13 / GPIO 14 | `pulseIn(ECHO, HIGH, 30000)`: al acercar y alejar la mano la distancia baja de ~35 cm a ~3 cm y vuelve |
| Buzzer pasivo | GPIO 33 | `tone()`: se oyen claramente 3 tonos ascendentes (800 / 1200 / 1800 Hz) |
| Seguidor de línea (izq / centro / der), analógico | GPIO 35 / 36 / 39 | `analogRead` 12 bits con `firmware/hwtest_linea`: cada sensor cambia solo al tapar el suyo con el dedo (ver abajo) |

### Seguidor de línea: valores medidos

Tres sensores IR reflectivos bajo el chasis; sus emisores se ven con la cámara del móvil. En reposo, sobre una
superficie clara, las tres lecturas dan **4095** (máximo del ADC). Al tapar un sensor con el dedo baja a
**~1800-2700** y vuelve a 4095 al retirarlo. Hace falta calibrar el umbral con la línea real: solo se probó con un dedo.

| Sensor | Pin | Con el dedo encima |
|---|---|---|
| Izquierdo | GPIO 35 | ~1835 |
| Centro | GPIO 36 | ~2500-2680 |
| Derecho | GPIO 39 | ~2190 |

## Otros periféricos — SIN VERIFICAR

| Periférico | Pin(es) |
|---|---|
| Módulo cámara (UART1, 115200) | TX = GPIO 27, RX = GPIO 26 |

Cada uno se verifica en su propio issue antes de usarse en el firmware.

## LEDs azules — verificado

Dos LEDs azules controlables, probados con `firmware/hwtest_leds`. Izquierda y derecha son como los ve quien
mira el coche; no se anotó desde qué lado.

| LED | Pin | Nota |
|---|---|---|
| Izquierdo | GPIO 2 | `digitalWrite(2, HIGH)` lo enciende |
| Derecho | GPIO 12 | `digitalWrite(12, HIGH)` lo enciende. Es un pin de arranque (MTDI): usarlo solo como salida tras el arranque |

## Alimentación

- El **USB solo alimenta el ESP32**. Los motores y, según la unidad, el receptor IR necesitan las **pilas 18650**
  puestas y el interruptor de la placa de expansión en ON.
- Si "no se mueve": pilas → interruptor → mando (la cámara del móvil ve el LED del mando como un destello morado)
  → recién ahí sospechar del firmware.

## Firmware de fábrica (referencia)

Del volcado de flash original (no versionado, ver [`RESTAURAR-FIRMWARE.md`](RESTAURAR-FIRMWARE.md)):

- Aplicación en `0x10000`, compilada con **Arduino-ESP32 2.0.12** sobre **ESP-IDF v4.4.5**.
- Contiene la cadena `ESP32-CAR`. La red Wi-Fi con ese nombre **no apareció** en dos escaneos, y por serie
  (115200) no imprime nada.
- Tabla de particiones con `nvs` en `0x9000`, `otadata` en `0xe000` y `app0` en `0x10000`.
- En nuestra unidad, con este firmware las ruedas **no** respondían al mando. La causa exacta no se determinó
  (no se pudo obtener el código oficial).
