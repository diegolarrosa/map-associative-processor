#!/usr/bin/env python3
"""tools/demanda/patch.py — CARRIL EVOLUTIVO

Sobre la COPIA de las fuentes (PATCH_MAS de tools/fastsim/patch.sh): envuelve
cada funcion MAP_S_*_n de map/ap/mapsfap.c (las puertas de entrada de la
libreria: la capa C++ llama a estas). El envoltorio, si es la llamada de primer
nivel, anota en dem_forma el nombre y la forma de sus operandos: para cada
MAP_S_DATO, tam.coma (punto fijo) o fMANT.EXP (flotante); para cada entero, su
valor (p. ej. los bits de un desplazamiento). Los datos no se anotan.
tools/demanda/ganchos.c reparte clock_1 por esas llamadas.
"""
import re, sys
p = 'map/ap/mapsfap.c'
src = open(p, encoding='utf-8', errors='surrogateescape').read()
defs = list(re.finditer(r'^int (MAP_S_\w+_n)\(([^)]*)\)\s*\n\{', src, re.M))
if len(defs) < 40: sys.exit('demanda/patch: se esperaban las MAP_S_*_n, hay %d' % len(defs))
envs = []
for m in reversed(defs):
    nombre, params = m.group(1), ' '.join(m.group(2).split())
    src = src[:m.start(1)] + nombre + '_0' + src[m.end(1):]
    args, cuerpo = [], ['   if(dem_prof==1){ dem_ini("%s");' % nombre]
    for q in params.split(','):
        q = q.strip()
        mm = re.match(r'(.*?)(\w+)$', q.replace('*', '* '))
        tipo, var = mm.group(1).replace(' ', ''), mm.group(2)
        args.append(var)
        if tipo == 'MAP_S_DATO*': cuerpo.append('dem_dato(%s);' % var)
        elif tipo in ('int', 'unsignedint', 'longint', 'unsigned'): cuerpo.append('dem_int((long)%s);' % var)
        elif tipo == 'MAP_S_ELEMENTO_DE_PROCESAMIENTO*': pass
        else: cuerpo.append('dem_txt("?");')            # datos (long double, ...): no se anotan
    cuerpo.append('}')
    envs.append('int %s(%s)\n{\n%s\n   return %s_0(%s);\n}\n' % (nombre, params, ' '.join(cuerpo), nombre, ', '.join(args)))
src += ('\n/* tools/demanda/patch.py */\nextern int dem_prof; void dem_ini(const char *); void dem_dato(MAP_S_DATO *);\n'
        'void dem_int(long); void dem_txt(const char *);\n') + '\n'.join(envs)
open(p, 'w', encoding='utf-8', errors='surrogateescape').write(src)
print('demanda/patch: %d funciones envueltas' % len(defs), file=sys.stderr)
