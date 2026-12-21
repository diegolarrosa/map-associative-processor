#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_mult.sh — CARRIL EVOLUTIVO
#
# bench/mult_bits.cpp con la multiplicacion de 2004 y con la de src/l1/ con
# carry-save (perfil prefijos+csa), operandos de ancho completo y tres posiciones
# de la coma (0, n/2, n-2). Sale con 1 si algun producto difiere bit a bit
# entre las dos, o del anfitrion: floor(a*b / 2^coma) en n bits, complemento a
# dos. Con el simulador de 2004: mult_bits escribe las celdas directamente.
#
#   bash bench/compara_mult.sh [CASOS] [ANCHOS...]
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CASOS="${1:-12}"; shift || true
ANCHOS="${*:-64 128 256 512 1024 2048}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/mult_bits.cpp" "$T/v2004" >/dev/null 2>&1
PERFIL=prefijos+csa bash "$ROOT/src/l1/build.sh" "$ROOT/bench/mult_bits.cpp" "$T/vcsa" >/dev/null 2>&1
"$T/v2004" "$CASOS" $ANCHOS > "$T/a.txt"
"$T/vcsa"  "$CASOS" $ANCHOS > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
def s(h,n): v=int(h,16); return v-(1<<n) if v>>(n-1) else v
distinto=mal=0; cic=collections.defaultdict(set)
for x,y in zip(A,B):
    n,coma=int(x[0]),int(x[1])
    assert x[:5]==y[:5]
    if x[5]!=y[5]: distinto+=1
    esperado=((s(x[3],n)*s(x[4],n))>>coma)&((1<<n)-1)
    if int(y[5],16)!=esperado: mal+=1
    cic[(n,coma)].add((int(x[6]),int(y[6])))
print("%6s %5s %9s %9s %8s" % ("bits","coma","2004","carry-save","2004/cs"))
for k in sorted(cic):
    c=cic[k]
    if len(c)!=1: print(k,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%6d %5d %9d %9d %7.2fx" % (k[0],k[1],c1,c2,c1/c2))
print(f"{len(A)} productos: distintos de 2004 = {distinto}; distintos del anfitrion = {mal}")
sys.exit(1 if (mal or distinto) else 0)
PY
