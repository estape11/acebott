# ACEBOTT QD001 V2 — firmware propio con control IR

🇪🇸 Español · 🇬🇧 [English](README_en.md)

Firmware abierto para el **ACEBOTT QD001 V2** (coche inteligente ESP32 con ruedas mecanum): lo manejas con el
mando IR que trae el kit, incluido el movimiento lateral. Nació porque el firmware de fábrica de nuestra unidad
no movía las ruedas y el código oficial ya no está disponible (el enlace de Dropbox del kit está eliminado).

> **Estado: v0.1.0.** Verificado en una unidad real: los 4 motores, el receptor IR y el mando. Servo, ultrasonido,
> seguidor de línea, buzzer y control por Wi-Fi **no** están implementados todavía (ver [Roadmap](#roadmap)).

## Control con el mando IR

| Tecla | Movimiento |
|---|---|
| ARRIBA / ABAJO | adelante / atrás |
| IZQUIERDA / DERECHA | lateral (de lado, mecanum) |
| 1 / 3 | giro sobre su eje (antihorario / horario) |
| OK | parar |

El coche **se detiene solo** unos 300 ms después de soltar la tecla (parada por inactividad), así que si el mando
pierde señal no sigue avanzando.

## Hardware verificado

| Parte | Detalle |
|---|---|
| MCU | ESP32-D0WD-V3 (rev v3.1), 4 MB de flash, USB por CH340 |
| Motores | Placa de motores aparte, por **UART2** a 9600 8N1 (RX=GPIO16, TX=GPIO17) |
| Receptor IR | **GPIO 4**, protocolo NEC, dirección `0x00` |

El detalle (protocolo de motores, códigos del mando, pines sin verificar) está en
[`docs/HARDWARE.md`](docs/HARDWARE.md).

## Empezar

Necesitas [`arduino-cli`](https://arduino.github.io/arduino-cli/) y el driver CH340 si tu SO no lo trae.

```bash
arduino-cli core install esp32:esp32@3.3.8
arduino-cli lib install IRremote@4.7.1

# Compilar y subir (el puerto en macOS es /dev/cu.usbserial-XXXX)
arduino-cli compile --fqbn esp32:esp32:esp32 firmware/acecar
arduino-cli upload -p /dev/cu.usbserial-1480 \
  --fqbn esp32:esp32:esp32:UploadSpeed=115200 firmware/acecar
```

- **Usa `UploadSpeed=115200`.** A 460800 el CH340 da *Serial data stream stopped* al leer o escribir la flash.
- La placa entra en modo descarga sola; no hace falta pulsar BOOT.
- El coche necesita **las pilas 18650 puestas y el interruptor en ON**: por USB solo se alimenta el ESP32, no los motores.

## Antes de flashear: guarda el firmware de fábrica

```bash
scripts/backup-flash.sh /dev/cu.usbserial-1480     # guarda backup/stock-flash-4MB.bin
scripts/restore-flash.sh /dev/cu.usbserial-1480    # lo restaura
```

El volcado **no se versiona** (puede contener credenciales Wi-Fi guardadas en NVS y es firmware de ACEBOTT).
Ver [`docs/RESTAURAR-FIRMWARE.md`](docs/RESTAURAR-FIRMWARE.md).

## Estructura

```
firmware/
  acecar/               firmware principal: control IR del coche
  hwtest_motores_ir/    prueba de hardware: gira cada rueda y cuenta flancos IR
  irdecode/             imprime por serie el código de cada tecla del mando
scripts/                backup/restore de flash, captura serie, compilación de todos los sketches
docs/                   hardware, restauración del firmware y diario de hallazgos
changelog.d/            fragmentos de changelog (uno por PR)
.github/                CI, plantillas de PR e issues, CODEOWNERS, dependabot
```

## Desarrollo

Las convenciones de trabajo (PRs, issues, changelog, CI) están en [`AGENTS.md`](AGENTS.md). Resumen:

- Un PR = un issue; el cuerpo lleva `Closes #N` (o `Refs #N` si es parcial).
- `main` solo se toca por PR con CI verde.
- Cada PR que cambia `firmware/` trae un fragmento en `changelog.d/`.
- Todo cambio de firmware se **prueba en el coche** y se anota cómo en el PR.

```bash
scripts/compile-all.sh     # compila todos los sketches, igual que el CI
```

## Roadmap

Seguimiento en los [issues](https://github.com/estape11/acebott/issues). Pendiente, en orden aproximado:

1. Verificar los pines de ultrasonido, servo, buzzer y seguidor de línea en esta unidad.
2. Evitar obstáculos con el ultrasonido.
3. Seguidor de línea.
4. Control por Wi-Fi (punto de acceso + página web).
5. Cámara (el kit incluye módulo ESP32-CAM).

## Créditos y licencias

- Los pines y el protocolo de la placa de motores se tomaron de
  [GregorHorvatH/esp32-car](https://github.com/GregorHorvatH/esp32-car) (**sin licencia** declarada: solo lo usamos
  como referencia de hardware, **no copiamos su código**) y el pin del IR se contrastó con
  [bobbyvacco/acebott](https://github.com/bobbyvacco/acebott). Todo se verificó después en el coche.
- Documentación oficial del kit: [ACEBOTT QD001](https://acebottteam.github.io/acebott-docs-master/kit/Explorer%20Series/QD001.html).
- Este repositorio no es oficial ni está afiliado a ACEBOTT.
