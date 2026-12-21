#!/usr/bin/env python3
"""tools/site_trace/clasifica.py — CARRIL EVOLUTIVO

Reparte los ciclos de una traza de build_sitio.sh en las fases de la suma de
2004 (MAPOLUE_suma_con_dos_auxiliares_c2, archive/MAP/Ap/mapfap.c), por la
linea del microcodigo que emite cada instruccion. La suma de las filas es
igual a clock_1: es una particion, no una muestra.

  python3 clasifica.py BINARIO ANCHO=TRAZA [ANCHO=TRAZA ...]

Imprime ademas la profundidad de cadena maxima de cada traza.
Las lineas citadas son las de archive/MAP/Ap/mapfap.c sin modificar.
"""
import collections, os, subprocess, sys

SUMA = 'MAPOLUE_suma_con_dos_auxiliares_c2'

def fase(f0, l0):
    """f0, l0: funcion y linea que emitio la instruccion."""
    if f0 == SUMA:
        if l0 <= 598: return 'A preparacion'
        if l0 <= 614: return 'B nivel 1'
        if l0 <= 654: return 'C nivel 2 (MAPLOT1)'
        if l0 in (669, 672): return 'E traslado del acarreo, mitad baja -> alta'
        if l0 == 675: return 'H actualiza el acarreo'
    if f0 == 'MAPLOT1_incremento_cdym': return 'C nivel 2 (MAPLOT1)'
    if f0 == 'MAPLOUET3_incremento_cdym':
        if l0 <= 6926: return 'D1 incremento: desplazamiento inicial'
        if l0 <= 6940: return 'D2 incremento: prefijo-AND, ida'
        if l0 <= 6945: return 'D3 incremento: borra el primer bit'
        if l0 <= 6959: return 'D4 incremento: prefijo-AND, vuelta'
        return 'G incremento: aplica'
    if f0 == 'MAPUE_expansion_con_escritura': return 'F difusion del acarreo en la mitad alta'
    return None

def resuelve(binario, direcciones):
    # la direccion de retorno apunta a la instruccion siguiente: -1 cae en la llamada
    out = subprocess.run(['addr2line', '-f', '-e', binario] +
                         [hex(int(a, 16) - 1) for a in direcciones],
                         capture_output=True, text=True, check=True).stdout.split('\n')
    r = {}
    for i, a in enumerate(direcciones):
        loc = out[2 * i + 1].split(' ')[0]
        linea = loc.rsplit(':', 1)[-1]
        r[a] = (out[2 * i], int(linea) if linea.isdigit() else 0)
    return r

def clasifica(binario, traza):
    filas = [l.split() for l in open(traza)]
    sitio = resuelve(binario, sorted({a for f in filas for a in f[2:4]}))
    c = collections.Counter()
    prof = 0
    for op, salto, r0, r1, dep in filas:
        f0, l0 = sitio[r0]
        f1, l1 = sitio[r1]
        k = fase(f0, l0)
        if k is None and f0.startswith('MAP_recorrido'):
            k = fase(f1, l1)          # recorrido serializado: se cuenta en quien lo pidio
            if k: k = k + ' (recorrido)'
        c[k or 'W envoltorio C++ de 2008'] += 1
        prof = max(prof, int(dep))
    return c, prof

def main():
    binario, pares = sys.argv[1], [a.split('=', 1) for a in sys.argv[2:]]
    res = {ancho: clasifica(binario, traza) for ancho, traza in pares}
    anchos = [a for a, _ in pares]
    filas = sorted({k for c, _ in res.values() for k in c})
    print('%-46s' % 'fase' + ''.join('%7s' % a for a in anchos))
    for k in filas:
        print('%-46s' % k + ''.join('%7d' % res[a][0][k] for a in anchos))
    print('%-46s' % 'TOTAL = clock_1' + ''.join('%7d' % sum(res[a][0].values()) for a in anchos))
    print('%-46s' % 'profundidad de cadena maxima' + ''.join('%7d' % res[a][1] for a in anchos))

if __name__ == '__main__':
    main()
