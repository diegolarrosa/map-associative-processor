#!/usr/bin/env python3
"""src/l1/patch.py — CARRIL EVOLUTIVO

Corre sobre la COPIA temporal de las fuentes (build_conf.sh, variable PATCH,
a traves de src/l1/patch.sh). Desvia a src/l1/mapk_suma.c llamadas concretas
dentro de funciones concretas, y falla si alguna no aparece exactamente como
se espera: si las fuentes cambiaran, el build se rompe en vez de desviar mal.

  MAP_S_suma_n                suma c2                -> MAPK_suma_c2
  MAP_S_division_n            la division de punto fijo -> MAPK_division_c2: division
                              corta si el programa declara un divisor entero de
                              pocos bits (MAPK_divisor_corto_bits); si no, la de 2004
  MAP_S_suma_o_resta_flotante la suma de mantisas    -> MAPK_suma_c2
                              (las de exponentes son angostas: quedan en 2004)
  MAP_S_resta_n               complemento, copia, suma (rama c2)
                                                     -> MAPK_resta_complemento_c2,
                                                        MAPK_resta_copia, MAPK_resta_c2
  MAPOLUES_multiplicacion_c2  las dos "sumas completas" (m3 + m6 -> m7)
                                                     -> MAPK_suma_cdym
                              y el lazo entero, envuelto en
                              if(!MAPK_mult_csa(...)){ ... }: carry-save
                              (mapk_mult.c), apagado por omision
  MAPOLUES_division_c2        las dos sumas de doble longitud del lazo
                              (m4 + m3 -> m6)        -> MAPK_suma_cdym
  MAPOLUES_raiz_cuadrada      la suma de doble longitud del lazo
                              (m4 + m3 -> m6)        -> MAPK_suma_cdym

La multiplicacion sigue usando la suma de 2004 para las sumas de 4 bits de su
lazo interno: ahi los prefijos no ganan. La comparacion de la raiz
(MAPOLUI_menor_o_igual_cdym) tampoco se toca: ya es logaritmica y una version
por prefijos seria mas lenta (docs/history/es/EXP-ARITMETICA-PREFIJOS.md, 5.2).
"""
import re, sys

PROTOS = """
int MAPK_suma_c2(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *);
int MAPK_resta_c2(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *);
int MAPK_resta_complemento_c2(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,int);
int MAPK_resta_copia(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *);
int MAPK_suma_cdym(MAP *,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int);
int MAPK_mult_csa(MAP *,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int);
int MAPK_division_c2(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,int);
extern MAP_FORMATO_DE_DATO *MAPK_div_x7;
int MAPK_raiz_srt(MAP *,unsigned int,unsigned int,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *,MAP_FORMATO_DE_DATO *);
"""

def cuerpo(src, nombre, prefijo):
    """(inicio, fin) del cuerpo de la funcion `nombre`: hasta la siguiente
    definicion que empiece con `prefijo` en columna 0"""
    m = re.search(r'^int ' + re.escape(nombre) + r'\(', src, re.M)
    if not m: sys.exit(f'patch: no esta {nombre}')
    n = re.compile(r'^int ' + prefijo, re.M).search(src, m.end())
    return m.start(), (n.start() if n else len(src))

def reemplaza(src, funcion, prefijo, viejo, nuevo, veces, solo_la_primera=False):
    i, f = cuerpo(src, funcion, prefijo)
    trozo = src[i:f]
    if trozo.count(viejo) != veces:
        sys.exit(f'patch: en {funcion} se esperaban {veces} de {viejo!r}, hay {trozo.count(viejo)}')
    return src[:i] + trozo.replace(viejo, nuevo, 1 if solo_la_primera else -1) + src[f:]

def archivo(path, cambios):
    src = open(path, encoding='utf-8', errors='surrogateescape').read()
    for c in cambios: src = reemplaza(src, *c)
    # prototipos antes de la primera funcion tocada
    i = min(cuerpo(src, c[0], c[1])[0] for c in cambios)
    src = src[:i] + PROTOS + src[i:]
    open(path, 'w', encoding='utf-8', errors='surrogateescape').write(src)

