#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/anomaly1024/run_sweep.sh — experimento de control de la anomalia 1024
#
# Trunca la escalera de saltos en cascada y mide la suma a cada ancho, para
# cada escalera. El quiebre de la ley Theta(log^2 n) tiene que aparecer
# exactamente en bits = 2 * salto_maximo, en la escalera que uno elija.
#
#   ./tools/anomaly1024/run_sweep.sh  [ > docs/history/anomalia-1024-datos.csv ]
#
# Salida: CSV en stdout (saltos,salto_max,bits_por_celda,bits,ciclos), avance
# por stderr. Una corrida completa tarda del orden de una hora: los anchos
# grandes con escalera corta cuestan miles de ciclos simulados por celda.
# Para una pasada rapida: ANCHOS="8 16 32 64 128 256 512 1024" ./run_sweep.sh
# ---------------------------------------------------------------------------
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT

ANCHOS="${ANCHOS:-8 16 32 64 128 256 512 1024 2048}"
ANCHOS_REAL="${ANCHOS_REAL:-8 16 32 64 128 256 512 1024 2048 4096 8192 16384}"

echo "saltos,salto_max,bits_por_celda,bits,ciclos"

# --- 1. escaleras truncadas, 8 bits por celda: el experimento de control ---
for n in 4 5 6 7 8 9 10; do
  echo "== escalera de $n niveles, salto maximo $((1<<(n-1))) ==" >&2
  NSALTOS=$n bash "$HERE/build_conf.sh" "$HERE/sweep_suma.cpp" "$TMP/s$n" >/dev/null 2>&1
  anchos="$ANCHOS"; [ "$n" = 10 ] && anchos="$ANCHOS_REAL"
  # shellcheck disable=SC2086
  "$TMP/s$n" $anchos | awk -v n="$n" -v jm="$((1<<(n-1)))" \
    '{ if($4!="ok") print "RESULTADO MAL a "$1" bits" > "/dev/stderr";
       printf "%d,%d,8,%d,%d\n", n, jm, $1, $3 }'
done

# --- 2. control de unidad: mismo experimento con 16 bits por celda ---------
# Si el techo estuviera en CELDAS, duplicar los bits por celda correria el
# quiebre a la mitad del ancho. Prediccion: la serie sale identica.
echo "== control 16 bits por celda, escalera real ==" >&2
NBITS=16 NSALTOS=10 bash "$HERE/build_conf.sh" "$HERE/sweep_suma.cpp" "$TMP/s16b" >/dev/null 2>&1
# shellcheck disable=SC2086
"$TMP/s16b" $ANCHOS_REAL | awk '{ printf "10,512,16,%d,%d\n", $1, $3 }'
