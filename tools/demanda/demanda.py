#!/usr/bin/env python3
"""
tools/demanda/demanda.py — CARRIL EVOLUTIVO

Separa la DEMANDA de un programa (que operaciones pide a la libreria, de que
ancho, cuantas veces) del COSTO de cada operacion en cada perfil
(docs/history/es/PERFILES.md), y predice los ciclos con otro perfil:

    ciclos(programa, perfil) = B(programa) + sum  llamadas(op, ancho) * ref(op, ancho, perfil)

  ref     el costo de referencia de la operacion: una llamada en una dimension
          recien creada, a coma 0 (tools/demanda/costos.cpp)
  B       todo lo demas: las llamadas que no son aritmetica (copias,
          desplazamientos, conversiones) y, en las que si, la diferencia con la
          referencia por la ubicacion de los operandos y la coma. No depende
          del perfil: es lo que se verifica

La aritmetica que cambia entre perfiles son las cinco de ARIT. Cada llamada de la
capa C++ a la libreria se cuenta con los ganchos de tools/demanda/ganchos.c
(-finstrument-functions) y su forma con tools/demanda/patch.py.

  demanda.py predice --saltos 13 --desde prefijos -- bench/pi_gl.cpp 40
        mide la demanda con 'desde', predice los tres perfiles y los mide
  demanda.py verifica      la tabla de EXP-DEMANDA-Y-COSTO.md: sale con 1 si algo no da exacto
"""
import argparse, collections, os, re, subprocess, sys, tempfile, hashlib, threading

AQUI = os.path.dirname(os.path.abspath(__file__))
RAIZ = os.path.normpath(os.path.join(AQUI, '..', '..'))
sys.path.insert(0, AQUI)
from nombres import tabla                                     # noqa: E402

PERFILES = ('2004', 'prefijos', 'prefijos+csa')
ARIT = ('MAP_S_suma_n', 'MAP_S_resta_n', 'MAP_S_multiplicacion_n', 'MAP_S_division_n', 'MAP_S_raiz_cuadrada_n')
OBJ = os.path.join(tempfile.gettempdir(), 'map-demanda')
FLAGS = ('-O2 -finstrument-functions '
         '-finstrument-functions-exclude-file-list=spampa,bench/,repro/,fastsim,ganchos,tools/')


_lock = threading.Lock()          # cifras.py corre grupos en paralelo: un build a la vez por binario
_hechos = {}

def construye(fuente, perfil, saltos):
    with _lock:
        k = (fuente, perfil, saltos)
        if k not in _hechos: _hechos[k] = _construye(fuente, perfil, saltos)
        return _hechos[k]

def _construye(fuente, perfil, saltos):
    os.makedirs(OBJ, exist_ok=True)
    clave = hashlib.sha1(('%s|%s|%s' % (fuente, perfil, saltos)).encode()).hexdigest()[:10]
    salida = os.path.join(OBJ, '%s_%s' % (os.path.splitext(os.path.basename(fuente))[0], clave))
    env = dict(os.environ, NSALTOS=str(saltos), OPT=FLAGS,
               PATCH_MAS=os.path.join(AQUI, 'patch.sh'), EXTRA_C_MAS='tools/demanda/ganchos.c')
    for v in ('PERFIL', 'L1', 'PATCH', 'EXTRA_C'): env.pop(v, None)
    if perfil != '2004': env.update(L1='1', PERFIL=perfil)
    r = subprocess.run(['bash', os.path.join(RAIZ, 'tools/fastsim/build.sh'), os.path.join(RAIZ, fuente), salida],
                       cwd=RAIZ, env=env, capture_output=True, text=True)
    if r.returncode or not os.path.exists(salida):
        sys.exit('no compila %s (%s):\n%s' % (fuente, perfil, (r.stdout + r.stderr)[-1500:]))
    return salida


def llamadas(binario, args):
    """[(funcion, forma, ciclos, veces)] del tramo que mide el programa, y su clock_1"""
    tmp = tempfile.mktemp()
    r = subprocess.run([binario] + [str(a) for a in args], env=dict(os.environ, DEMANDA_OUT=os.devnull),
                       capture_output=True, text=True)
    m = re.search(r'\[ventana (\d+) (\d+)\]', r.stderr)
    env = dict(os.environ, DEMANDA_OUT=tmp)
    if m: env['DEMANDA_VENTANA'] = '%s %s' % m.groups()
    subprocess.run([binario] + [str(a) for a in args], env=env, capture_output=True, text=True)
    nombre = tabla(binario)
    filas = []
    for l in open(tmp):
        f, c, n, *forma = l.split()
        forma = ' '.join(forma)
        filas.append((forma.split()[0] if forma else nombre(int(f)), forma, int(c), int(n)))
    os.unlink(tmp)
    total = int(m.group(2)) - int(m.group(1)) if m else sum(c * n for _, _, c, n in filas)
    return filas, total, r.stdout


