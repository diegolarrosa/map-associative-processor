#!/usr/bin/env python3
"""tools/simetrica/parche.py — CARRIL EVOLUTIVO

Parche para la COPIA de archive/MAP (PATCH de tools/anomaly1024/build_conf.sh): las cascadas SIMETRICAS.
En f_MAP y f2_MAP de 2004 las operaciones en cascada recorren las celdas en orden ascendente, asi que las que
leen de i - s (6, 7) encadenan (leen el q ya actualizado) y las que leen de i + s (2, 3) no. Segun el autor
(1-dic-2026) las cascadas son simetricas: aca las que leen de i + s recorren en orden DESCENDENTE y encadenan
igual. Sin ciclo cerrado: las ultimas no se encadenan con las primeras (como en 2004: fuera del bloque, q = 0).

    PATCH="python3 -I $ROOT/tools/simetrica/parche.py" bash tools/anomaly1024/build_conf.sh prog.cpp salida
"""
import re, sys
p = 'map/map2_def.c'
s = open(p, encoding='utf-8', errors='surrogateescape').read()
lin = s.split('\n'); n = 0
CAB = 'for(i=base+DIR_PATRON;i<map->i_b_s2;i+=incremento_minimo)'
NUEVA = ('for(i=(ac>0?base+DIR_PATRON+((map->i_b_s2-1-(base+DIR_PATRON))/incremento_minimo)*incremento_minimo:base+DIR_PATRON);'
         'ac>0?i>=base+DIR_PATRON:i<map->i_b_s2;i+=(ac>0?-incremento_minimo:incremento_minimo))')
for k, l in enumerate(lin):
    if CAB in l and any('i+ac' in x for x in lin[k + 1:k + 9]):
        lin[k] = l.replace(CAB, NUEVA); n += 1
        for j in range(k + 1, k + 5):
            if 'if(i>=map_g.tam) break;' in lin[j]: lin[j] = lin[j].replace('break;', 'continue;')
lin.append('#define FS_SIMETRICA 1   /* tools/simetrica: el simulador rapido (tools/fastsim/fastsim.c) tambien */')
open(p, 'w', encoding='utf-8', errors='surrogateescape').write('\n'.join(lin))
print('cascadas simetricas: %d recorridos cambiados' % n, file=sys.stderr)
if n != 6: sys.exit('se esperaban 6 (f_MAP y f2_MAP: escritura y busqueda; s2_MAP y MAP_salida)')
