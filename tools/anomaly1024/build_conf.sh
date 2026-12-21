#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/anomaly1024/build_conf.sh — CARRIL EVOLUTIVO
#
# Copia de repro/build.sh con UN agregado: permite variar la configuracion de
# hardware (escalera de saltos en cascada, bits por celda) desde el entorno.
# Vive en tools/ y no en repro/ a proposito: repro/build.sh esta CONGELADO y
# solo cambia para reparar portabilidad. Si algun dia entra un parche de
# portabilidad en repro/build.sh, hay que replicarlo aca.
#
#   NSALTOS=6              ./tools/anomaly1024/build_conf.sh prog.cpp /tmp/prog
#   SALTOS="1 4 16 64 256" ./tools/anomaly1024/build_conf.sh prog.cpp /tmp/prog
#   NBITS=16               ./tools/anomaly1024/build_conf.sh prog.cpp /tmp/prog
#
#   NSALTOS  cantidad de niveles de la escalera 1,2,4,... (default 10 = el real)
#   SALTOS   escalera explicita, reemplaza a NSALTOS
#   NBITS    CANTIDAD_DE_BITS_MAP (default 8; con 4 la libreria no suma: EXP-CELDA-DE-4-BITS.md)
#   EXTRA_C  archivos C (rutas absolutas o relativas a la raiz del repo) que
#            se incluyen en la unidad de compilacion despues de la libreria
#   PATCH    script que se ejecuta en el directorio temporal, sobre la COPIA
#            de las fuentes (map/...), antes de compilar. Lo usa src/l1/.
#   OPT      opciones de optimizacion (p. ej. -O2); los ciclos contados no cambian
#   ELIGE_PALABRAS=1  el patron sin normalizar: elige palabras (los programas tienen que liberar esos bits)
#   SIMETRICA=1  cascadas simetricas (tools/simetrica/parche.py), despues de PATCH; vale para fastsim y src/l1
#
# El archivo de salida se escribe en la ruta que se pasa como 2do argumento.
# archive/ NUNCA se modifica: todo se parchea en una copia temporal.
# ---------------------------------------------------------------------------
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"   # repo root
MAPSRC="$ROOT/archive/MAP"
PROG="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
OUT="${2:?need out}"
case "$OUT" in /*) ;; *) OUT="$PWD/$OUT" ;; esac      # el build corre en un directorio temporal

[ -d "$MAPSRC" ] || { echo "not found: $MAPSRC"; exit 1; }

WORK="$(mktemp -d)"; trap 'rm -rf "$WORK"' EXIT
cp -r "$MAPSRC" "$WORK/map"; cd "$WORK"

# --- 1. CP1252 -> UTF-8 ----------------------------------------------------
find map -type f \( -name '*.c' -o -name '*.h' -o -name '*.cpp' \) |
  while read -r f; do
    iconv -f cp1252 -t utf-8//TRANSLIT "$f" -o "$f.u8" 2>/dev/null && mv "$f.u8" "$f"
  done

# --- 2. Windows was case-insensitive; Linux is not ------------------------
ln -sfn Ap map/ap
ln -sfn . MAP

# --- 3. "MAP\x.h" -> "map/x.h" --------------------------------------------
find map -type f \( -name '*.c' -o -name '*.h' -o -name '*.cpp' \) -exec perl -pi -e \
 's{#include\s+"([^"]+)"}{my $p=$1;$p=~s|\\|/|g;$p=~s|^MAP/|map/|;$p=~s|^map/Ap/|map/ap/|;"#include \"$p\""}ge' {} \;

# --- 4. __declspec(dllimport) is Windows-only -----------------------------
printf '#ifndef _DLL_H_\n#define _DLL_H_\n#define DLLIMPORT\n#endif\n' > map/dll.h

# --- 5. `typedef struct X;` is not valid C++ ------------------------------
sed -i 's/^\( *\)typedef struct \(MAP[A-Za-z_0-9]*\);/\1struct \2;/' map/spampa_def.h

# --- 6. spampa.h has no include guard -------------------------------------
grep -q __SPAMPA_H__ map/spampa/spampa.h || {
  { printf '#ifndef __SPAMPA_H__\n#define __SPAMPA_H__\n'
    cat map/spampa/spampa.h
    printf '\n#endif\n'; } > guard.tmp && mv guard.tmp map/spampa/spampa.h; }

# --- 7. map_g is a tentative definition in a header (gcc >= 10 = -fno-common)
sed -i 's/^MAP_GENERAL  map_g;/extern MAP_GENERAL  map_g;/' map/map2_def.h

# --- 8. stray CP1252 bytes inside comments, rejected as identifiers -------
sed -i 's/\xc2\xa2/o/g; s/\xc3\xa0/A/g; s/\xc2\xb5/A/g' map/ncmap.h map/conf/cmap.h || true

# ---------------------------------------------------------------------------
# --- 9. THE HARDWARE CONFIGURATION — this is what makes the machine work ---
#
# map/cmap.h is the "configuración básica por defecto": ONE cascade jump,
# 4 bits per cell. Under it the simulator executes and counts cycles but
# never writes a result — with a single jump the carry cascade cannot
# propagate, so every arithmetic operation silently returns zero.
#
# map/conf/cmap.h is the real one: 8 bits per cell, cascade jumps in powers
# of two. It matches the SIS_MAP_8_POTENCIA_DE_DOS_n family tabulated in
# archive/MAP/pfsv/sis_map2.c, which is what the microcode programs declare:
#
#     {"SIS_MAP_8_POTENCIA_DE_DOS_5", 6, 8, 5, 0, {1,2,4,8,16}}
#      name                           |  |  |     |
#      instruction parameters --------+  |  |     |
#      bits per cell --------------------+  |     |
#      number of cascade jumps -------------+     |
#      the jumps themselves ----------------------+
#
# Both files use the include guard __CMAP__, so whichever is seen first wins
# and the basic one usually wins. We derive a copy with a distinct guard so
# the real configuration always takes effect. Derived at build time rather
# than committed, to keep a single source of truth inside archive/.
# ---------------------------------------------------------------------------
sed -e 's/__CMAP__/__CMAP_PD2__/g' -e "s/^#define  *CANTIDAD_DE_SALTOS_MAP .*/#define CANTIDAD_DE_SALTOS_MAP ${NSALTOS:-10}/" -e "s/^#define  *CANTIDAD_DE_BITS_MAP .*/#define CANTIDAD_DE_BITS_MAP ${NBITS:-8}/" map/conf/cmap.h > map/conf/cmap_pd2.h
grep -n 'CANTIDAD_DE_SALTOS_MAP\|CANTIDAD_DE_BITS_MAP' map/conf/cmap_pd2.h >&2
CONF="map/conf/cmap_pd2.h"
# --- optional: el patron que elige palabras (sin normalizar; como f2_MAP y el hardware, segun el autor) ----
if [ "${ELIGE_PALABRAS:-0}" = 1 ]; then
  sed -i -e 's|^#define NORMALIZA_PATRON_MAP|//#define NORMALIZA_PATRON_MAP|' -e 's|^//#define NO_NORMALIZA_PATRON_MAP|#define NO_NORMALIZA_PATRON_MAP|' map/conf/cmap_pd2.h
  grep -n 'NORMALIZA_PATRON_MAP' map/conf/cmap_pd2.h >&2
