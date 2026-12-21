#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_division_corta.sh — CARRIL EVOLUTIVO
#
# Compila bench/division_corta.cpp con la libreria de 2004 y con src/l1/ y
# compara: el valor completo de cada cociente tiene que ser identico (y cerca
# de a / b en el anfitrion). Sale con 1 si alguno difiere.
#
#   bash bench/compara_division_corta.sh D COMA_DESDE_ARRIBA [CASOS] [ANCHOS...]
#   bash bench/compara_division_corta.sh 14 64 20 256 512 1024
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
D="${1:?bits del divisor}"; ARRIBA="${2:?bits de parte entera}"; shift 2
CASOS="${1:-20}"; shift || true
ANCHOS="${*:-256 512 1024}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/division_corta.cpp" "$T/v2004" >/dev/null 2>&1
bash "$ROOT/src/l1/build.sh" "$ROOT/bench/division_corta.cpp" "$T/vks" >/dev/null 2>&1
"$T/v2004" "$D" "$ARRIBA" "$CASOS" $ANCHOS > "$T/a.txt"
"$T/vks"   "$D" "$ARRIBA" "$CASOS" $ANCHOS > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
distinto=lejos=0; cic=collections.defaultdict(set)
for x,y in zip(A,B):
    bits,_,a,b,r1,c1,d1=x; r2,c2,d2=y[4],y[5],y[6]
    if d1!=d2: distinto+=1
    if abs(float(r2)-float(a)/float(b))>1e-9*max(1.0,abs(float(a)/float(b))): lejos+=1
    cic[int(bits)].add((int(c1),int(c2)))
print("%6s %8s %8s %8s" % ("bits","2004","corta","2004/corta"))
mal=0
for bits in sorted(cic):
    c=cic[bits]
    if len(c)!=1: print(bits,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%6d %8d %8d %9.2fx" % (bits,c1,c2,c1/c2))
print(f"{len(A)} divisiones: valor completo distinto del de 2004 = {distinto}; lejos de a / b = {lejos}")
sys.exit(1 if (mal or distinto or lejos) else 0)
PY
