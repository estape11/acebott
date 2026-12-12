#!/usr/bin/env bash
# Se incluye con `source`: deja en $ESPTOOL la ruta del esptool a usar.
# Orden: variable ESPTOOL > esptool en el PATH > el que trae el core ESP32 de Arduino.
if [ -z "${ESPTOOL:-}" ]; then
  if command -v esptool >/dev/null 2>&1; then
    ESPTOOL="$(command -v esptool)"
  else
    # Glob en lugar de `ls`: si hay varias versiones, queda la ultima en orden alfabetico.
    for candidato in "$HOME"/Library/Arduino15/packages/esp32/tools/esptool_py/*/esptool \
                     "$HOME"/.arduino15/packages/esp32/tools/esptool_py/*/esptool; do
      [ -x "$candidato" ] && ESPTOOL="$candidato"
    done
  fi
fi
[ -x "${ESPTOOL:-}" ] || { echo "ERROR: no encuentro esptool. Instala el core esp32 o define ESPTOOL=/ruta." >&2; exit 1; }
export ESPTOOL
