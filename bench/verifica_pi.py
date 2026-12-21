#!/usr/bin/env python3
"""bench/verifica_pi.py — CARRIL EVOLUTIVO

Cuenta cuantos decimales de un archivo coinciden con π, sin dependencias: π se
calcula con la formula de Machin en enteros de Python (exacta, miles de digitos
en un instante). Sirve para la salida de bench/pi_gl.cpp y de repro/bench/pi.cpp
(imprimeDcb: "3,1415..."). repro/verify/verify_pi.py, que usa mpmath, queda como
esta: es parte de la reproduccion congelada.

  python3 bench/verifica_pi.py digitos.txt
"""
import re, sys

def pi_digitos(n):
    """los primeros n decimales de π, como texto"""
    guarda = 10
    escala = 10 ** (n + guarda)
    def arctan_inv(x):                       # arctan(1/x) * escala
        total = termino = escala // x
        x2, k, signo = x * x, 1, -1
        while termino:
            termino //= x2
            total += signo * (termino // (2 * k + 1))
            signo, k = -signo, k + 1
        return total
    pi = 4 * (4 * arctan_inv(5) - arctan_inv(239))
    return str(pi)[1:n + 1]

def main():
    texto = open(sys.argv[1]).read()
    m = re.search(r'3[,.](\d+)', texto.replace('\n', ''))
    if not m:
        sys.exit('no hay "3,..." en ' + sys.argv[1])
    dec = m.group(1)
    ref = pi_digitos(len(dec) + 5)
    bien = 0
    while bien < len(dec) and dec[bien] == ref[bien]:
        bien += 1
    print(f'{bien} decimales correctos de {len(dec)} impresos')

if __name__ == '__main__':
    main()
