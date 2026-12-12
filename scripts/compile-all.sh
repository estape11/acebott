#!/usr/bin/env bash
# Compila todos los sketches de firmware/ (lo mismo que corre el CI).
# Uso: scripts/compile-all.sh
# Versiones fijadas: core esp32:esp32@3.3.8, IRremote@4.7.1 (subirlas aquí, en ci.yml y en el README a la vez).
set -euo pipefail

FQBN="esp32:esp32:esp32"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"

arduino-cli core install esp32:esp32@3.3.8
arduino-cli lib install IRremote@4.7.1

fail=0
for sketch in "$ROOT"/firmware/*/; do
  name="$(basename "$sketch")"
  if [ ! -f "$sketch/$name.ino" ]; then
    echo "ERROR: firmware/$name no tiene $name.ino (el .ino debe llamarse igual que la carpeta)" >&2
    fail=1
    continue
  fi
  echo "== $name"
  if ! arduino-cli compile --fqbn "$FQBN" --build-path "$(mktemp -d)" "$sketch"; then
    fail=1
  fi
done
exit $fail
