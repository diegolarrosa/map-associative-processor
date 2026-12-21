#!/usr/bin/env python3
"""
tools/anomaly1024/modelo.py — el modelo de costo de la suma, y su verificacion.

    python3 tools/anomaly1024/modelo.py docs/history/anomalia-1024-datos.csv

Comprueba el modelo contra TODOS los puntos medidos e imprime las tablas del
documento docs/history/es/EXP-ANOMALIA-1024.md. Si algun punto se desvia, sale con
codigo 1 y lo lista: refutar el modelo es volver a correr esto.

    ciclos(bits, salto_max) = ley(J) + 5*J*k + k**2 + 2*k + 16*(2**k - 1)

    ley(x) = 2.5*x**2 + 4.5*x + 53
    J      = log2(salto_max configurado)
    k      = max(0, log2(bits) - J)      niveles de escalera que faltan

Con k = 0 se reduce a ley(log2(bits)), que es la ley A4 de 8 a 512 bits.
"""
import csv
import math
import sys


def ley(x):
    return 2.5 * x * x + 4.5 * x + 53


def ciclos(bits, salto_max):
    J = int(math.log2(salto_max))
    L = int(math.log2(bits))
    k = max(0, L - J)
    if k == 0:
        return ley(L)
    return ley(J) + 5 * J * k + k * k + 2 * k + 16 * (2 ** k - 1)


def main(path):
    filas = [
        (int(r["salto_max"]), int(r["bits_por_celda"]), int(r["bits"]), int(r["ciclos"]))
        for r in csv.DictReader(open(path))
    ]
    fallas = [f for f in filas if abs(ciclos(f[2], f[0]) - f[3]) > 1e-9]

    print(f"{len(filas)} puntos medidos, {len(fallas)} desvios del modelo")
    for jm, nb, b, c in fallas:
        print(f"  DESVIO  salto_max={jm} bits/celda={nb} bits={b}: "
              f"medido {c}, modelo {ciclos(b, jm):.0f}")

    # el exceso sobre la ley depende SOLO de k, no de la escalera ni del ancho
    ex = {}
    for jm, nb, b, c in filas:
        k = max(0, int(math.log2(b)) - int(math.log2(jm)))
        ex.setdefault(k, set()).add(c - ley(int(math.log2(b))))
    print("\nexceso sobre la ley, agrupado por k:")
    for k in sorted(ex):
        v = sorted(ex[k])
        marca = "" if len(v) == 1 else "   <-- NO COLAPSA"
        print(f"  k={k}: {v}{marca}")

    # matriz de ciclos: filas ancho, columnas escalera
    d = {(jm, b): c for jm, nb, b, c in filas if nb == 8}
    jms = sorted({k[0] for k in d})
    bits = sorted({k[1] for k in d})
    print("\nmatriz de ciclos (8 bits por celda; negrita = arriba del techo):")
    print("| bits | " + " | ".join(f"salto max {j}" for j in jms) + " | ley |")
    print("|---:|" + "---:|" * (len(jms) + 1))
    for b in bits:
        cel = []
        for j in jms:
            if (j, b) not in d:
                cel.append("—")
            elif b > j:
                cel.append(f"**{d[(j, b)]}**")
            else:
                cel.append(str(d[(j, b)]))
        print(f"| {b} | " + " | ".join(cel) + f" | {ley(int(math.log2(b))):.0f} |")

    return 1 if fallas else 0


if __name__ == "__main__":
    ruta = sys.argv[1] if len(sys.argv) > 1 else "docs/history/anomalia-1024-datos.csv"
    try:
        sys.exit(main(ruta))
    except BrokenPipeError:      # ... | head
        sys.exit(0)
