#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/anomaly1024/build_trace.sh — CARRIL EVOLUTIVO
#
# build_conf.sh MAS un histograma: _F_MAP tabula (codigo de operacion, indice
# de salto) de cada instruccion emitida, y MAPTRACE_dump() lo imprime. Sirve
# para ver DONDE se van los ciclos, no solo cuantos. El total tabulado coincide
# con clock_1 al ciclo, asi que el histograma es una particion completa.
#
# Tabular cuesta un incremento de entero por instruccion y no toca clock_1.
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
#
# El archivo de salida se escribe en la ruta que se pasa como 2do argumento.
# archive/ NUNCA se modifica: todo se parchea en una copia temporal.
# ---------------------------------------------------------------------------
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"   # repo root
MAPSRC="$ROOT/archive/MAP"
PROG="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
OUT="${2:?need out}"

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
# --- optional: override the jump ladder itself (SALTOS="1 4 16 64 256") ----
if [ -n "${SALTOS:-}" ]; then
  n=0
  for v in $SALTOS; do n=$((n+1));
    sed -i "s/^#define  *SALTO${n}_MAP .*/#define SALTO${n}_MAP $v/" map/conf/cmap_pd2.h
  done
  sed -i "s/^#define  *CANTIDAD_DE_SALTOS_MAP .*/#define CANTIDAD_DE_SALTOS_MAP $n/" map/conf/cmap_pd2.h
  grep -n "SALTO[0-9]*_MAP \|CANTIDAD_DE_SALTOS" map/conf/cmap_pd2.h >&2
fi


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

/* _F_MAP / __F_MAP / _S_MAP are declared in map2.c but defined only in the
   PFSV development programs (Libreria_en_C/Ap/ap_NAME/p_apNN.c), where they are
   the plain call plus debug tracing:
       int _F_MAP(...){ F_MAP(...); cambia_instruccion(...); muestra_valores(); }
   Without tracing they are direct aliases; each is exactly one clock_1
   tick, so cycle counts are unaffected. */
int MAPTRACE_op[8][40]; int MAPTRACE_on=0;
void MAPTRACE_reset(void){ int i,j; for(i=0;i<8;i++) for(j=0;j<40;j++) MAPTRACE_op[i][j]=0; MAPTRACE_on=1; }
void MAPTRACE_dump(void){ int i,j; MAPTRACE_on=0;
  for(i=0;i<8;i++){ int t=0; for(j=0;j<40;j++) t+=MAPTRACE_op[i][j];
    if(!t) continue; printf("op%d total=%d :",i,t);
    for(j=0;j<40;j++) if(MAPTRACE_op[i][j]) printf(" s%d=%d",j,MAPTRACE_op[i][j]);
    printf("\n"); } }
int _F_MAP (MAP*m,int a,int b,int c,int d,int e,int f){
  if(MAPTRACE_on && a>=0 && a<8 && b>=0 && b<40) MAPTRACE_op[a][b]++;
  return f_MAP(m,a,b,c,d,e,f);}
int __F_MAP(MAP*m,int a,int b,int c,int d,int e,int f){return f_MAP(m,a,b,c,d,e,f);}
struct SALIDA_ASOCIATIVA _S_MAP(MAP*m,int a,int b,int c,int d,int e,int f)
{return s_MAP(m,a,b,c,d,e,f);}
EOF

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
extern "C" { void MAPTRACE_reset(void); void MAPTRACE_dump(void); }
EOF

CF="-w -fcommon -I. -include $CONF"
gcc $CF -c unity.c                            -o unity.o
g++ $CF -include prefix.h -c map/spampa/spampa.cpp  -o spampa.o
g++ $CF -include prefix.h -c map/spampa/spampap.cpp -o spampap.o
g++ $CF -include prefix.h -c "$PROG"                -o prog.o
g++ prog.o spampa.o spampap.o unity.o -o "$OUT"

echo "built: $OUT"
