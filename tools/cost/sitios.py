#!/usr/bin/env python3
"""tools/cost/sitios.py — CARRIL EVOLUTIVO

Reparte las instrucciones de trazas de tools/cost/sitio_ops.cpp por el sitio que
las emite (funcion:linea del microcodigo de archive/MAP), a varios anchos, y
busca para cada sitio una ley exacta en n = bits y L = log2(n): combinaciones
enteras (o de medios) de n*L^2, n*L, n, L^2, L y 1. La suma de las filas es
clock_1 al ciclo: es una particion, no una muestra.

  python3 tools/cost/sitios.py [--por-funcion] BINARIO ANCHO=TRAZA [ANCHO=TRAZA ...]

--por-funcion agrupa los sitios por funcion (sin la linea).

Los recorridos serializados (MAP_recorrido*) se cuentan en quien los pidio,
como en tools/site_trace/clasifica.py.
"""
import collections, os, sys
from fractions import Fraction

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'site_trace'))
from clasifica import resuelve                      # noqa: E402

BASE = [('n·L²', lambda n, L: n * L * L), ('n·L', lambda n, L: n * L), ('n', lambda n, L: n),
        ('L²', lambda n, L: L * L), ('L', lambda n, L: L), ('1', lambda n, L: 1)]


POR_FUNCION = False


def sitios(binario, traza):
    filas = [l.split() for l in open(traza)]
    sitio = resuelve(binario, sorted({a for f in filas for a in f[2:4]}))
    c = collections.Counter()
    for op, salto, r0, r1, dep in filas:
        f0, l0 = sitio[r0]
        if f0.startswith('MAP_recorrido'):
            f0, l0 = sitio[r1]
        c[f0 if POR_FUNCION else '%s:%d' % (f0, l0)] += 1
    return c


def resuelve_lineal(filas):
    """eliminacion gaussiana exacta (Fraction); filas = [[coef..., rhs]]. None si no hay solucion unica."""
    m = [[Fraction(x) for x in f] for f in filas]
    k = len(m[0]) - 1
    piv = []
    r = 0
    for c in range(k):
        p = next((i for i in range(r, len(m)) if m[i][c] != 0), None)
        if p is None:
            continue
        m[r], m[p] = m[p], m[r]
        m[r] = [x / m[r][c] for x in m[r]]
        for i in range(len(m)):
            if i != r and m[i][c] != 0:
                m[i] = [a - m[i][c] * b for a, b in zip(m[i], m[r])]
        piv.append(c)
        r += 1
    for i in range(r, len(m)):
        if m[i][-1] != 0:
            return None                              # inconsistente: la forma no alcanza
    sol = [Fraction(0)] * k
    for i, c in enumerate(piv):
        sol[c] = m[i][-1]
    return sol


def ley(puntos):
    """puntos: {n: cuenta}. Ley exacta mas simple en la base, o None."""
    ns = sorted(puntos)
    import itertools
    for t in range(1, len(BASE) + 1):
        for sub in itertools.combinations(range(len(BASE)), t):
            if len(ns) < t + 1:
                continue
            filas = [[BASE[j][1](n, n.bit_length() - 1) for j in sub] + [puntos[n]] for n in ns]
            sol = resuelve_lineal(filas)
            if sol is not None:
                return [(BASE[j][0], s) for j, s in zip(sub, sol) if s != 0]
    return None


def texto(l):
    if l is None:
        return 'sin ley en la base'
    if not l:
        return '0'
    return ' + '.join(('%s·%s' % (c, nom)) if nom != '1' else str(c) for nom, c in l).replace('+ -', '− ')


def main():
    global POR_FUNCION
    args = [a for a in sys.argv[1:] if a != '--por-funcion']
    POR_FUNCION = len(args) < len(sys.argv) - 1
    binario, pares = args[0], [a.split('=', 1) for a in args[1:]]
    res = {int(ancho): sitios(binario, traza) for ancho, traza in pares}
    anchos = sorted(res)
    claves = sorted({k for c in res.values() for k in c}, key=lambda k: -res[anchos[-1]].get(k, 0))
    print('%-44s' % 'sitio' + ''.join('%9d' % a for a in anchos) + '   ley')
    for k in claves:
        pts = {a: res[a].get(k, 0) for a in anchos}
        print('%-44s' % k[:44] + ''.join('%9d' % pts[a] for a in anchos) + '   ' + texto(ley(pts)))
    tot = {a: sum(res[a].values()) for a in anchos}
    print('%-44s' % 'TOTAL = clock_1' + ''.join('%9d' % tot[a] for a in anchos) + '   ' + texto(ley(tot)))


if __name__ == '__main__':
    main()