def clave(forma):
    """(funcion, ancho, corta) de una llamada aritmetica; la division corta lleva su coma
    ('corta14:448'): su costo depende de cuantos bits del cociente calcula"""
    p = forma.split()
    corta = next((x for x in p if x.startswith('corta')), '')
    ancho, coma = next(map(int, x.split('.')) for x in p[1:] if re.match(r'\d+\.\d+$', x))
    return (p[0], ancho, '%s:%d' % (corta, coma) if corta else '')


_ref = {}
def referencias(perfil, saltos, anchos, cortas):
    """{(funcion, ancho, corta): ciclos} de costos.cpp"""
    k = (perfil, saltos, tuple(sorted(anchos)), tuple(sorted(cortas)))
    with _lock:
        if k in _ref: return _ref[k]
    if k not in _ref:
        b = construye('tools/demanda/costos.cpp', perfil, saltos)
        args = sorted(anchos) + (['corta'] + sorted(c[5:] for c in cortas) if cortas else [])
        filas, _, _ = llamadas(b, args)
        ref = {}
        for f, forma, c, n in filas:
            if f not in ARIT: continue
            q = clave(forma)
            if q in ref and ref[q] != c: sys.exit('referencia ambigua %s: %d y %d' % (q, ref[q], c))
            ref[q] = c
        _ref[k] = ref
    return _ref[k]


def demanda(filas):
    """llamadas aritmeticas por (funcion, ancho, corta), y el resto"""
    d = collections.Counter()
    for f, forma, c, n in filas:
        if f in ARIT: d[clave(forma)] += n
    return d


def modelo(filas, total, perfil, saltos):
    d = demanda(filas)
    ref = referencias(perfil, saltos, {k[1] for k in d}, {k[2] for k in d if k[2]})
    B = total - sum(n * ref[k] for k, n in d.items())
    return d, B


def predice(d, B, perfil, saltos):
    ref = referencias(perfil, saltos, {k[1] for k in d}, {k[2] for k in d if k[2]})
    return B + sum(n * ref[k] for k, n in d.items())


def corrida(fuente, args, perfil, saltos):
    filas, total, salida = llamadas(construye(fuente, perfil, saltos), args)
    return filas, total, salida


def caso(fuente, args, saltos, desde, perfiles=PERFILES, verboso=True):
    filas, total, _ = corrida(fuente, args, desde, saltos)
    d, B = modelo(filas, total, desde, saltos)
    res = []
    for p in perfiles:
        filas_p, medido, _ = corrida(fuente, args, p, saltos)
        pred = predice(d, B, p, saltos)
        igual = demanda(filas_p) == d
        res.append((p, pred, medido, igual))
    if verboso:
        print('%s %s, %d saltos, demanda medida con %s:' % (fuente, ' '.join(map(str, args)), saltos, desde))
        for k, n in sorted(d.items()):
            print('   %6d x %s %d%s' % (n, k[0].replace('MAP_S_', '').replace('_n', ''), k[1], ' ' + k[2] if k[2] else ''))
        print('   B = %d' % B)
        for p, pred, med, igual in res:
            print('   %-13s predicho %11d  medido %11d  %s%s' % (p, pred, med, 'exacto' if pred == med else 'DIFIERE %+d' % (med - pred),
                                                           '' if igual else '  (demanda distinta)'))
    return d, B, res


# los programas de los documentos: (fuente, argumentos, saltos, perfiles)
CASOS = [
    ('bench/pi_gl.cpp', (10,), 13, PERFILES), ('bench/pi_gl.cpp', (20,), 13, PERFILES),
    ('bench/pi_gl.cpp', (40,), 13, PERFILES), ('bench/pi_gl.cpp', (40,), 10, PERFILES),
    ('bench/pi_gl.cpp', (80,), 13, PERFILES), ('bench/pi_gl.cpp', (160,), 13, PERFILES),
    ('bench/pi_otros.cpp', ('borwein', 20), 13, PERFILES), ('bench/pi_otros.cpp', ('borwein', 40), 13, PERFILES),
    ('bench/pi_otros.cpp', ('borwein', 40), 10, PERFILES), ('bench/pi_otros.cpp', ('borwein', 160), 13, PERFILES),
    ('bench/pi_otros.cpp', ('chudnovsky', 20, 3), 13, PERFILES), ('bench/pi_otros.cpp', ('chudnovsky', 40), 13, PERFILES),
    ('bench/pi_otros.cpp', ('chudnovsky', 40, 6), 13, PERFILES), ('bench/pi_otros.cpp', ('chudnovsky', 40), 10, PERFILES),
    ('bench/pi_otros.cpp', ('chudnovsky', 160), 13, PERFILES),
    ('bench/pi_otros.cpp', ('chudnovsky', 20, 3, 'corta'), 13, PERFILES[1:]),
    ('bench/pi_otros.cpp', ('chudnovsky', 40, 6, 'corta'), 13, PERFILES[1:]),
    ('bench/pi_otros.cpp', ('chudnovsky', 160, 0, 'corta'), 13, PERFILES[1:]),
]