archivo('map/ap/mapsfap.c', [
    ('MAP_S_division_n', 'MAP_S_',
     'MAPOLUES_division_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5);',
     'MAPK_div_x7=(msfo->p_ui.i_aux_td>=2)?msfo->p_ui.aux_td[1]:NULL;   /* x7 del formato de todas las operaciones (mapk_div_srt.c) */\n'
     '     MAPK_division_c2(map,spc_dato,spc_dir,_a,_b,s,x1,x2,x3,x4,x5,fd_b.coma);', 2, True),   # la de punto fijo; la flotante queda
    ('MAP_S_raiz_cuadrada_n', 'MAP_S_',
     'MAPOLUES_raiz_cuadrada(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7);',
     'if(!MAPK_raiz_srt(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7))   /* SRT, si el perfil la pide (mapk_raiz_srt.c) */\n'
     '     MAPOLUES_raiz_cuadrada(map,spc_dato,spc_dir,_a,s,x1,x2,x3,x4,x5,x6,x7);', 2, True),   # la de punto fijo; la flotante queda
    ('MAP_S_suma_o_resta_flotante', 'MAP_S_',
     'MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,y1,y2,y3,y4,y5);',
     'MAPK_suma_c2(map,spc_dato,spc_dir,y1,y2,y3,y4,y5);', 1),
    ('MAP_S_suma_n', 'MAP_S_',
     'MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);',
     'MAPK_suma_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);', 1),
    ('MAP_S_resta_n', 'MAP_S_',
     'MAPOLUE_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);\n     MAPOL_copia(map,spc_dato,spc_dir,x3,x2);',
     'MAPK_resta_complemento_c2(map,spc_dato,spc_dir,x2,x3,x4,7);\n     MAPK_resta_copia(map,spc_dato,spc_dir,x3,x2);', 1),
    ('MAP_S_resta_n', 'MAP_S_',
     'MAPOLUE_suma_con_dos_auxiliares_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);',
     'MAPK_resta_c2(map,spc_dato,spc_dir,x1,x2,x3,x4,x5);', 1),
])
archivo('map/ap/mapfap.c', [
    ('MAPOLUES_multiplicacion_c2', 'MAP',
     'MAPOLUE_suma_con_dos_auxiliares_cdym(\n            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);',
     'MAPK_suma_cdym(\n            map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);', 1),
    ('MAPOLUES_multiplicacion_c2', 'MAP',
     'MAPOLUE_suma_con_dos_auxiliares_cdym(\n             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);',
     'MAPK_suma_cdym(\n             map,spc_dato,dto7,dir_suma,m3,m6, m7,m8,m9);', 1),
    ('MAPOLUES_multiplicacion_c2', 'MAP',
     '   //expande el primer bit de s\n   dir_suma=dir|dir7;',
     '   if(!MAPK_mult_csa(map,spc_dato,dto1,dto3,dto7,dir,dir|dir7,m3,m4,m6,m7,m8,m9)){\n   //expande el primer bit de s\n   dir_suma=dir|dir7;', 1),
    ('MAPOLUES_multiplicacion_c2', 'MAP',
     '   MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);',
     '   MAPLU_desplazamiento_a_la_derecha_pot2(map,spc_dato,dto_desp,dir,m3,2);\n   }', 1),
    ('MAPOLUES_division_c2', 'MAP',
     'MAPOLUE_suma_con_dos_auxiliares_cdym(\n             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);',
     'MAPK_suma_cdym(\n             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);', 2),
    ('MAPOLUES_raiz_cuadrada', 'MAP',
     'MAPOLUE_suma_con_dos_auxiliares_cdym(\n             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);',
     'MAPK_suma_cdym(\n             map,spc_dato,dto4,dir,m4,m3, m6,m7,m8);', 1),
])
