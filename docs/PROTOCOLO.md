# Protocolo serie del ejecutor (versión 1)

Contrato entre la Raspberry Pi (cerebro, repo [`ugv-pi`](https://github.com/estape11/ugv-pi)) y el ESP32 con el
firmware [`firmware/ejecutor`](../firmware/ejecutor/ejecutor.ino). La Pi decide; el ESP32 solo ejecuta. Un cambio
incompatible sube `PROTO_VERSION` en el firmware y la versión de este documento.

## Transporte

- USB serie (CH340), **115200 baudios, 8N1**.
- Líneas de texto ASCII terminadas en `\n` (se tolera `\r\n`). Máximo 63 caracteres por línea; una línea más larga
  se descarta entera y responde `ERR bad_cmd`.
- Los comandos van en mayúsculas, con los argumentos separados por un espacio y enteros decimales.

## Comandos (Pi → ESP32)

Cada comando recibe **una** respuesta. Todos los que no dan error refrescan el watchdog.

| Comando | Argumentos | Respuesta | Efecto |
|---|---|---|---|
| `PING` | — | `PONG` | Comprobar el enlace y refrescar el watchdog |
| `VER` | — | `VER <n>` | Versión del protocolo |
| `DRIVE vx vy w` | tres enteros `-100..100` | `OK` | Mover (ver abajo) |
| `STOP` | — | `OK` | Parar las cuatro ruedas |
| `SERVO g` | `0..180` grados | `OK` | Girar el servo |
| `BUZZ hz ms` | `hz 0..5000` (0 = silencio), `ms 1..5000` | `OK` | Tono durante `ms` (no bloquea) |
| `LED i d` | `0` o `1` cada uno | `OK` | LED izquierdo (GPIO 2) y derecho (GPIO 12) |
| `ARM` | — | `OK` | Quitar la parada de emergencia |

### `DRIVE vx vy w`

| Eje | Positivo |
|---|---|
| `vx` | adelante |
| `vy` | lateral a la derecha |
| `w` | giro horario (visto desde arriba) |

Cada rueda recibe `vx·F + vy·R + w·C` con `F = (+,+,+,+)`, `R = (+,−,−,+)` y `C = (+,+,−,−)` para M1..M4. Si la
suma de una rueda pasa de 100, **todas** se reescalan por igual para no deformar la trayectoria. La placa de motores
solo mueve de 40 a 100, así que cualquier valor distinto de cero se mapea a ese rango (`1 → 40`, `100 → 100`).

`DRIVE` mantiene el movimiento **solo mientras llegue algo**: ver Watchdog.

### Errores

| Respuesta | Causa |
|---|---|
| `ERR bad_cmd` | Comando desconocido o línea demasiado larga |
| `ERR bad_arg` | Faltan argumentos o están fuera de rango |
| `ERR estop` | `DRIVE` mientras la parada de emergencia está activa |

Un comando con error **no** refresca el watchdog.

## Mensajes del ESP32 sin pedirlos

| Mensaje | Significado |
|---|---|
| `READY ejecutor proto=<n>` | Una vez, al arrancar. Las ruedas están paradas y el servo a 90° |
| `S <dist> <izq> <cen> <der>` | Telemetría cada **100 ms**. `dist` en **milímetros** (`-1` si no hay eco); los tres sensores de línea son lecturas ADC de 12 bits (`0..4095`) |
| `EVT wd` | El watchdog paró el coche |
| `EVT estop` | Se pulsó **OK** en el mando IR: parada de emergencia |

## Watchdog y parada de emergencia

- Si el coche se está moviendo y no llega **ningún comando válido durante 300 ms**, el ESP32 para y emite `EVT wd`.
  La Pi debe repetir `DRIVE` al menos cada 100–200 ms mientras quiera movimiento. Esto cubre que la Pi se caiga, se
  reinicie en un update A/B o se suelte el cable.
- La tecla **OK** del mando IR (`0x40`) activa la parada de emergencia: para el coche, emite `EVT estop` y rechaza
  `DRIVE` (`ERR estop`) hasta que la Pi mande `ARM`. Un humano con el mando siempre puede parar el coche.
- Tras un reinicio del ESP32 las ruedas arrancan paradas.

## Ejemplo

```
> VER
< VER 1
> DRIVE 60 0 0
< OK
< S 312 4095 4095 4095
> DRIVE 60 0 0
< OK
  (la Pi deja de enviar)
< EVT wd
```

## Pines

Todos verificados en el coche (ver [`HARDWARE.md`](HARDWARE.md)): motores por UART2 (RX 16, TX 17), IR 4,
ultrasonido TRIG 13 / ECHO 14, servo 25, buzzer 33, LEDs 2 y 12, líneas 35 / 36 / 39.

## Probarlo desde el portátil

```bash
scripts/probar-ejecutor.py <puerto>             # sin mover el coche
scripts/probar-ejecutor.py <puerto> --motores   # mueve el coche unos cm y prueba el watchdog
```
