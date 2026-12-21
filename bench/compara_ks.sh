#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_ks.sh — CARRIL EVOLUTIVO
#
# Compila bench/aritmetica_ks.cpp con la aritmetica de 2004 y con la de
# src/l1/, corre los mismos casos y compara. Sale con 1 si algun resultado
# difiere entre las dos, o difiere de a OP b calculado en el anfitrion, o si
# los ciclos dependen del dato.
#
#   bash bench/compara_ks.sh OP [CASOS] [ANCHOS...]      OP = suma | resta | mult | div | raiz
#   NBITS=16 bash bench/compara_ks.sh mult 30 64 512
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OP="${1:?suma | resta | mult | div | raiz}"; shift
CASOS="${1:-60}"; shift || true
ANCHOS="${*:-8 16 32 64 128 256 512 1024 2048}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/aritmetica_ks.cpp" "$T/v2004" >/dev/null 2>&1
bash "$ROOT/src/l1/build.sh" "$ROOT/bench/aritmetica_ks.cpp" "$T/vks" >/dev/null 2>&1
"$T/v2004" "$OP" "$CASOS" $ANCHOS > "$T/a.txt"
"$T/vks"   "$OP" "$CASOS" $ANCHOS > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
op=A[0][0]
import math
f={'suma':lambda a,b:a+b,'resta':lambda a,b:a-b,'mult':lambda a,b:a*b,'div':lambda a,b:a/b,'raiz':lambda a,b:math.isqrt(int(a))}[op]
mal=distinto=0; cic=collections.defaultdict(set)
for x,y in zip(A,B):
    _,bits,_,a,b,r1,c1=x; r2,c2=y[5],y[6]
    if float(r1)!=float(r2): distinto+=1
    if float(r2)!=f(float(a),float(b)): mal+=1
    cic[int(bits)].add((int(c1),int(c2)))
print("%s\n%6s %8s %8s %8s" % (op,"bits","2004","KS","2004/KS"))
for bits in sorted(cic):
    c=cic[bits]
    if len(c)!=1: print(bits,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%6d %8d %8d %7.2fx" % (bits,c1,c2,c1/c2))
print(f"{len(A)} operaciones: resultados distintos entre 2004 y KS = {distinto}; distintos de a {op} b = {mal}")
sys.exit(1 if (mal or distinto) else 0)
PY
