#!/usr/bin/env bash
# Vuelca la flash completa (4 MB) del ESP32 a backup/stock-flash-4MB.bin.
# Uso: scripts/backup-flash.sh <puerto>      (ej. /dev/cu.usbserial-1480)
# 115200 baudios a propósito: a 460800 el CH340 corrompe la lectura. Tarda ~5 min.
set -euo pipefail

PORT="${1:?uso: $0 <puerto>}"
OUT="$(cd "$(dirname "$0")/.." && pwd)/backup/stock-flash-4MB.bin"
SIZE=0x400000

# shellcheck source=scripts/esptool-path.sh
source "$(dirname "$0")/esptool-path.sh"

if [ -s "$OUT" ]; then
  echo "ERROR: ya existe $OUT. No lo sobrescribo: muévelo o bórralo a mano." >&2
  exit 1
fi

mkdir -p "$(dirname "$OUT")"
"$ESPTOOL" --port "$PORT" --baud 115200 read-flash 0x0 "$SIZE" "$OUT"

bytes=$(wc -c < "$OUT" | tr -d ' ')
if [ "$bytes" -ne 4194304 ]; then
  echo "ERROR: la copia tiene $bytes bytes (esperaba 4194304). Descártala." >&2
  exit 1
fi
echo "OK: $OUT ($bytes bytes)"
