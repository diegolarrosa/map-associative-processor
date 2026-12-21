#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_div.sh — CARRIL EVOLUTIVO
#
# bench/div_bits.cpp con la division de 2004 y con la de src/l1/ en el perfil
# PERFIL (por omision prefijos+csa+srt: la division SRT), operandos de ancho
# completo y tres posiciones de la coma (0, n/2, n-2). Sale con 1 si algun
# cociente difiere bit a bit entre las dos, o del anfitrion:
#     floor(trunc(A 2^n / B) / 2^(n - coma)) en n bits, complemento a dos
# (la division de la libreria calcula trunc(A 2^tam / B) en doble longitud y
# saca los bits segun la coma). Con el simulador de 2004: div_bits escribe las
# celdas directamente.
#
#   PERFIL=prefijos+csa+srt bash bench/compara_div.sh [CASOS] [ANCHOS...]
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CASOS="${1:-12}"; shift || true
ANCHOS="${*:-64 128 256 512 1024}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/div_bits.cpp" "$T/v2004" >/dev/null 2>&1
PERFIL="${PERFIL:-prefijos+csa+srt}" bash "$ROOT/src/l1/build.sh" "$ROOT/bench/div_bits.cpp" "$T/vnueva" >/dev/null 2>&1
"$T/v2004"  "$CASOS" $ANCHOS > "$T/a.txt"
"$T/vnueva" "$CASOS" $ANCHOS > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
def s(h,n): v=int(h,16); return v-(1<<n) if v>>(n-1) else v
distinto=mal=0; cic=collections.defaultdict(set)
for x,y in zip(A,B):
    n,coma=int(x[0]),int(x[1]); assert x[:5]==y[:5]
    if x[5]!=y[5]: distinto+=1
    a,b=s(x[3],n),s(x[4],n)
    q=abs(a)*(1<<n)//abs(b); t=-q if (a<0)^(b<0) else q
    if int(y[5],16)!=((t>>(n-coma))&((1<<n)-1)): mal+=1
    cic[(n,coma)].add((int(x[6]),int(y[6])))
print("%6s %5s %9s %9s %8s" % ("bits","coma","2004","nueva","2004/nueva"))
for k in sorted(cic):
    c=cic[k]
    if len(c)!=1: print(k,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%6d %5d %9d %9d %7.2fx" % (k[0],k[1],c1,c2,c1/c2))
print(f"{len(A)} cocientes: distintos de 2004 = {distinto}; distintos del anfitrion = {mal}")
sys.exit(1 if (mal or distinto) else 0)
PY
