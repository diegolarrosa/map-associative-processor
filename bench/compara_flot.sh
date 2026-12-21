#!/usr/bin/env bash
# ---------------------------------------------------------------------------
# bench/compara_flot.sh — CARRIL EVOLUTIVO
#
# Como bench/compara_ks.sh, para punto flotante (bench/flotante_ks.cpp).
# Sale con 1 si algun resultado difiere entre 2004 y src/l1/, o si el error
# relativo contra el anfitrion pasa de 2^-(mantisa-4) (o de 1e-15 desde mantisa
# 64: el anfitrion calcula en double). En suma y resta el error se mide contra
# el mayor operando.
#
# El exponente tiene que alcanzar para el valor mas el ancho de la mantisa: con
# mantisa 128 y exponente 8, 0,1 * 1 da 1,2e76 en la libreria de 2004, sin
# aviso. Por eso el exponente por omision es 16.
#
#   bash bench/compara_flot.sh OP [CASOS] [EXPONENTE] [MANTISAS...]   OP = suma | resta | mult | div
# ---------------------------------------------------------------------------
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
OP="${1:?suma | resta | mult | div}"; shift
CASOS="${1:-20}"; shift || true
EXP="${1:-16}"; shift || true
MANT="${*:-32 64 128}"
T="$(mktemp -d)"; trap 'rm -rf "$T"' EXIT
export NSALTOS="${NSALTOS:-13}"
bash "$ROOT/tools/anomaly1024/build_conf.sh" "$ROOT/bench/flotante_ks.cpp" "$T/v2004" >/dev/null 2>&1
bash "$ROOT/src/l1/build.sh" "$ROOT/bench/flotante_ks.cpp" "$T/vks" >/dev/null 2>&1
"$T/v2004" "$OP" "$CASOS" "$EXP" $MANT > "$T/a.txt"
"$T/vks"   "$OP" "$CASOS" "$EXP" $MANT > "$T/b.txt"
python3 - "$T/a.txt" "$T/b.txt" <<'PY'
import sys, collections
A=[l.split() for l in open(sys.argv[1])]; B=[l.split() for l in open(sys.argv[2])]
assert len(A)==len(B) and A
op=A[0][0]
f={'suma':lambda a,b:a+b,'resta':lambda a,b:a-b,'mult':lambda a,b:a*b,'div':lambda a,b:a/b}[op]
mal=distinto=0; cic=collections.defaultdict(set); err=collections.defaultdict(float)
for x,y in zip(A,B):
    _,m,_,a,b,r1,c1=x; r2,c2=y[5],y[6]
    if r1!=r2: distinto+=1
    exacto=f(float(a),float(b))
    # suma y resta: relativo al mayor operando (la cancelacion amplifica el redondeo de las entradas)
    ref=max(abs(float(a)),abs(float(b)),abs(exacto)) if op in ('suma','resta') else abs(exacto)
    e=abs(float(r2)-exacto)/ref if ref else abs(float(r2))
    err[int(m)]=max(err[int(m)],e)
    if e>max(2.0**-(int(m)-4),1e-15): mal+=1
    cic[int(m)].add((int(c1),int(c2)))
print("%s\n%8s %8s %8s %8s %10s" % (op,"mantisa","2004","KS","2004/KS","error rel"))
for m in sorted(cic):
    c=cic[m]
    if len(c)!=1: print(m,"ciclos que dependen del dato:",sorted(c)); mal+=1; continue
    c1,c2=c.pop(); print("%8d %8d %8d %7.2fx %10.1e" % (m,c1,c2,c1/c2,err[m]))
print(f"{len(A)} operaciones: resultados distintos entre 2004 y KS = {distinto}; fuera de tolerancia = {mal}")
sys.exit(1 if (mal or distinto) else 0)
PY
