# Copia y restauración del firmware de fábrica

El código oficial del kit (carpeta "PDF and Code" de Dropbox en la
[página del QD001](https://acebottteam.github.io/acebott-docs-master/kit/Explorer%20Series/QD001.html)) está
eliminado, así que **la única forma de volver al firmware de fábrica es un volcado de la flash** hecho antes de
sobrescribirla.

## Hacer la copia

```bash
scripts/backup-flash.sh /dev/cu.usbserial-1480
```

Guarda `backup/stock-flash-4MB.bin` (4 194 304 bytes, ~5 min a 115200). Comprueba el tamaño al terminar: si el
archivo queda en 0 bytes, la lectura falló (suele ser por usar una velocidad alta con el CH340).

## Restaurarla

```bash
scripts/restore-flash.sh /dev/cu.usbserial-1480
```

Escribe el volcado completo desde `0x0` y lo verifica contra el archivo. Después reinicia la placa.

## Por qué el `.bin` no se sube a git

- Es firmware propietario de ACEBOTT.
- La partición NVS puede traer credenciales Wi-Fi guardadas.
- Un check de CI rechaza cualquier `*.bin` en el repo.

Guárdalo fuera del repo (otro disco, tu nube privada). Si lo compartes, antes borra la NVS del volcado.

## Herramienta

`esptool` viene con el core ESP32 de Arduino:

```
~/Library/Arduino15/packages/esp32/tools/esptool_py/<versión>/esptool
```

Los scripts usan el de tu `PATH` si existe y, si no, el del core. Puedes forzar uno con `ESPTOOL=/ruta/esptool`.

## Contenido del volcado de nuestra unidad

Para saber qué es lo que se está guardando: bootstrap en `0x1000`, tabla de particiones en `0x8000`, aplicación de
fábrica en `0x10000` (~757 KB sin contar relleno `0xFF`). Detalles en [`HARDWARE.md`](HARDWARE.md).
