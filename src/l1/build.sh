#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# src/l1/build.sh — CARRIL EVOLUTIVO
#
# La libreria de 2004 con la suma de punto fijo (complemento a dos) de
# MAP_S_suma_n desviada a src/l1/mapk_suma.c. Usa el build configurable de
# tools/anomaly1024/build_conf.sh (mismas variables NSALTOS, SALTOS, NBITS);
# no hay otra copia de repro/build.sh. archive/ no se toca: el desvio se
# aplica sobre la copia temporal (src/l1/patch_suma.sh).
#
#   NSALTOS=13 bash src/l1/build.sh prog.cpp /tmp/prog
#   PERFIL=prefijos+csa NSALTOS=13 bash src/l1/build.sh prog.cpp /tmp/prog
# Perfiles: src/l1/perfil.sh y docs/history/es/PERFILES.md.
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
source "$ROOT/src/l1/perfil.sh"                 # PERFIL=prefijos | prefijos+csa
PATCH=src/l1/patch.sh EXTRA_C="src/l1/mapk_suma.c src/l1/mapk_division.c src/l1/mapk_mult.c src/l1/mapk_div_srt.c src/l1/mapk_raiz_srt.c" \
  exec bash "$ROOT/tools/anomaly1024/build_conf.sh" "$@"
