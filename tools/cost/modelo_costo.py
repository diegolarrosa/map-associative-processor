#!/usr/bin/env python3
"""
tools/cost/modelo_costo.py — las leyes de costo de las cuatro operaciones y su
verificacion contra los datos medidos.

    python3 tools/cost/modelo_costo.py docs/history/costo-aritmetico-datos.csv

Sale con codigo 1 si una ley deja residuo. Las cuatro son EXACTAS; las de mult y
div salen de contar por linea del microcodigo (tools/cost/sitios.py,
docs/history/es/EXP-ESCALADO-ARITMETICO.md 1.3), el 9-nov-2026. Refutar es volver
a correr esto.

    L = log2(bits)      n = bits

  suma   = 2,5·L² + 4,5·L + 53                        identidad, residuo 0
  resta  = 2,5·L² + 8,5·L + 65                        identidad, residuo 0
  mult   = 5/8·n·L² + 17/8·n·L + 163/4·n + 10·L + 69  identidad, residuo 0
  div    = 5·n·L² + 21·n·L + 50·n + 14·L + 133        identidad, residuo 0

Las dos primeras valen con la escalera de saltos alcanzando n celdas; las dos
ultimas, 2n. Con menos alcance hay que sumarles el exceso de
docs/history/es/EXP-ANOMALIA-1024.md.
"""
import csv
import math
import sys

EXACTAS = {
    "suma":  (lambda L, n: 2.5 * L * L + 4.5 * L + 53,  "2,5L² + 4,5L + 53"),
    "resta": (lambda L, n: 2.5 * L * L + 8.5 * L + 65,  "2,5L² + 8,5L + 65"),
    "mult":  (lambda L, n: (5 * n * L * L + 17 * n * L + 326 * n) / 8 + 10 * L + 69,
              "5/8·nL² + 17/8·nL + 163/4·n + 10L + 69"),
    "div":   (lambda L, n: 5 * n * L * L + 21 * n * L + 50 * n + 14 * L + 133,
              "5nL² + 21nL + 50n + 14L + 133"),
}
ASINTOTICAS = {}
# alcance de escalera que cada operacion necesita, en celdas, como multiplo de n
ALCANCE = {"suma": 1, "resta": 1, "mult": 2, "div": 2}


def main(path):
    filas = [(r["operacion"], int(r["salto_max"]), int(r["bits"]), int(r["ciclos"]))
             for r in csv.DictReader(open(path))]
    # solo los puntos con alcance suficiente: los demas pagan el techo
    limpios = [f for f in filas if f[1] >= ALCANCE[f[0]] * f[2]]
    print(f"{len(filas)} puntos medidos, {len(limpios)} con alcance suficiente\n")

    fallas = 0
    for op, (f, txt) in EXACTAS.items():
        pts = [x for x in limpios if x[0] == op]
        err = max(abs(c - f(int(math.log2(b)), b)) for _, _, b, c in pts)
        ok = err < 1e-9
        fallas += 0 if ok else 1
        print(f"  {op:6s} = {txt:38s} residuo max {err:8.2f} en {len(pts)} puntos"
              f"   {'IDENTIDAD' if ok else 'SE ROMPIO'}")

    print()
    for op, (f, txt, tope) in ASINTOTICAS.items():
        pts = [x for x in limpios if x[0] == op]
        rel = max(abs(c - f(int(math.log2(b)), b)) / c for _, _, b, c in pts) * 100
        ok = rel <= tope
        fallas += 0 if ok else 1
        print(f"  {op:6s} ~ {txt:38s} err rel max {rel:5.2f}% (tope {tope}%)"
              f"   {'ok' if ok else 'SE PASO'}")

    # el techo: cuanto paga cada operacion por falta de alcance
    print("\n  exceso por falta de alcance (escalera real, salto max 512):")
    d = {(o, j, b): c for o, j, b, c in filas}
    for op in ("suma", "resta", "mult", "div"):
        for b in sorted({x[2] for x in filas}):
            corto, largo = d.get((op, 512, b)), d.get((op, 4096, b))
            if corto and largo and corto != largo:
                print(f"    {op:6s} {b:5d} bits: {corto} contra {largo}"
                      f"  = +{corto-largo} ciclos ({(corto-largo)/largo*100:.1f} %)")

    return 1 if fallas else 0


if __name__ == "__main__":
    ruta = sys.argv[1] if len(sys.argv) > 1 else "docs/history/costo-aritmetico-datos.csv"
    try:
        sys.exit(main(ruta))
    except BrokenPipeError:
        sys.exit(0)
