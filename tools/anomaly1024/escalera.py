#!/usr/bin/env python3
"""
tools/anomaly1024/escalera.py — el costo de la suma con CUALQUIER escalera de saltos.

    python3 tools/anomaly1024/escalera.py                    verifica contra los dos CSV
    python3 tools/anomaly1024/escalera.py 4096 1 4 16 64 256 una prediccion
    python3 tools/anomaly1024/escalera.py --demanda TRAZA... compara la demanda contada
                                                             (tools/anomaly1024/demanda.cpp)

Forma cerrada (EXP-ANOMALIA-1024.md §7.3), n = 2^L bits, L >= 3, escalera E con el 1:

    ciclos(n, E) = ley(L) + sum_{i=1}^{L-1} m_L(i) * (h_E(2^i) - 1) + 3 * (D_E(n) - 8)

    ley(L)  = 2.5 L^2 + 4.5 L + 53            el costo con la escalera completa
    m_L(i)  recorridos de 2^i celdas que pide la suma:
              m_L(1) = 5L - 8,  m_L(2) = 3L - 9,  m_L(i) = 3(L - i) - 2  (3 <= i <= L-1)
    h_E(d)  saltos de la descomposicion greedy de d en E (mapext.c:36)
    D_E(n)  un desplazamiento de n celdas (mapfap.c, ..._copia_cdym), y la suma pide 3:
              p = la mayor potencia de dos de E con 4 <= p <= n
              D = 4 n/p + 4   si existe p;   D = 2n + 2 si no (bit por bit)

La escalera solo entra por h_E y por p. Todo lo demas es la demanda de la suma, que no
depende de la escalera.
"""
import csv
import math
import os
import sys

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.normpath(os.path.join(AQUI, '..', '..'))


def ley(L):
    return 2.5 * L * L + 4.5 * L + 53


def demanda(L):
    """{distancia: recorridos} que pide c = a + b a 2^L bits (los de mas de 1 celda)."""
    m = {2: 5 * L - 8, 4: 3 * L - 9}
    for i in range(3, L):
        m[2 ** i] = 3 * (L - i) - 2
    return {d: c for d, c in m.items() if c}


def saltos_greedy(d, E):
    """longitud de la descomposicion greedy de d en la escalera E (mapext.c:36)"""
    h = 0
    for e in sorted(E, reverse=True):
        h += d // e
        d %= e
    assert d == 0, 'la escalera tiene que tener el 1'
    return h


def desplazamiento(s, E):
    """instrucciones de MAPLUSE_desplazamiento_a_la_*_copia_cdym de s celdas (mapfap.c)"""
    resto, p, c = s, 1 << (s.bit_length() - 1), 0
    while p > 2:
        if resto >= p and p in E:           # MAP_prueba_desplazamiento_multiple: el salto p existe
            c += 4 * (resto // p) + 4        # ..._mul_copia: 2 partes de 2 + 2*(repeticiones) + 2
            resto &= p - 1
        if resto <= 2:
            break
        p >>= 1
    if resto:
        c += 2 * resto + 2                   # bit por bit
    return c


def ciclos(bits, E):
    L = int(math.log2(bits))
    assert 2 ** L == bits and L >= 3
    E = set(E)
    r = sum(c * (saltos_greedy(d, E) - 1) for d, c in demanda(L).items())
    return ley(L) + r + 3 * (desplazamiento(bits, E) - 8)


def puntos():
    """(escalera, bits, ciclos medidos) de los dos CSV"""
    for f in csv.DictReader(open(os.path.join(RAIZ, 'docs/history/anomalia-1024-datos.csv'))):
        J = int(f['salto_max'])
        yield [2 ** j for j in range(int(math.log2(J)) + 1)], int(f['bits']), int(f['ciclos'])
    for f in csv.DictReader(open(os.path.join(RAIZ, 'docs/history/escaleras-datos.csv'))):
        yield [int(x) for x in f['escalera'].split()], int(f['bits']), int(f['ciclos'])


def verifica():
    total = fallas = 0
    for E, b, c in puntos():
        total += 1
        p = ciclos(b, E)
        if p != c:
            fallas += 1
            print('DESVIO  escalera %s bits %d: medido %d, forma cerrada %g' % (E, b, c, p))
    print('%d puntos medidos, %d desvios de la forma cerrada' % (total, fallas))
    # la escalera completa truncada: se reduce al modelo de §5
    for J in range(3, 10):
        for k in range(0, 6):
            E = [2 ** j for j in range(J + 1)]
            m5 = ley(J) + 5 * J * k + k * k + 2 * k + 16 * (2 ** k - 1)
            if ciclos(2 ** (J + k), E) != m5:
                fallas += 1
                print('DESVIO del modelo de §5: J=%d k=%d' % (J, k))
    return 1 if fallas else 0


def compara_demanda(trazas):
    """trazas de demanda.cpp con la escalera completa: REC y DESP contra demanda(L)"""
    fallas = 0
    for t in trazas:
        rec, desp, bits = {}, [], None
        for l in open(t):
            x = l.split()
            if x[0] == 'BITS':
                bits = int(x[1])
            elif x[0] == 'REC' and int(x[2]) > 1:
                rec[int(x[2])] = rec.get(int(x[2]), 0) + 1
            elif x[0] == 'DESP':
                desp.append((x[1], int(x[2])))
        L = int(math.log2(bits))
        ok = rec == demanda(L) and sorted(desp) == [('d', bits), ('d', bits), ('i', bits)]
        fallas += not ok
        print('%5d bits: %d recorridos de mas de una celda, %d desplazamientos %s'
              % (bits, sum(rec.values()), len(desp), 'ok' if ok else 'DISTINTO'))
    return 1 if fallas else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a:
        sys.exit(verifica())
    if a[0] == '--demanda':
        sys.exit(compara_demanda(a[1:]))
    print('%g' % ciclos(int(a[0]), [int(x) for x in a[1:]]))
