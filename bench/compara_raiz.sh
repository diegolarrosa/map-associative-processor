#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_raiz.sh — CARRIL EVOLUTIVO
#
# bench/raiz_bits.cpp con la raiz de 2004 y con la de src/l1/ en el perfil
# PERFIL (por omision prefijos+csa+srt+raiz: la raiz SRT), operandos de ancho
# completo (a >= 0) y tres posiciones de la coma (0, n/2, n-2). Sale con 1 si
# alguna raiz difiere bit a bit entre las dos, o del anfitrion:
#     floor(sqrt(A 2^coma)) en n bits
# (la raiz de la libreria calcula floor(sqrt(A 2^tam)) y ordena la coma). Con el
# simulador de 2004: raiz_bits escribe las celdas directamente.
#
#   PERFIL=prefijos+csa+srt+raiz bash bench/compara_raiz.sh [CASOS] [ANCHOS...]
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CASOS="${1:-12}"; shift || true
ANCHOS="${*:-64 128 256 512 1024}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/raiz_bits.cpp" "$T/v2004" >/dev/null 2>&1
PERFIL="${PERFIL:-prefijos+csa+srt+raiz}" bash "$ROOT/src/l1/build.sh" "$ROOT/bench/raiz_bits.cpp" "$T/vnueva" >/dev/null 2>&1
"$T/v2004"  "$CASOS" $ANCHOS > "$T/a.txt"
"$T/vnueva" "$CASOS" $ANCHOS > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections, math
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
distinto=mal=0; cic=collections.defaultdict(set)
for x,y in zip(A,B):
    n,coma=int(x[0]),int(x[1]); assert x[:5]==y[:5]
    if x[5]!=y[5]: distinto+=1
    if int(y[5],16)!=(math.isqrt(int(x[3],16)<<coma)&((1<<n)-1)): mal+=1
    cic[(n,coma)].add((int(x[6]),int(y[6])))
print("%6s %5s %9s %9s %8s" % ("bits","coma","2004","nueva","2004/nueva"))
for k in sorted(cic):
    c=cic[k]
    if len(c)!=1: print(k,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%6d %5d %9d %9d %7.2fx" % (k[0],k[1],c1,c2,c1/c2))
print(f"{len(A)} raices: distintas de 2004 = {distinto}; distintas del anfitrion = {mal}")
sys.exit(1 if (mal or distinto) else 0)
PY
