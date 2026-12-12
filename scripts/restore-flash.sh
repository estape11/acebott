#!/usr/bin/env bash
# Restaura la flash completa desde backup/stock-flash-4MB.bin y la verifica.
# Uso: scripts/restore-flash.sh <puerto> [archivo.bin]
# Sobrescribe TODO el firmware actual de la placa.
set -euo pipefail

PORT="${1:?uso: $0 <puerto> [archivo.bin]}"
IMG="${2:-$(cd "$(dirname "$0")/.." && pwd)/backup/stock-flash-4MB.bin}"

# shellcheck source=scripts/esptool-path.sh
source "$(dirname "$0")/esptool-path.sh"

[ -s "$IMG" ] || { echo "ERROR: no encuentro $IMG" >&2; exit 1; }
bytes=$(wc -c < "$IMG" | tr -d ' ')
[ "$bytes" -eq 4194304 ] || { echo "ERROR: $IMG tiene $bytes bytes, no 4194304." >&2; exit 1; }

"$ESPTOOL" --port "$PORT" --baud 115200 write-flash 0x0 "$IMG"
"$ESPTOOL" --port "$PORT" --baud 115200 verify-flash 0x0 "$IMG"
echo "OK: firmware restaurado y verificado desde $IMG"