def verifica(desde):
    malos = 0
    print('| programa | saltos | B | ' + ' | '.join('%s (predicho = medido)' % p for p in PERFILES) + ' |')
    print('|---|---:|---:|' + '---:|' * len(PERFILES))
    for fuente, args, saltos, perfiles in CASOS:
        d, B, res = caso(fuente, args, saltos, desde if desde in perfiles else perfiles[0], perfiles, verboso=False)
        celdas = {p: ('{:,}'.format(med).replace(',', '.') if pred == med and igual else
                      '**%d ≠ %d**' % (pred, med)) for p, pred, med, igual in res}
        malos += sum(not (pred == med and igual) for _, pred, med, igual in res)
        print('| %s %s | %d | %s | %s |' % (os.path.basename(fuente).replace('.cpp', ''), ' '.join(map(str, args)), saltos,
                                           '{:,}'.format(B).replace(',', '.'),
                                           ' | '.join(celdas.get(p, '—') for p in PERFILES)), flush=True)
    print('\n%d predicciones que no dan exacto' % malos)
    return 1 if malos else 0


def tablas():
    """la demanda de cada programa (medida con 2004 o, con division corta, con prefijos) y las referencias"""
    usadas = collections.defaultdict(set)
    print('| programa | saltos | ' + ' | '.join(o.replace('MAP_S_', '').replace('_n', '') for o in ARIT) + ' | B |')
    print('|---|---:|' + '---:|' * (len(ARIT) + 1))
    for fuente, args, saltos, perfiles in CASOS:
        filas, total, _ = corrida(fuente, args, perfiles[0], saltos)
        d, B = modelo(filas, total, perfiles[0], saltos)
        for k in d: usadas[saltos].add(k)
        cel = []
        for o in ARIT:
            por = collections.Counter()
            for k, n in d.items():
                if k[0] == o: por['%d%s' % (k[1], ' corta' if k[2] else '')] += n
            cel.append(', '.join('%d × %s' % (n, w) for w, n in sorted(por.items())) or '—')
        print('| %s %s | %d | %s | %s |' % (os.path.basename(fuente).replace('.cpp', ''), ' '.join(map(str, args)), saltos,
                                           ' | '.join(cel), '{:,}'.format(B).replace(',', '.')), flush=True)
    print()
    for saltos, claves in sorted(usadas.items()):
        print('referencias, %d saltos' % saltos)
        print('| operacion | ancho | ' + ' | '.join(PERFILES) + ' |')
        print('|---|---:|' + '---:|' * len(PERFILES))
        refs = {}
        for p in PERFILES:
            try: refs[p] = referencias(p, saltos, {k[1] for k in claves}, {k[2] for k in claves if k[2]})
            except SystemExit: refs[p] = {}
        for k in sorted(claves):
            print('| %s%s | %d | %s |' % (k[0].replace('MAP_S_', '').replace('_n', ''), ' ' + k[2] if k[2] else '', k[1],
                                          ' | '.join('{:,}'.format(refs[p][k]).replace(',', '.') if k in refs[p] else '—'
                                                     for p in PERFILES)))
        print()


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='orden', required=True)
    p = sub.add_parser('predice'); p.add_argument('--saltos', type=int, default=13)
    p.add_argument('--desde', default='prefijos', choices=PERFILES); p.add_argument('programa'); p.add_argument('args', nargs='*')
    v = sub.add_parser('verifica'); v.add_argument('--desde', default='2004', choices=PERFILES)
    sub.add_parser('tablas')
    a = ap.parse_args()
    if a.orden == 'tablas':
        tablas(); return 0
    if a.orden == 'predice':
        caso(a.programa, a.args, a.saltos, a.desde)
        return 0
    return verifica(a.desde)


if __name__ == '__main__':
    sys.exit(main())
