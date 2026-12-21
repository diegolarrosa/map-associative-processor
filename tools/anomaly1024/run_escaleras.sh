#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/anomaly1024/run_escaleras.sh — CARRIL EVOLUTIVO
#
# Mide la suma de la libreria con escaleras de saltos arbitrarias (una por
# linea de la entrada) en el simulador rapido, para contrastar la forma cerrada
# de tools/anomaly1024/escalera.py (EXP-ANOMALIA-1024.md §7.3).
#
#   bash tools/anomaly1024/run_escaleras.sh < tools/anomaly1024/escaleras.txt > docs/history/escaleras-datos.csv
#
# Salida: CSV en stdout (escalera,bits,ciclos). Sale con 1 si alguna suma da MAL.
# ---------------------------------------------------------------------------
set -euo pipefail
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/../.." && pwd)"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
ANCHOS="${ANCHOS:-8 16 32 64 128 256 512 1024 2048 4096}"
mal=0
echo "escalera,bits,ciclos"
while read -r E; do
  [ -z "$E" ] && continue
  SALTOS="$E" OPT=-O2 bash "$ROOT/tools/fastsim/build.sh" "$HERE/sweep_suma.cpp" "$TMP/s" >/dev/null 2>&1
  echo "escalera $E" >&2
  "$TMP/s" $ANCHOS | while read -r b tv c r; do
    [ "$r" = ok ] || { echo "MAL: escalera $E bits $b" >&2; exit 1; }
    echo "$E,$b,$c"
  done || mal=1
done
exit $mal
