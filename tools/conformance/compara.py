#!/usr/bin/env python3
"""tools/conformance/compara.py — CARRIL EVOLUTIVO

La conformidad del simulador rapido (tools/fastsim/) contra el de 2004:
compara, byte por byte, la salida cruda de cada corrida de
tools/reproduce/cifras.py con los dos simuladores.

  python3 tools/reproduce/cifras.py                      # simulador de 2004 -> .reproduce/salidas/
  python3 tools/reproduce/cifras.py --simulador rapido   # tools/fastsim/    -> .reproduce/rapido/salidas/
  python3 tools/conformance/compara.py

Cada salida incluye stdout (resultados, digitos, clock_1 y clock_2 donde el
programa los imprime), stderr y el codigo de salida. Sale con 1 si alguna
difiere o falta de un lado.
"""
import os, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
A = os.path.join(ROOT, '.reproduce', 'salidas')
B = os.path.join(ROOT, '.reproduce', 'rapido', 'salidas')

def main():
    if not os.path.isdir(A) or not os.path.isdir(B):
        sys.exit('faltan salidas: correr cifras.py con los dos simuladores (ver la cabecera)')
    a, b = set(os.listdir(A)), set(os.listdir(B))
    comunes = sorted(a & b)
    distintas = [n for n in comunes if open(os.path.join(A, n), 'rb').read() != open(os.path.join(B, n), 'rb').read()]
    bytes_ = sum(os.path.getsize(os.path.join(A, n)) for n in comunes)
    print('%d corridas comparadas (%d bytes de salida): %d distintas' % (len(comunes), bytes_, len(distintas)))
    for n in distintas[:20]: print('  distinta: ' + n)
    solo_a, solo_b = sorted(a - b), sorted(b - a)
    if solo_a: print('%d solo con el simulador de 2004 (p. ej. %s)' % (len(solo_a), solo_a[0]))
    if solo_b: print('%d solo con el rapido (p. ej. %s)' % (len(solo_b), solo_b[0]))
    return 1 if distintas or solo_a or solo_b else 0

if __name__ == '__main__':
    sys.exit(main())
