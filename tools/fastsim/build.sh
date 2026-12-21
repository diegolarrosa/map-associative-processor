#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/fastsim/build.sh — CARRIL EVOLUTIVO
#
# Como tools/anomaly1024/build_conf.sh (mismas variables NSALTOS, SALTOS,
# NBITS), con el simulador rapido de tools/fastsim/fastsim.c en lugar de
# f_MAP. L1=1 agrega la aritmetica de src/l1/ (como src/l1/build.sh).
#
#   NSALTOS=13      bash tools/fastsim/build.sh prog.cpp /tmp/prog     # libreria de 2004
#   NSALTOS=13 L1=1 bash tools/fastsim/build.sh prog.cpp /tmp/prog     # con src/l1/ (PERFIL)
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
if [ "${L1:-0}" = 1 ]; then
  source "$ROOT/src/l1/perfil.sh"               # PERFIL=prefijos | prefijos+csa
  EXTRA="src/l1/mapk_suma.c src/l1/mapk_division.c src/l1/mapk_mult.c src/l1/mapk_div_srt.c src/l1/mapk_raiz_srt.c tools/fastsim/fastsim.c"
else
  EXTRA="tools/fastsim/fastsim.c"
fi
EXTRA="$EXTRA ${EXTRA_C_MAS:-}"                   # EXTRA_C_MAS: archivos que van despues (tools/demanda/)
FASTSIM_L1="${L1:-0}" PATCH=tools/fastsim/patch.sh EXTRA_C="$EXTRA" \
  exec bash "$ROOT/tools/anomaly1024/build_conf.sh" "$@"
