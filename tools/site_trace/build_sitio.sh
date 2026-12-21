#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# tools/site_trace/build_sitio.sh — CARRIL EVOLUTIVO
#
# build_trace.sh MAS dos cosas, para ver de QUE LINEA del microcodigo sale
# cada ciclo y si alguna instruccion encadena la cascada:
#
#   - _F_MAP guarda, por instruccion emitida: codigo de operacion, indice de
#     salto, las dos direcciones de retorno (quien la emite y quien llamo a
#     ese) y la profundidad de cadena. MAPTRACE_dump() lo escribe en el
#     archivo que nombre la variable SITEOUT, una linea por instruccion.
#   - f_MAP, EN LA COPIA, cuenta la profundidad de cadena: cuantas celdas
#     seguidas encadena una instruccion con cascada dentro del mismo ciclo.
#     1 = la celda solo lee a su vecina; >1 = la cascada se propago.
#
# Compila con -g -O0 y marco de pila para que addr2line resuelva las
# direcciones (clasifica.py). Nada de esto toca clock_1: el total de lineas
# del archivo coincide con clock_1 al ciclo.
#
#   NSALTOS=13 ./tools/site_trace/build_sitio.sh prog.cpp /tmp/prog
#   SITEOUT=/tmp/sitios_512.txt /tmp/prog 512
#
# Mismas variables que build_conf.sh (NSALTOS, SALTOS, NBITS, EXTRA_C, PATCH:
# con PATCH=src/l1/patch.sh EXTRA_C=src/l1/mapk_suma.c se traza la aritmetica
# de src/l1/). DEFS: definiciones extra (el perfil prefijos+csa es
# DEFS=-DMAPK_MULT_CSA=1, src/l1/perfil.sh); la optimizacion queda en -O0 para
# addr2line. Si algun dia
# entra un parche de portabilidad en repro/build.sh, hay que replicarlo aca.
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

# --- 1b. profundidad de cadena: instrumenta f_MAP (solo en la copia) -----
perl -0pi -e 's/(map_g\.clock_1\+\+;)/$1 MAPDEP_begin();/g; s/(\n *)(if\(map_g\.p\[i\+ac\]\.q\))/$1MAPDEP_step(i,ac);$1$2/g' map/map2_def.c
{ printf "extern int MAPDEP_cur;\nvoid MAPDEP_begin(void);\nvoid MAPDEP_step(int,int);\n"; cat map/map2_def.c; } > dep.tmp && mv dep.tmp map/map2_def.c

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


# --- optional: patch the COPY (src/l1/ uses it to route calls) -----------
if [ -n "${PATCH:-}" ]; then
  case "$PATCH" in /*) ;; *) PATCH="$ROOT/$PATCH" ;; esac
  bash "$PATCH"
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
EXTRA_C_INCLUDES

/* _F_MAP / __F_MAP / _S_MAP are declared in map2.c but defined only in the
   PFSV development programs (Libreria_en_C/Ap/ap_NAME/p_apNN.c), where they are
   the plain call plus debug tracing:
       int _F_MAP(...){ F_MAP(...); cambia_instruccion(...); muestra_valores(); }
   Without tracing they are direct aliases; each is exactly one clock_1
   tick, so cycle counts are unaffected. */
/* traza por instruccion: ver el encabezado de este script */
#define MAPTR_MAX 2000000
#define MAPDEP_MAX (1<<24)
int MAPTR_op[MAPTR_MAX],MAPTR_s[MAPTR_MAX],MAPTR_dep[MAPTR_MAX],MAPTR_n=0;
void *MAPTR_r0[MAPTR_MAX],*MAPTR_r1[MAPTR_MAX];
/* profundidad de cadena: st = instruccion en que se proceso la celda */
static int *MAPDEP_st=0,*MAPDEP_d=0,MAPDEP_id=0; int MAPDEP_cur=0;
void MAPDEP_begin(void){
  if(!MAPDEP_st){ MAPDEP_st=(int*)calloc(MAPDEP_MAX,sizeof(int)); MAPDEP_d=(int*)calloc(MAPDEP_MAX,sizeof(int)); }
  MAPDEP_id++; MAPDEP_cur=0; }
void MAPDEP_step(int i,int ac){ int dd=1,j=i+ac;
  if(!MAPDEP_st) return;
  if(j>=0 && j<MAPDEP_MAX && MAPDEP_st[j]==MAPDEP_id) dd=MAPDEP_d[j]+1;  /* la fuente ya cambio en esta instruccion */
  if(i<MAPDEP_MAX){ MAPDEP_st[i]=MAPDEP_id; MAPDEP_d[i]=dd; }
  if(dd>MAPDEP_cur) MAPDEP_cur=dd; }
int MAPTRACE_op[8][40]; int MAPTRACE_on=0;
void MAPTRACE_reset(void){ int i,j; for(i=0;i<8;i++) for(j=0;j<40;j++) MAPTRACE_op[i][j]=0; MAPTR_n=0; MAPTRACE_on=1; }
void MAPTRACE_dump(void){ int i,j; MAPTRACE_on=0;
  const char *fn=getenv("SITEOUT");
  if(fn){ FILE *fo=fopen(fn,"w");
    for(i=0;i<MAPTR_n;i++) fprintf(fo,"%d %d %p %p %d\n",MAPTR_op[i],MAPTR_s[i],MAPTR_r0[i],MAPTR_r1[i],MAPTR_dep[i]);
    fclose(fo); }
  for(i=0;i<8;i++){ int t=0; for(j=0;j<40;j++) t+=MAPTRACE_op[i][j];
    if(!t) continue; printf("op%d total=%d :",i,t);
    for(j=0;j<40;j++) if(MAPTRACE_op[i][j]) printf(" s%d=%d",j,MAPTRACE_op[i][j]);
    printf("\n"); } }
int _F_MAP (MAP*m,int a,int b,int c,int d,int e,int f){
  int r=f_MAP(m,a,b,c,d,e,f);
  if(MAPTRACE_on && MAPTR_n<MAPTR_MAX){
    MAPTR_r0[MAPTR_n]=__builtin_return_address(0); MAPTR_r1[MAPTR_n]=__builtin_return_address(1);
    MAPTR_op[MAPTR_n]=a; MAPTR_s[MAPTR_n]=b; MAPTR_dep[MAPTR_n]=MAPDEP_cur; MAPTR_n++; }
  if(MAPTRACE_on && a>=0 && a<8 && b>=0 && b<40) MAPTRACE_op[a][b]++;
  return r;}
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
extern "C" { void MAPTRACE_reset(void); void MAPTRACE_dump(void); }
EOF

CF="-DMAP_TRAZA -g -O0 -fno-omit-frame-pointer -no-pie -fno-pie -w -fcommon -I. -include $CONF ${DEFS:-}"
gcc $CF -c unity.c                            -o unity.o
g++ $CF -include prefix.h -c map/spampa/spampa.cpp  -o spampa.o
g++ $CF -include prefix.h -c map/spampa/spampap.cpp -o spampap.o
g++ $CF -include prefix.h -c "$PROG"                -o prog.o
g++ -no-pie prog.o spampa.o spampap.o unity.o -o "$OUT"

echo "built: $OUT"