fi
# --- optional: override the jump ladder itself (SALTOS="1 4 16 64 256") ----
if [ -n "${SALTOS:-}" ]; then
  n=0
  for v in $SALTOS; do n=$((n+1));
    sed -i "s/^#define  *SALTO${n}_MAP .*/#define SALTO${n}_MAP $v/" map/conf/cmap_pd2.h
  done
  sed -i "s/^#define  *CANTIDAD_DE_SALTOS_MAP .*/#define CANTIDAD_DE_SALTOS_MAP $n/" map/conf/cmap_pd2.h
  grep -n "SALTO[0-9]*_MAP \|CANTIDAD_DE_SALTOS" map/conf/cmap_pd2.h >&2
fi


# --- optional: patch the COPY (src/l1/ uses it to route a call) -----------
if [ -n "${PATCH:-}" ]; then
  case "$PATCH" in /*) ;; *) PATCH="$ROOT/$PATCH" ;; esac
  bash "$PATCH"
fi
# --- optional: cascadas simetricas (tools/simetrica/): 2 y 3 encadenan como 6 y 7, en f_MAP y en fastsim
if [ "${SIMETRICA:-0}" = 1 ]; then python3 -I "$ROOT/tools/simetrica/parche.py"; fi

# --- 10. the library is a unity build ------------------------------------
# map_s.c #includes the other .c files, but not mapsfad.c or laux/f_mvcpp.c,
# both of which the C++ layer needs. Added here.
cat > unity.c <<'EOF'
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* pow2 is called in mapflot.c with no declaration anywhere in the archive,
   so C89 implicitly typed it int — silently wrong on any float path (see docs).
   It is 2^x. */
double pow2(double x){ return pow(2.0, x); }

#include "map/map_s.c"
#include "map/ap/mapsfad.c"
#include "map/laux/f_mvcpp.c"

MAP_GENERAL map_g;      /* single definition */
EXTRA_C_INCLUDES

/* _F_MAP / __F_MAP / _S_MAP are declared in map2.c but defined only in the
   PFSV development programs (Libreria_en_C/Ap/ap_NAME/p_apNN.c), where they are
   the plain call plus debug tracing:
       int _F_MAP(...){ F_MAP(...); cambia_instruccion(...); muestra_valores(); }
   Without tracing they are direct aliases; each is exactly one clock_1
   tick, so cycle counts are unaffected. */
int _F_MAP (MAP*m,int a,int b,int c,int d,int e,int f){return f_MAP(m,a,b,c,d,e,f);}
int __F_MAP(MAP*m,int a,int b,int c,int d,int e,int f){return f_MAP(m,a,b,c,d,e,f);}
struct SALIDA_ASOCIATIVA _S_MAP(MAP*m,int a,int b,int c,int d,int e,int f)
{return s_MAP(m,a,b,c,d,e,f);}
EOF

inc=""
for f in ${EXTRA_C:-}; do
  case "$f" in /*) ;; *) f="$ROOT/$f" ;; esac
  inc="$inc#include \"$f\"\n"
done
perl -pi -e "s|^EXTRA_C_INCLUDES\$|$inc|" unity.c

# --- 11. headers the 2008 sources expected the IDE to supply -------------
cat > prefix.h <<'EOF'
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "map/dll.h"
extern "C" {
#include "map/map_s.h"
#include "map/laux/f_mvcpp.h"
}
#include "map/spampa/spampa.h"
EOF

CF="-w -fcommon -I. -include $CONF ${OPT:-}"   # OPT: optimizacion opcional (los ciclos contados no cambian)
gcc $CF -c unity.c                            -o unity.o
g++ $CF -include prefix.h -c map/spampa/spampa.cpp  -o spampa.o
g++ $CF -include prefix.h -c map/spampa/spampap.cpp -o spampap.o
g++ $CF -include prefix.h -c "$PROG"                -o prog.o
g++ prog.o spampa.o spampap.o unity.o ${EXTRA_LINK:-} -o "$OUT"   # EXTRA_LINK: objetos y bibliotecas extra para enlazar

echo "built: $OUT"
