#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# MAP / PFSV — build a program against the 2004-2008 library with modern gcc.
#
#   ./repro/build.sh <program.cpp> [output-name]
#
# The archive is NEVER modified. Sources are staged into a temporary copy,
# patched there, compiled, and the copy is discarded.
# `git diff archive/` must always come back empty.
#
# This script belongs to the REPRODUCTION track. It is frozen on publication:
# it changes only to repair a portability break, never to add features.
#
# Prerequisites: gcc/g++, iconv, perl.
# ---------------------------------------------------------------------------
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"   # repo root
MAPSRC="$ROOT/archive/MAP"
PROG="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"
OUT="${2:-$(basename "${1%.*}")}"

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
sed 's/__CMAP__/__CMAP_PD2__/g' map/conf/cmap.h > map/conf/cmap_pd2.h
CONF="map/conf/cmap_pd2.h"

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
int _F_MAP (MAP*m,int a,int b,int c,int d,int e,int f){return f_MAP(m,a,b,c,d,e,f);}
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
EOF

CF="-w -fcommon -I. -include $CONF"
gcc $CF -c unity.c                            -o unity.o
g++ $CF -include prefix.h -c map/spampa/spampa.cpp  -o spampa.o
g++ $CF -include prefix.h -c map/spampa/spampap.cpp -o spampap.o
g++ $CF -include prefix.h -c "$PROG"                -o prog.o
g++ prog.o spampa.o spampap.o unity.o -o "$ROOT/$OUT"

echo "built: $ROOT/$OUT"
