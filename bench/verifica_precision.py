#!/usr/bin/env python3
"""bench/verifica_precision.py — CARRIL EVOLUTIVO

Lee la salida de bench/precision.cpp y, para cada operacion, calcula con el
modulo decimal de Python (sin dependencias) el resultado exacto sobre los operandos tal como quedaron guardados (sus bits),
y el error del resultado de la libreria en unidades de su ultimo bit (ulp):

  coma fija:  valor = signo * M * 2^-coma,  ulp = 2^-coma
  flotante:   valor = signo * M * 2^E,      ulp = 2^E

Una operacion bien hecha da |error| < 1 ulp (truncando) o <= 1/2 (redondeando).
"bits perdidos" = log2(|error en ulp|) cuando pasa de 1: cuantos bits del
final del resultado estan mal.

  precision 64 128 256 512 > p.txt
  python3 bench/verifica_precision.py p.txt [--detalle]
"""
import collections, sys
from decimal import Decimal, getcontext


def pot2(e):
    return Decimal(2) ** e                # exacto con la precision de trabajo (ver main)


def valor(tok):
    tipo, sg, x, h = tok.split(',')
    m = Decimal(int(h, 16) * int(sg))
    e = -int(x) if tipo == 'F' else int(x)
    return m * pot2(e), pot2(e), int(h, 16).bit_length()


def log2(x):
    return x.ln() / Decimal(2).ln()


def exacto(op, A, B):
    if op == 'mult':
        return A * B
    if op == 'div':
        return A / B
    if op.startswith('raiz') or op == 'fraiz1+':
        return A.sqrt()
    if op == 'pow':
        return A ** B
    if op == 'log2':
        return log2(A)
    if op in ('ln', 'ln1+'):
        return A.ln()
    raise ValueError(op)


def analiza(lineas):
    """-> (filas, cargas): filas = (op, W, caso, error en ulp, bits correctos, bits perdidos, bits de la
    mantisa, ciclos); cargas = operandos cargados desde un double que no dan el valor pedido"""
    filas, cargas = [], []
    for l in lineas:
        p = l.split()
        if len(p) < 5 or l.startswith('#'):
            continue
        op, W, caso, ciclos = p[0], int(p[1]), int(p[2]), int(p[3])
        vals = dict(t.split('=', 1) for t in p[4:])
        getcontext().prec = 2 * W + 80          # digitos: sobra para valores exactos de 2^-coma y W bits
        A = valor(vals['A'])[0]
        B = valor(vals['B'])[0] if 'B' in vals else None
        R, ulp, mbits = valor(vals['R'])
        malcargado = False
        for o, v in (('A', A), ('B', B)):
            if 'V' + o in vals:
                pedido = Decimal(vals['V' + o])
                if abs(v - pedido) > abs(pedido) * pot2(-40) + pot2(-40):
                    cargas.append((op, W, caso, o, vals['V' + o], '%.12g' % float(v)))
                    malcargado = True
        if malcargado:
            continue                     # la operacion se mide sobre lo que se pidio, no sobre una carga mala
        E = exacto(op, A, B)
        err = (R - E) / ulp
        rel = abs(R - E) / abs(E) if E != 0 else abs(R - E)
        correctos = float(-log2(rel)) if rel > 0 else float('inf')
        perdidos = float(log2(abs(err))) if abs(err) > 1 else 0.0
        filas.append((op, W, caso, float(err), correctos, perdidos, mbits, ciclos))
    return filas, cargas


def peores(filas):
    """(op, W) -> (error en ulp, bits correctos, bits perdidos, caso) del peor caso"""
    peor = collections.OrderedDict()
    for op, W, caso, err, ok, perd, mb, cic in filas:
        k = (op, W)
        if k not in peor or abs(err) > abs(peor[k][0]):
            peor[k] = (err, ok, perd, caso)
    return peor


def main():
    detalle = '--detalle' in sys.argv
    filas, cargas = analiza(open([a for a in sys.argv[1:] if not a.startswith('--')][0]))
    if detalle:
        print('%-8s %5s %4s %14s %10s %9s %12s' % ('op', 'W', 'caso', 'error (ulp)', 'bits ok', 'perdidos', 'ciclos'))
        for op, W, caso, err, ok, perd, mb, cic in filas:
            print('%-8s %5d %4d %14.4g %10.1f %9.1f %12d' % (op, W, caso, err, ok, perd, cic))
        print()
    peor = peores(filas)
    anchos = sorted({W for _, W in peor})
    ops = list(dict.fromkeys(op for op, _ in peor))
    print('peor error por operación, en ulp del resultado (bits perdidos entre paréntesis)')
    print('%-8s' % 'op' + ''.join('%22s' % ('W = %d' % W) for W in anchos))
    for op in ops:
        celdas = []
        for W in anchos:
            if (op, W) in peor:
                err, ok, perd, caso = peor[(op, W)]
                celdas.append('%14.3g (%4.1f)' % (err, perd))
            else:
                celdas.append('')
        print('%-8s' % op + ''.join('%22s' % c for c in celdas))
    malas = [f for f in filas if abs(f[3]) > 1]
    print('\n%d operaciones, %d con error de más de 1 ulp' % (len(filas), len(malas)))
    if cargas:
        print('\ncargas desde un double que no dan el valor pedido (la operación no se mide):')
        for op, W, caso, o, pedido, leido in cargas:
            print('  %s W=%d caso %d, operando %s: pedido %s, guardado %s' % (op, W, caso, o, pedido, leido))
    return 0


if __name__ == '__main__':
    sys.exit(main())
