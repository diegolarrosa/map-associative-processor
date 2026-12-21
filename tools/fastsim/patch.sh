#!/usr/bin/env bash
# tools/fastsim/patch.sh — corre sobre la COPIA temporal de las fuentes
# (build_conf.sh, variable PATCH). Renombra las seis funciones que tocan las
# celdas; tools/fastsim/fastsim.c las redefine. Con FASTSIM_L1=1 aplica ademas
# el desvio de src/l1/ (la aritmetica de prefijos y la division corta).
set -euo pipefail
python3 - <<'PY'
import sys
def renombra(path, pares):
    s=open(path,encoding='utf-8',errors='surrogateescape').read()
    for viejo,nuevo in pares:
        if s.count(viejo)!=1: sys.exit(f'fastsim/patch: en {path} se esperaba 1 de {viejo!r}, hay {s.count(viejo)}')
        s=s.replace(viejo,nuevo)
    open(path,'w',encoding='utf-8',errors='surrogateescape').write(s)
renombra('map/map2_def.c',[
    ('CELDA lee_MAP(int dir)','CELDA lee_MAP_original(int dir)'),
    ('int escribe_MAP(int dir, CELDA d)','int escribe_MAP_original(int dir, CELDA d)'),
    ('struct SALIDA_ASOCIATIVA MAP_salida(MAP *map, BYTE codigo_de_operacion,','struct SALIDA_ASOCIATIVA MAP_salida_original(MAP *map, BYTE codigo_de_operacion,'),
    ('int f_MAP(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,','int f_MAP_original(MAP *map, BYTE codigo_de_operacion, int codigo_de_salto,'),
])
renombra('map/ap/maputil.c',[
    ('BYTE lee_registro_MAP( int dir)','BYTE lee_registro_MAP_original( int dir)'),
    ('int escribe_registro_MAP( int dir, BYTE q)','int escribe_registro_MAP_original( int dir, BYTE q)'),
])
PY
if [ "${FASTSIM_L1:-0}" = 1 ]; then bash "$(dirname "${BASH_SOURCE[0]}")/../../src/l1/patch.sh"; fi
if [ -n "${PATCH_MAS:-}" ]; then bash "$PATCH_MAS"; fi       # p. ej. tools/demanda/patch.sh
