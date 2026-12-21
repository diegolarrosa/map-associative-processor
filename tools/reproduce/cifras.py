#!/usr/bin/env python3
"""tools/reproduce/cifras.py — CARRIL EVOLUTIVO

Reproduce las cifras que citan los documentos y las compara con el valor
escrito en cada uno. Un solo comando; sale con 1 si alguna cifra difiere.

  python3 tools/reproduce/cifras.py                    # nivel rapido (minutos)
  python3 tools/reproduce/cifras.py --nivel completo   # todo (horas: pi a 320 decimales, escaleras cortas)
  python3 tools/reproduce/cifras.py --solo PI          # solo las cifras cuyo id contiene PI
  python3 tools/reproduce/cifras.py --informe docs/history/CIFRAS.md

Cada cifra dice de que documento sale. Los valores esperados estan aca, al
lado de su referencia, o se leen de los CSV de docs/history/ (ANOM, COSTO,
FASES). Si un documento cambia una cifra, se cambia aca tambien; si el codigo
cambia una cifra, este script lo detecta.

Compila con los mismos scripts que citan los documentos: repro/build.sh (la
reproduccion congelada), tools/anomaly1024/build_conf.sh (escalera y bits por
celda configurables), src/l1/build.sh (la aritmetica de prefijos) y
tools/site_trace/build_sitio.sh (la traza por fase). archive/ no se toca: los
cuatro trabajan sobre una copia temporal. Binarios y salidas van a .reproduce/
(ignorado por git).

Sin dependencias fuera de la biblioteca estandar de Python: los decimales de pi
se cuentan con bench/verifica_pi.py (Machin en enteros).
"""
import argparse, concurrent.futures as cf, csv, hashlib, importlib.util, os, re
import subprocess, sys, threading, time

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
WORK = os.path.join(ROOT, '.reproduce')
BIN = os.path.join(WORK, 'bin')

_spec = importlib.util.spec_from_file_location('verifica_pi', os.path.join(ROOT, 'bench', 'verifica_pi.py'))
_vp = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(_vp)

# ---------------------------------------------------------------------------
# compilar y correr
# ---------------------------------------------------------------------------
# Perfiles (docs/history/es/PERFILES.md): 2004 = repro, conf, sitio, fs; prefijos = l1, fs_l1;
# prefijos+csa = l1csa, fs_l1csa; prefijos+csa+srt = l1srt, fs_l1srt; prefijos+csa+srt+raiz = l1raiz,
# fs_l1raiz. Los programas que no usan la aritmetica de la libreria son
# del perfil 'suelto' con cualquier constructor.
PERFIL = {'l1': 'prefijos', 'fs_l1': 'prefijos', 'l1csa': 'prefijos+csa', 'fs_l1csa': 'prefijos+csa',
          'l1srt': 'prefijos+csa+srt', 'fs_l1srt': 'prefijos+csa+srt',
          'l1raiz': 'prefijos+csa+srt+raiz', 'fs_l1raiz': 'prefijos+csa+srt+raiz'}
CONSTRUCTORES = {
    'repro': 'repro/build.sh',                      # carril congelado: escalera real, 8 bits
    'conf':  'tools/anomaly1024/build_conf.sh',    # libreria de 2004, NSALTOS / NBITS
    'l1':    'src/l1/build.sh',                     # con la aritmetica de prefijos
    'sitio': 'tools/site_trace/build_sitio.sh',    # con la traza por instruccion
    'fs':    'tools/fastsim/build.sh',              # siempre el simulador rapido (libreria de 2004)
    'fs_l1': 'tools/fastsim/build.sh',              # siempre el simulador rapido, con src/l1/
    'l1csa': 'src/l1/build.sh',                     # src/l1/ con la multiplicacion con carry-save
    'fs_l1csa': 'tools/fastsim/build.sh',           # idem, siempre con el simulador rapido
    'l1srt': 'src/l1/build.sh',                     # prefijos+csa y la division SRT
    'fs_l1srt': 'tools/fastsim/build.sh',           # idem, siempre con el simulador rapido
    'l1raiz': 'src/l1/build.sh',                    # prefijos+csa+srt y la raiz SRT
    'fs_l1raiz': 'tools/fastsim/build.sh',          # idem, siempre con el simulador rapido
}
# --simulador rapido: las mismas cifras con tools/fastsim/ en lugar de f_MAP (la
# conformidad: tools/conformance/). Los programas que escriben las celdas
# directamente (map_g.p) no pasan por las funciones de acceso: siguen con f_MAP.
SIMULADOR = 'original'
TOCA_CELDAS = {'tools/kogge_stone/ks_suma.cpp', 'tools/short_division/div_corta.cpp', 'tools/cuatro_bits/suma4.cpp',
               'tools/multiplicacion/csa_mult.cpp', 'bench/mult_bits.cpp', 'tools/division/srt_div.cpp',
               'tools/division/srt_raiz.cpp', 'bench/div_bits.cpp', 'bench/raiz_bits.cpp'}
_builds, _lock = {}, threading.Lock()

# --l1 prefijos+csa (o prefijos+csa+srt): todo lo de src/l1/ con ese perfil (para medir el impacto)
L1_OTRO = {}
L1_OTRO_DE = {'prefijos': {}, 'prefijos+csa': {'l1': 'l1csa', 'fs_l1': 'fs_l1csa'},
              'prefijos+csa+srt': {'l1': 'l1srt', 'fs_l1': 'fs_l1srt'},
              'prefijos+csa+srt+raiz': {'l1': 'l1raiz', 'fs_l1': 'fs_l1raiz'}}

def programa(constructor, fuente, nsaltos=None, nbits=None, saltos=None):
    """saltos: escalera explicita ('1 4 16 64 256'), reemplaza a nsaltos (SALTOS de build_conf.sh)"""
    constructor = L1_OTRO.get(constructor, constructor)
    return (constructor, fuente, nsaltos, nbits, saltos)

def _compila(clave):
    constructor, fuente, nsaltos, nbits, saltos = clave
    nombre = '%s_%s_%s_%s_%s' % (constructor, os.path.splitext(os.path.basename(fuente))[0],
                                 nsaltos or 'x', nbits or 'x',
                                 hashlib.sha1((fuente + '|' + (saltos or '')).encode()).hexdigest()[:6])
    salida = os.path.join(BIN, nombre)
    env = dict(os.environ)
    for v in ('NSALTOS', 'NBITS', 'SALTOS', 'PATCH', 'EXTRA_C', 'PERFIL'): env.pop(v, None)
    if constructor in PERFIL: env['PERFIL'] = PERFIL[constructor]
    if nsaltos: env['NSALTOS'] = str(nsaltos)
    if nbits: env['NBITS'] = str(nbits)
    if saltos: env['SALTOS'] = saltos
    script = CONSTRUCTORES[constructor]
    # repro/build.sh escribe el binario en ROOT/<salida relativa>
    destino = os.path.relpath(salida, ROOT) if constructor == 'repro' else salida
    if constructor.startswith('fs') or (SIMULADOR == 'rapido' and constructor in ('repro', 'conf', 'l1', 'l1csa', 'l1srt', 'l1raiz')
                                          and fuente not in TOCA_CELDAS):
        script, destino = 'tools/fastsim/build.sh', salida
        env['OPT'] = '-O2'
        if constructor in PERFIL: env['L1'] = '1'
    r = subprocess.run(['bash', os.path.join(ROOT, script),
                        os.path.join(ROOT, fuente), destino],
                       cwd=ROOT, env=env, capture_output=True, text=True, errors='replace')
    if r.returncode or not os.path.exists(salida):
        raise RuntimeError('no compila %s:\n%s' % (clave, (r.stdout + r.stderr)[-2000:]))
    return salida

def binario(clave):
    with _lock:
        f = _builds.get(clave)
        if f is None:
            f = _builds[clave] = cf.Future()
            propio = True
        else:
            propio = False
    if propio:
        try: f.set_result(_compila(clave))
        except Exception as e: f.set_exception(e)
    return f.result()

def corre(clave, *args, env=None):
    """(stdout, stderr, codigo) de correr el programa con esos argumentos"""
    e = dict(os.environ); e.update(env or {})
    b = binario(clave)
    r = subprocess.run([b] + [str(a) for a in args], cwd=WORK, env=e,
                       capture_output=True, text=True, errors='replace')
    # la salida cruda, para comparar los dos simuladores byte por byte (tools/conformance/)
    nombre = os.path.basename(b) + '__' + '_'.join(re.sub(r'[^A-Za-z0-9.-]', '-', str(a)) for a in args)
    os.makedirs(os.path.join(WORK, 'salidas'), exist_ok=True)
    with open(os.path.join(WORK, 'salidas', nombre[:200] + '.txt'), 'w') as f:
        f.write(r.stdout + '\n--- stderr ---\n' + r.stderr + '\n--- codigo %d ---\n' % r.returncode)
    return r.stdout, r.stderr, r.returncode

# ---------------------------------------------------------------------------
# lectores de salida
# ---------------------------------------------------------------------------
def lee_suma(out):
    """add_scaling, sweep_suma, ks_suma: '<bits> <x> <ciclos> ok' -> {bits: ciclos}"""
    r, mal = {}, []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 4 and p[-1] in ('ok', 'MAL') and p[0].isdigit():
            r[int(p[0])] = int(p[2])
            if p[-1] != 'ok': mal.append(int(p[0]))
    return r, mal

def lee_ops(out):
    """sweep_ops: '<op> <bits> <ciclos> ok' -> {(op, bits): ciclos}"""
    r, mal = {}, []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 4 and p[1].isdigit():
            r[(p[0], int(p[1]))] = int(p[2])
            if p[3] != 'ok': mal.append((p[0], int(p[1])))
    return r, mal

def decimales(texto):
    m = re.search(r'3[,.](\d+)', texto.replace('\n', ''))
    if not m: return 0, ''
    dec = m.group(1)
    ref = _vp.pi_digitos(len(dec) + 5)
    n = 0
    while n < len(dec) and dec[n] == ref[n]: n += 1
    return n, dec

def lee_clock(err):
    # clock_1 es un int de 32 bits en la libreria de 2004: pasados 2^31 ciclos se imprime negativo (el
    # programa de 2008 a 320 decimales). Se lee modulo 2^32, valido mientras de menos de una vuelta.
    m = re.search(r'clock_1=(-?\d+)', err)
    return int(m.group(1)) % 2**32 if m else None

def lee_pares(out):
    """aritmetica_ks / flotante_ks: 'op ancho caso a b resultado ciclos'"""
    return [l.split() for l in out.splitlines() if len(l.split()) == 7]

# ---------------------------------------------------------------------------
# registro de cifras
# ---------------------------------------------------------------------------
CIFRAS = []

def cifra(ident, doc, nivel='rapido'):
    def reg(f):
        CIFRAS.append((ident, doc, nivel, f)); return f
    return reg

class Hoja:
    """las filas de una cifra: etiqueta, esperado, medido"""
    def __init__(self, ident, doc):
        self.ident, self.doc, self.filas = ident, doc, []
    def fila(self, etiqueta, esperado, medido):
        self.filas.append((etiqueta, esperado, medido, esperado == medido))
    def tabla(self, prefijo, esperado, medido):
        for k in sorted(esperado):
            self.fila('%s %s' % (prefijo, k if not isinstance(k, tuple) else ' '.join(map(str, k))),
                      esperado[k], medido.get(k))
    def sin_mal(self, etiqueta, mal):
        self.fila(etiqueta, 'ninguno', 'ninguno' if not mal else ', '.join(map(str, mal)))

def anchos(lista, completo, tope):
    return [b for b in lista if completo or b <= tope]

# ---------------------------------------------------------------------------
# 0. el archivo: contenido y fechas
# ---------------------------------------------------------------------------
@cifra('ARCHIVO', 'docs/history/archive-sha256.txt y archive-fechas.tsv (ARCHIVE-FECHAS.md)')
def _(h, completo):
    esperado = {}
    for l in open(os.path.join(ROOT, 'docs', 'history', 'archive-sha256.txt'), encoding='utf-8'):
        s, ruta = l.rstrip('\n').split('  ', 1)
        esperado[ruta[2:] if ruta.startswith('./') else ruta] = s
    distintos = [r for r, s in esperado.items()
                 if hashlib.sha256(open(os.path.join(ROOT, 'archive', r), 'rb').read()).hexdigest() != s]
    en_disco = sum(len(f) for _, _, f in os.walk(os.path.join(ROOT, 'archive')))
    h.fila('archivos en archive/', len(esperado), en_disco)
    h.fila('archivos con SHA-256 distinto del manifiesto', 0, len(distintos))
    with open(os.path.join(ROOT, 'docs', 'history', 'archive-fechas.tsv'), encoding='utf-8') as f:
        filas = list(csv.DictReader((l for l in f if not l.startswith('#')), delimiter='\t'))
    h.fila('archive-fechas.tsv: archivos, todos con el contenido de archive/', 734,
           sum(1 for r in filas if r['sha256_ok'] == 'si' and esperado.get(r['ruta']) is not None))
    h.fila('archive-fechas.tsv: ultima modificacion mas reciente', '2009-04-03 20:34:14',
           max(r['modificado_utc'] for r in filas))

# ---------------------------------------------------------------------------
# 1. reproduccion congelada (repro/build.sh)
# ---------------------------------------------------------------------------
@cifra('REPRO-SUMA', 'docs/history/A4-SCALING.md §1')
def _(h, completo):
    out, _, _ = corre(programa('repro', 'repro/bench/add_scaling.cpp'))
    med, mal = lee_suma(out)
    h.tabla('ciclos, bits', {8: 89, 16: 111, 32: 138, 64: 170, 128: 207, 256: 249, 512: 296,
                             1024: 360, 2048: 442}, med)
    h.sin_mal('resultados MAL', mal)

# ciclos a 10 y 20: los medidos el 22-oct-2026; PI-VERIFICATION.md §2 decia 1.379.544 y
# 6.268.894, que no se reproducen (ver su fe de erratas)
PI_REPRO = {10: (1338434, 18), 20: (6187140, 37), 40: (28756021, 74)}

@cifra('REPRO-PI', 'docs/history/PI-VERIFICATION.md §2 (decimales sin el 3; ver la fe de erratas)')
def _(h, completo):
    for d, (ciclos, dec) in PI_REPRO.items():
        out, err, _ = corre(programa('repro', 'repro/bench/pi.cpp'), d)
        h.fila('pi %d: clock_1' % d, ciclos, lee_clock(err))
        h.fila('pi %d: decimales correctos' % d, dec, decimales(out)[0])

# ---------------------------------------------------------------------------
# 2. la anomalia de 1024 bits y el costo por operacion (CSV de docs/history)
# ---------------------------------------------------------------------------
def _csv(nombre):
    with open(os.path.join(ROOT, 'docs', 'history', nombre)) as f:
        return list(csv.DictReader(l for l in f if not l.startswith('#')))

def _anom(nsaltos, nbits):
    def f(h, completo):
        filas = [r for r in _csv('anomalia-1024-datos.csv')
                 if int(r['saltos']) == nsaltos and int(r['bits_por_celda']) == nbits]
        tope = 4096 if nsaltos == 10 else 512
        esp = {int(r['bits']): int(r['ciclos']) for r in filas
               if completo or int(r['bits']) <= tope}
        out, _, _ = corre(programa('conf', 'tools/anomaly1024/sweep_suma.cpp', nsaltos, nbits),
                          *sorted(esp))
        med, mal = lee_suma(out)
        h.tabla('suma, bits', esp, med); h.sin_mal('resultados MAL', mal)
    return f

for _n in range(4, 11):
    cifra('ANOM-%d-8' % _n, 'docs/history/anomalia-1024-datos.csv (EXP-ANOMALIA-1024.md), '
          'escalera de %d saltos' % _n)(_anom(_n, 8))
cifra('ANOM-10-16', 'docs/history/anomalia-1024-datos.csv, escalera real, 16 bits por celda')(_anom(10, 16))

@cifra('ANOM-PREDICCION', 'docs/history/es/EXP-ANOMALIA-1024.md §0.4 (prediccion antes de correr)', 'completo')
def _(h, completo):
    out, _, _ = corre(programa('conf', 'tools/anomaly1024/sweep_suma.cpp', 10), 4096, 8192, 16384)
    med, mal = lee_suma(out)
    h.tabla('suma, bits', {4096: 558, 8192: 740, 16384: 1052}, med); h.sin_mal('resultados MAL', mal)

_spec_pr = importlib.util.spec_from_file_location('verifica_precision', os.path.join(ROOT, 'bench', 'verifica_precision.py'))
_vpr = importlib.util.module_from_spec(_spec_pr); _spec_pr.loader.exec_module(_vpr)

# peor caso por operacion: bits perdidos (redondeados a 0,1), a 64 y 128 bits; 0 = dentro de 1 ulp
PRECISION = {64: {'mult': 0, 'div': 0, 'raiz': 0, 'raiz1+': 0, 'raiz1-': 0, 'fraiz1+': 0,
                  'pow': 8.6, 'log2': 7.5, 'ln': 9.1, 'ln1+': 59.1},
             128: {'mult': 0, 'div': 0, 'raiz': 0, 'raiz1+': 0, 'raiz1-': 0, 'fraiz1+': 0,
                   'pow': 10.2, 'log2': 8.7, 'ln': 73.2, 'ln1+': 124.3}}

@cifra('PRECISION', 'docs/history/es/EXP-PRECISION-2008.md §2 (bits perdidos por operacion)')
def _(h, completo):
    out, _, _ = corre(programa('fs', 'bench/precision.cpp', 10), *sorted(PRECISION))
    filas, cargas = _vpr.analiza(out.splitlines())
    peor = _vpr.peores(filas)
    for W, esp in PRECISION.items():
        for op, bits in esp.items():
            h.fila('%s %d: bits perdidos' % (op, W), bits, round(peor[(op, W)][2], 1) if (op, W) in peor else None)
    h.fila('cargas desde un double que fallan', 'raiz 128 caso 8 (100 -> -28)',
           ', '.join('%s %d caso %d (%s -> %s)' % (op, W, c, p, g) for op, W, c, o, p, g in cargas) or 'ninguna')

@cifra('MULTDIV-PRED', 'docs/history/es/EXP-ESCALADO-ARITMETICO.md §1.3 (prediccion de las leyes exactas a 4096 y 8192 bits)')
def _(h, completo):
    for nsaltos, bits, m, d in ((14, 4096, 640189, 4186413), (15, 8192, 1425607, 9568571)):
        out, _, _ = corre(programa('fs', 'tools/cost/sweep_ops.cpp', nsaltos), bits)
        med, mal = lee_ops(out)
        h.tabla('ciclos', {('mult', bits): m, ('div', bits): d}, med); h.sin_mal('resultados MAL %d' % bits, mal)

@cifra('CELDA-4', 'docs/history/es/EXP-CELDA-DE-4-BITS.md §1 y §3 (celdas de 4 bits)')
def _(h, completo):
    out, _, _ = corre(programa('conf', 'tools/anomaly1024/sweep_suma.cpp', 13, 4), 8, 64)
    med, mal = lee_suma(out)
    h.tabla('libreria de 2004, suma, bits', {8: 80, 64: 80}, med)
    h.fila('libreria de 2004: resultados MAL', '8, 64', ', '.join(map(str, mal)))
    out, _, codigo = corre(programa('conf', 'tools/cuatro_bits/suma4.cpp', 13, 4), 2, 8, 64, 512, 1024)
    med = {int(p[0]): int(p[2]) for p in (l.split() for l in out.splitlines()) if len(p) == 4 and p[0].isdigit()}
    h.tabla('suma con celdas de 4 bits, 12L+22, bits', {2: 34, 8: 58, 64: 94, 512: 130, 1024: 142}, med)
    h.fila('suma con celdas de 4 bits: codigo de salida (1 = alguna mal)', 0, codigo)

@cifra('ASOCIATIVA', 'docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md §3 y §4 (busqueda libre, division de prueba en paralelo)')
def _(h, completo):
    out, _, _ = corre(programa('conf', 'tools/asociativa/libre.cpp', 13), 256, 0, 1, 2, 3, 8, 64)
    for l in out.splitlines():
        p = l.split()
        if len(p) == 5 and p[0].isdigit():
            k = int(p[1])
            h.fila('busqueda libre, 256 palabras, k=%d: salidas (2k-1)' % k, max(1, 2 * k - 1), int(p[2]))
            h.fila('busqueda libre, 256 palabras, k=%d: verificada' % k, 'ok', p[4])
    out, _, _ = corre(programa('fs', 'tools/asociativa/divisores.cpp', 13), 4096, 600851475143, 1000003)
    for l in out.splitlines():
        p = l.split(':')[0].split()
        if len(p) == 7 and p[0].isdigit():
            divs = l.split(':')[1].split()
            esp = {'600851475143': (5, ['71', '839', '1471']), '1000003': (1, [])}[p[1]]
            h.fila('divisores de %s entre 2 y 4097: salidas' % p[1], esp[0], int(p[4]))
            h.fila('divisores de %s entre 2 y 4097' % p[1], ' '.join(esp[1]) or 'ninguno', ' '.join(divs) or 'ninguno')

@cifra('ANOM-32768', 'docs/history/es/EXP-ANOMALIA-1024.md §6 (32768 bits, prediccion asentada sin correr)')
def _(h, completo):
    out, _, _ = corre(programa('fs', 'tools/anomaly1024/sweep_suma.cpp', 10), 32768)
    med, mal = lee_suma(out)
    h.tabla('suma, bits', {32768: 1622}, med); h.sin_mal('resultados MAL', mal)

_spec_es = importlib.util.spec_from_file_location('escalera', os.path.join(ROOT, 'tools', 'anomaly1024', 'escalera.py'))
_esc = importlib.util.module_from_spec(_spec_es); _spec_es.loader.exec_module(_esc)

@cifra('ESCALERA-FORMA', 'docs/history/es/EXP-ANOMALIA-1024.md §7.3 (forma cerrada contra los 198 puntos de los dos CSV)')
def _(h, completo):
    pts = list(_esc.puntos())
    h.fila('puntos medidos', 198, len(pts))
    h.fila('desvios de la forma cerrada', 0, sum(_esc.ciclos(b, E) != c for E, b, c in pts))

# rapido: tres escaleras (no potencias de dos, sin el 4, con un salto de 1000) hasta 1024 bits
ESC_RAPIDO = ['1 3 9 27 81 243 729', '1 16 256 4096', '1 2 4 8 16 32 64 128 256 512 1000']

@cifra('ESCALERAS', 'docs/history/escaleras-datos.csv (EXP-ANOMALIA-1024.md §7.3: 120 predicciones antes de medir)')
def _(h, completo):
    esp = {}
    for r in _csv('escaleras-datos.csv'):
        if completo or (r['escalera'] in ESC_RAPIDO and int(r['bits']) <= 1024):
            esp.setdefault(r['escalera'], {})[int(r['bits'])] = int(r['ciclos'])
    for E, d in esp.items():
        out, _, _ = corre(programa('fs', 'tools/anomaly1024/sweep_suma.cpp', saltos=E), *sorted(d))
        med, mal = lee_suma(out)
        h.tabla('{%s}, bits' % E.replace(' ', ','), d, med); h.sin_mal('{%s}: resultados MAL' % E.replace(' ', ','), mal)

def _costo(salto, nsaltos, nbits=None, tope=None):
    def f(h, completo):
        esp = {(r['operacion'], int(r['bits'])): int(r['ciclos']) for r in _csv('costo-aritmetico-datos.csv')
               if int(r['salto_max']) == salto and (tope is None or int(r['bits']) <= tope)}
        bits = sorted({b for _, b in esp})
        out, _, _ = corre(programa('conf', 'tools/cost/sweep_ops.cpp', nsaltos, nbits), *bits)
        med, mal = lee_ops(out)
        h.tabla('ciclos', esp, med); h.sin_mal('resultados MAL', mal)
    return f

# division SRT con el resto en carry-save: 2nL + 78n + 25L + 59 (EXP-DIVISION-SRT.md §3)
DIV_SRT = {4: 437, 8: 806, 16: 1535, 32: 3000, 64: 5969, 128: 12010, 256: 24323, 512: 49436, 1024: 100661, 2048: 205134}

@cifra('DIV-SRT', 'docs/history/es/EXP-DIVISION-SRT.md §3 (prototipo, 16 divisiones por ancho); fe de erratas del 1-dic-2026')
def _(h, completo):
    bits = [b for b in DIV_SRT if completo or b <= 512]
    out, _, _ = corre(programa('conf', 'tools/division/srt_div.cpp', 13), *bits)
    med, mal = {}, []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 6 and p[0].isdigit():
            med[int(p[0])] = int(p[4])
            if p[5] != 'ok': mal.append(int(p[0]))
    h.tabla('total, bits', {b: DIV_SRT[b] for b in bits}, med); h.sin_mal('divisiones MAL', mal)
    h.fila('ley 2nL + 78n + 25L + 59', 'exacta', 'exacta' if all(
        med.get(b) == 2 * b * (b.bit_length() - 1) + 78 * b + 25 * (b.bit_length() - 1) + 59 for b in bits) else 'no')
    if completo:
        out, _, _ = corre(programa('conf', 'tools/division/srt_div.cpp', 13), 4, 8, 16, 32, 64, 128,
                          env={'SRT_PALABRAS': '512', 'SRT_SEMILLA': '3'})
        h.fila('512 divisiones al azar por ancho, 4 a 128 bits, semilla 3', 6, out.count(' ok'))

# raiz SRT con el resto en carry-save: 2nL + 96n + 13L + 37 (EXP-DIVISION-SRT.md §6)
RAIZ_SRT = {4: 463, 8: 892, 16: 1753, 32: 3494, 64: 7027, 128: 14208, 256: 28813, 512: 58522, 1024: 118951, 2048: 241844}

@cifra('RAIZ-SRT', 'docs/history/es/EXP-DIVISION-SRT.md §6 (prototipo, 16 raices por ancho); fe de erratas del 1-dic-2026')
def _(h, completo):
    bits = [b for b in RAIZ_SRT if completo or b <= 512]
    out, _, _ = corre(programa('conf', 'tools/division/srt_raiz.cpp', 13), *bits)
    med, mal = {}, []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 6 and p[0].isdigit():
            med[int(p[0])] = int(p[4])
            if p[5] != 'ok': mal.append(int(p[0]))
    h.tabla('total, bits', {b: RAIZ_SRT[b] for b in bits}, med); h.sin_mal('raices MAL', mal)
    h.fila('ley 2nL + 96n + 13L + 37', 'exacta', 'exacta' if all(
        med.get(b) == 2 * b * (b.bit_length() - 1) + 96 * b + 13 * (b.bit_length() - 1) + 37 for b in bits) else 'no')
    if completo:
        out, _, _ = corre(programa('conf', 'tools/division/srt_raiz.cpp', 13), 4, 8, 16, 32, 64, 128,
                          env={'SRT_PALABRAS': '512', 'SRT_SEMILLA': '3'})
        h.fila('512 raices al azar por ancho, 4 a 128 bits, semilla 3', 6, out.count(' ok'))

# multiplicacion con carry-save: n*L + 24n + 14L + 32 (EXP-MULTIPLICACION-CARRY-SAVE.md §3)
MULT_CSA = {4: 164, 8: 290, 16: 536, 32: 1030, 64: 2036, 128: 4098, 256: 8336, 512: 17054, 1024: 34988, 2048: 71866}

@cifra('MULT-CSA', 'docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md §3 (prototipo, 16 productos por ancho); fe de erratas del 1-dic-2026')
def _(h, completo):
    bits = [b for b in MULT_CSA if completo or b <= 512]
    out, _, codigo = corre(programa('conf', 'tools/multiplicacion/csa_mult.cpp', 13), *bits)
    med, mal = {}, []
    for l in out.splitlines():
        p = l.split()
        if len(p) == 6 and p[0].isdigit():
            med[int(p[0])] = int(p[4])
            if p[5] != 'ok': mal.append(int(p[0]))
    h.tabla('total, bits', {b: MULT_CSA[b] for b in bits}, med); h.sin_mal('productos MAL', mal)
    h.fila('ley n*L + 24n + 14L + 32', 'exacta', 'exacta' if all(
        med.get(b) == b * (b.bit_length() - 1) + 24 * b + 14 * (b.bit_length() - 1) + 32 for b in bits) else 'no')

# la multiplicacion con carry-save en la libreria: perfil prefijos+csa (src/l1/mapk_mult.c)
MULT_CSA_LIB = {13: {64: 2623, 128: 5141, 256: 10283, 512: 20801, 1024: 42327, 2048: 86381},
                10: {256: 10283, 512: 21316, 1024: 95934}}

@cifra('MULT-CSA-LIB', 'docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md §7 (en la libreria: n*L + 31n + 22L + 123); fe de erratas del 1-dic-2026')
def _(h, completo):
    for ns, esp in MULT_CSA_LIB.items():
        out, _, _ = corre(programa('fs_l1csa', 'tools/cost/sweep_ops.cpp', ns), *sorted(esp))
        med, mal = lee_ops(out)
        h.tabla('%d saltos, mult' % ns, {('mult', b): c for b, c in esp.items()},
                {k: v for k, v in med.items() if k[0] == 'mult'})
        h.sin_mal('%d saltos: MAL' % ns, mal)
    h.fila('ley n*L + 31n + 22L + 123, 13 saltos', 'exacta', 'exacta' if all(
        c == b * (b.bit_length() - 1) + 31 * b + 22 * (b.bit_length() - 1) + 123
        for b, c in MULT_CSA_LIB[13].items()) else 'no')

@cifra('MULT-CSA-BITS', 'docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md §7.1 (operandos de ancho completo, contra 2004 y el anfitrion)')
def _(h, completo):
    casos, anchos = (12, [64, 128, 256, 512, 1024, 2048]) if completo else (6, [64, 512])
    a = corre(programa('conf', 'bench/mult_bits.cpp', 13), casos, *anchos)[0].split('\n')
    b = corre(programa('l1csa', 'bench/mult_bits.cpp', 13), casos, *anchos)[0].split('\n')
    A = [l.split() for l in a if l.strip()]; B = [l.split() for l in b if l.strip()]
    def sg(x, n): v = int(x, 16); return v - (1 << n) if v >> (n - 1) else v
    dist = sum(x[5] != y[5] for x, y in zip(A, B))
    mal = sum(int(y[5], 16) != ((sg(y[3], int(y[0])) * sg(y[4], int(y[0]))) >> int(y[1])) & ((1 << int(y[0])) - 1) for y in B)
    h.fila('productos', len(anchos) * 3 * casos, len(B))
    h.fila('distintos de 2004', 0, dist if len(A) == len(B) else None)
    h.fila('distintos del anfitrion', 0, mal)

PI_CSA = [(('chudnovsky', 40, 0, 'corta'), 1006240, 790260, 55), (('borwein', 40), 2602409, 2148851, 148)]
PI_CSA_GRANDE = [(('chudnovsky', 160, 0, 'corta'), 10621248, 7250420, 169), (('borwein', 160), 11738386, 9656404, 170)]

def _pi_csa(h, filas):
    for args, c_pref, c_csa, dec in filas:
        nombre = ' '.join(str(x) for x in args)
        sal = []
        for cons, esp in (('fs_l1', c_pref), ('fs_l1csa', c_csa)):
            out, err, _ = corre(programa(cons, 'bench/pi_otros.cpp', 13), *args)
            h.fila('%s, %s: clock_1' % (nombre, 'prefijos' if cons == 'fs_l1' else 'carry-save'), esp, lee_clock(err))
            sal.append(out)
        n, _ = decimales(sal[1])
        h.fila('%s: decimales correctos' % nombre, dec, n)
        h.fila('%s: salida igual a la de prefijos' % nombre, 'igual', 'igual' if sal[0] == sal[1] else 'distinta')

@cifra('PI-CSA', 'docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md §7.2 (pi con la multiplicacion con carry-save); fe de erratas del 1-dic-2026')
def _(h, completo):
    _pi_csa(h, PI_CSA)

@cifra('PI-CSA-GRANDE', 'docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md §7.2 (160 decimales); fe de erratas del 1-dic-2026', 'completo')
def _(h, completo):
    _pi_csa(h, PI_CSA_GRANDE)

# ---------------------------------------------------------------------------
# la division SRT en la libreria (perfil prefijos+csa+srt, EXP-DIVISION-SRT-LIBRERIA.md)
# ---------------------------------------------------------------------------
DIV_SRT_LIB = {13: {32: 6830, 64: 12957, 128: 25306, 256: 50325, 512: 101214, 1024: 204837, 2048: 415994},
               10: {256: 50325, 512: 187654, 1024: 481606}}

@cifra('DIV-SRT-LIB', 'docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md §3 (en la libreria: (2 tam - 1)(2L + 79) + E); fe de erratas del 1-dic-2026')
def _(h, completo):
    for ns, esp in DIV_SRT_LIB.items():
        out, _, _ = corre(programa('fs_l1srt', 'tools/cost/sweep_ops.cpp', ns), *sorted(esp))
        med, mal = lee_ops(out)
        h.tabla('%d saltos, div' % ns, {('div', b): c for b, c in esp.items()},
                {k: v for k, v in med.items() if k[0] == 'div'})
        h.sin_mal('%d saltos: MAL' % ns, mal)
    # con la escalera real, a 512 y 1024 bits faltan saltos: queda la division del perfil prefijos+csa
    out, _, _ = corre(programa('fs_l1csa', 'tools/cost/sweep_ops.cpp', 10), 512, 1024)
    med, _ = lee_ops(out)
    h.fila('escalera real, 512 y 1024: iguales a prefijos+csa', 'iguales',
           'iguales' if all(med.get(('div', b)) == DIV_SRT_LIB[10][b] for b in (512, 1024)) else 'distintos')

@cifra('DIV-SRT-BITS', 'docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md §2 (operandos de ancho completo, contra 2004 y el anfitrion)')
def _(h, completo):
    for ns, nb, casos, anchos in ((13, 8, 12, [64, 128, 256, 512, 1024]), (13, 8, 6, [32, 2048]),
                                  (10, 8, 6, [64, 128, 256, 512]), (13, 16, 4, [64, 256, 512])) \
            if completo else ((13, 8, 6, [64, 512]), (10, 8, 4, [256]), (13, 16, 2, [64])):
        a = corre(programa('conf', 'bench/div_bits.cpp', ns, nb), casos, *anchos)[0].split('\n')
        b = corre(programa('l1srt', 'bench/div_bits.cpp', ns, nb), casos, *anchos)[0].split('\n')
        A = [l.split() for l in a if l.strip()]; B = [l.split() for l in b if l.strip()]
        def sg(x, n): v = int(x, 16); return v - (1 << n) if v >> (n - 1) else v
        def anf(y):
            n, coma = int(y[0]), int(y[1]); x, d = sg(y[3], n), sg(y[4], n)
            q = abs(x) * (1 << n) // abs(d); t = -q if (x < 0) ^ (d < 0) else q
            return (t >> (n - coma)) & ((1 << n) - 1)
        nombre = '%d saltos, %d bits por celda, %s bits' % (ns, nb, ' '.join(map(str, anchos)))
        h.fila(nombre + ': cocientes', len(anchos) * 3 * casos, len(B))
        h.fila(nombre + ': distintos de 2004', 0, sum(x[5] != y[5] for x, y in zip(A, B)) if len(A) == len(B) else None)
        h.fila(nombre + ': distintos del anfitrion', 0, sum(int(y[5], 16) != anf(y) for y in B))

# (programa, argumentos, saltos): (prefijos+csa, prefijos+csa+srt, decimales correctos)
PI_SRT = {('bench/pi_gl.cpp', (40,), 13): (1273632, 1200507, 83),
          ('bench/pi_gl.cpp', (40,), 10): (1338692, 1338692, 83),
          ('repro/bench/pi.cpp', (40,), 10): (19509147, 19509147, 74),
          ('bench/pi_otros.cpp', ('borwein', 40), 13): (2148851, 1856351, 148),
          ('bench/pi_otros.cpp', ('chudnovsky', 40), 13): (1243902, 878277, 55),
          ('bench/pi_otros.cpp', ('chudnovsky', 40, 6), 13): (1724828, 1212953, 84),
          ('bench/pi_otros.cpp', ('chudnovsky', 40, 6, 'corta'), 13): (1052984, 979859, 84)}
PI_SRT_GRANDE = {('bench/pi_gl.cpp', (80,), 13): (2701409, 2531189, 83),
                 ('bench/pi_gl.cpp', (160,), 13): (6555975, 6168866, 170),
                 ('bench/pi_gl.cpp', (320,), 14): (15615827, 14749683, 344),
                 ('bench/pi_otros.cpp', ('borwein', 160), 13): (9656404, 8107968, 170),
                 ('bench/pi_otros.cpp', ('chudnovsky', 160), 13): (14102366, 9069949, 169),
                 ('bench/pi_otros.cpp', ('chudnovsky', 160, 0, 'corta'), 13): (7250420, 6863311, 169)}

def _pi_srt(h, filas, antes='fs_l1csa', ahora='fs_l1srt'):
    for (fuente, args, ns), (c_antes, c_ahora, dec) in filas.items():
        nombre = '%s %s, %d saltos' % (os.path.basename(fuente).replace('.cpp', ''), ' '.join(map(str, args)), ns)
        sal = []
        for cons, esp in ((antes, c_antes), (ahora, c_ahora)):
            out, err, _ = corre(programa(cons, fuente, ns), *args)
            h.fila('%s, %s: clock_1' % (nombre, PERFIL[cons]), esp, lee_clock(err))
            sal.append(out)
        h.fila(nombre + ': decimales correctos', dec, decimales(sal[1])[0])
        h.fila(nombre + ': salida igual a la de ' + PERFIL[antes], 'igual', 'igual' if sal[0] == sal[1] else 'distinta')

@cifra('PI-SRT', 'docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md §4 (pi con la division SRT); fe de erratas del 1-dic-2026')
def _(h, completo):
    _pi_srt(h, PI_SRT)

@cifra('PI-SRT-GRANDE', 'docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md §4 (80 a 320 decimales); fe de erratas del 1-dic-2026', 'completo')
def _(h, completo):
    _pi_srt(h, PI_SRT_GRANDE)

@cifra('DEMANDA-SRT', 'docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md §5 (el perfil nuevo, predicho desde la demanda de 2004); fe de erratas del 1-dic-2026')
def _(h, completo):
    _demanda(h, DEMANDA_SRT)

# ---------------------------------------------------------------------------
# la raiz SRT en la libreria (perfil prefijos+csa+srt+raiz, EXP-RAIZ-SRT-LIBRERIA.md)
# ---------------------------------------------------------------------------
RAIZ_SRT_LIB = {16: (2923, 2281), 32: (7071, 4207), 64: (16995, 7997), 128: (40423, 15571),
                256: (95083, 30833), 512: (221295, 61719), 1024: (510067, 124357), 2048: (1165431, 251515)}

def _raiz_bits(h, ns, nb, casos, anchos, cons='l1raiz'):
    """bench/raiz_bits.cpp con 2004 y con cons: (filas de 2004, filas de cons)"""
    a = corre(programa('conf', 'bench/raiz_bits.cpp', ns, nb), casos, *anchos)[0].split('\n')
    b = corre(programa(cons, 'bench/raiz_bits.cpp', ns, nb), casos, *anchos)[0].split('\n')
    return [l.split() for l in a if l.strip()], [l.split() for l in b if l.strip()]

@cifra('RAIZ-SRT-LIB', 'docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md §3 (en la libreria: tam (2L + 100) + E); fe de erratas del 1-dic-2026')
def _(h, completo):
    anchos = sorted(RAIZ_SRT_LIB) if completo else [16, 64, 512]
    A, B = _raiz_bits(h, 13, 8, 1, anchos)
    for x, y in zip(A, B):
        if int(x[1]) != 0: continue
        n = int(x[0]); c04, csrt = RAIZ_SRT_LIB[n]
        h.fila('raiz %d, coma 0: 2004' % n, c04, int(x[6]))
        h.fila('raiz %d, coma 0: SRT' % n, csrt, int(y[6]))
    # con la escalera real, a 512 bits falta el salto de 1024 celdas: queda la raiz de prefijos
    A, B = _raiz_bits(h, 10, 8, 1, [512])
    C = corre(programa('l1csa', 'bench/raiz_bits.cpp', 10, 8), 1, 512)[0].split()
    h.fila('escalera real, 512: igual a prefijos+csa', 'igual', 'igual' if B[0][6] == C[6] else 'distinta')

@cifra('RAIZ-SRT-BITS', 'docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md §2 (operandos de ancho completo, contra 2004 y el anfitrion)')
def _(h, completo):
    for ns, nb, casos, anchos in ((13, 8, 12, [64, 128, 256, 512, 1024]), (13, 8, 6, [16, 32, 2048]),
                                  (10, 8, 6, [64, 128, 256, 512]), (13, 16, 4, [64, 256, 512])) \
            if completo else ((13, 8, 8, [16, 64, 512]), (10, 8, 4, [256]), (13, 16, 2, [64])):
        A, B = _raiz_bits(h, ns, nb, casos, anchos)
        nombre = '%d saltos, %d bits por celda, %s bits' % (ns, nb, ' '.join(map(str, anchos)))
        h.fila(nombre + ': raices', len(anchos) * 3 * casos, len(B))
        h.fila(nombre + ': distintas de 2004', 0, sum(x[5] != y[5] for x, y in zip(A, B)) if len(A) == len(B) else None)
        h.fila(nombre + ': distintas del anfitrion', 0,
               sum(int(y[5], 16) != (math.isqrt(int(y[3], 16) << int(y[1])) & ((1 << int(y[0])) - 1)) for y in B))

# (programa, argumentos, saltos): (prefijos+csa+srt, prefijos+csa+srt+raiz, decimales correctos)
PI_RAIZ = {('bench/pi_gl.cpp', (40,), 13): (1200507, 709995, 83),
           ('bench/pi_gl.cpp', (40,), 10): (1338692, 1338692, 83),
           ('repro/bench/pi.cpp', (40,), 10): (19509147, 19509147, 74),
           ('bench/pi_otros.cpp', ('borwein', 40), 13): (1856351, 1284087, 148),
           ('bench/pi_otros.cpp', ('chudnovsky', 40), 13): (878277, 796525, 55),
           ('bench/pi_otros.cpp', ('chudnovsky', 40, 6, 'corta'), 13): (979859, 898107, 84)}
PI_RAIZ_GRANDE = {('bench/pi_gl.cpp', (80,), 13): (2531189, 1427297, 83),
                  ('bench/pi_gl.cpp', (160,), 13): (6168866, 3312446, 170),
                  ('bench/pi_gl.cpp', (320,), 14): (14749683, 7587299, 344),
                  ('bench/pi_otros.cpp', ('borwein', 160), 13): (8107968, 5251548, 170),
                  ('bench/pi_otros.cpp', ('chudnovsky', 160), 13): (9069949, 8661889, 169),
                  ('bench/pi_otros.cpp', ('chudnovsky', 160, 0, 'corta'), 13): (6863311, 6455251, 169)}

@cifra('PI-RAIZ', 'docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md §4 (pi con la raiz SRT); fe de erratas del 1-dic-2026')
def _(h, completo):
    _pi_srt(h, PI_RAIZ, 'fs_l1srt', 'fs_l1raiz')

@cifra('PI-RAIZ-GRANDE', 'docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md §4 (80 a 320 decimales); fe de erratas del 1-dic-2026', 'completo')
def _(h, completo):
    _pi_srt(h, PI_RAIZ_GRANDE, 'fs_l1srt', 'fs_l1raiz')

@cifra('DEMANDA-RAIZ', 'docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md §5 (el perfil nuevo, predicho desde la demanda de 2004); fe de erratas del 1-dic-2026')
def _(h, completo):
    _demanda(h, DEMANDA_RAIZ)

# ancho eficiente: la escalera real (salto maximo 512) contra la completa, arriba de 2048 bits
ANCHO_EF = {10: {('suma', 4096): 558, ('resta', 4096): 626, ('mult', 4096): 754006, ('div', 4096): 4612782,
                 ('suma', 8192): 740, ('resta', 8192): 826, ('mult', 8192): 1946138, ('div', 8192): 11715716},
            15: {('suma', 4096): 467, ('resta', 4096): 527, ('mult', 4096): 640189, ('div', 4096): 4186413,
                 ('suma', 8192): 534, ('resta', 8192): 598, ('mult', 8192): 1425607, ('div', 8192): 9568571}}

@cifra('ANCHO-EFICIENTE', 'docs/design/es/COSTO-DEL-CABLEADO.md §3.6 (4096 y 8192 bits, salto maximo 512 y completa: 16384, el 2n de mult y div)')
def _(h, completo):
    for nsaltos, esp in ANCHO_EF.items():
        out, _, _ = corre(programa('fs', 'tools/cost/sweep_ops.cpp', nsaltos), 4096, 8192)
        med, mal = lee_ops(out)
        h.tabla('salto max %d' % (1 << (nsaltos - 1)), esp, med); h.sin_mal('salto max %d: MAL' % (1 << (nsaltos - 1)), mal)

cifra('COSTO-512', 'docs/history/costo-aritmetico-datos.csv (EXP-ESCALADO-ARITMETICO.md), escalera real')(_costo(512, 10))
cifra('COSTO-4096', 'docs/history/costo-aritmetico-datos.csv, escalera de 13 saltos')(_costo(4096, 13))
cifra('16BITS-OPS', 'docs/history/es/EXP-16-BITS-POR-CELDA.md §1: identicos a 8 bits por celda')(_costo(4096, 13, 16, 128))

# presupuesto de cableado: (salto maximo -> suma, resta, mult, div)
CABLE = {
    512: {1024: (296, 344, 56735, 329987), 512: (296, 344, 57250, 331014), 256: (308, 356, 58804, 335160),
          128: (333, 383, 62558, 348580), 64: (387, 443, 71096, 383620), 32: (502, 572, 89586, 464972),
          16: (742, 842, 128364, 642020), 8: (1235, 1397, 208102, 1013532)},
    256: {512: (249, 293, 25173, 137973), 256: (249, 293, 25432, 138488), 128: (261, 305, 26218, 140586),
          64: (286, 332, 28116, 147350), 32: (340, 392, 32430, 164982)},
}
for _salto in (1024, 512, 256, 128, 64, 32, 16, 8):
    def _cable(salto):
        def f(h, completo):
            n = salto.bit_length()                  # salto = 2^(n-1)
            bits = [b for b in (256, 512) if salto in CABLE[b]]
            out, _, _ = corre(programa('conf', 'tools/cost/sweep_ops.cpp', n), *bits)
            med, mal = lee_ops(out)
            esp = {(op, b): CABLE[b][salto][i] for b in bits
                   for i, op in enumerate(('suma', 'resta', 'mult', 'div'))}
            h.tabla('ciclos', esp, med); h.sin_mal('resultados MAL', mal)
        return f
    cifra('CABLE-%d' % _salto, 'docs/design/es/COSTO-DEL-CABLEADO.md §4, salto maximo %d' % _salto,
          'rapido' if _salto >= 256 else 'completo')(_cable(_salto))

@cifra('MODELOS', 'tools/anomaly1024/modelo.py y tools/cost/modelo_costo.py: las leyes contra los CSV')
def _(h, completo):
    for script, datos in (('tools/anomaly1024/modelo.py', 'anomalia-1024-datos.csv'),
                          ('tools/cost/modelo_costo.py', 'costo-aritmetico-datos.csv')):
        r = subprocess.run([sys.executable, os.path.join(ROOT, script), os.path.join(ROOT, 'docs', 'history', datos)],
                           capture_output=True, text=True)
        h.fila('%s sobre %s: codigo de salida' % (os.path.basename(script), datos), 0, r.returncode)

# ---------------------------------------------------------------------------
# 3. suma sin OR: la de 2004 por fase y Kogge-Stone suelta
# ---------------------------------------------------------------------------
ANCHOS9 = [8, 16, 32, 64, 128, 256, 512, 1024, 2048]

@cifra('FASES', 'docs/history/suma-fases-datos.csv (EXP-SUMA-SIN-OR.md §2)')
def _(h, completo):
    filas = {r['fase']: r for r in _csv('suma-fases-datos.csv')}
    clave = programa('sitio', 'tools/anomaly1024/trace_suma.cpp', 13)
    pares = []
    for b in ANCHOS9:
        traza = os.path.join(WORK, 'fases_%d.txt' % b)
        corre(clave, b, env={'SITEOUT': traza}); pares.append('%d=%s' % (b, traza))
    r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools/site_trace/clasifica.py'),
                        binario(clave)] + pares, capture_output=True, text=True, check=True)
    med = {}
    for l in r.stdout.splitlines()[1:]:
        p = l.split()
        nombre = ' '.join(p[:-len(ANCHOS9)])
        med[nombre] = [int(x) for x in p[-len(ANCHOS9):]]
    for nombre, fila in filas.items():
        if nombre.startswith('kogge_stone'): continue
        h.fila(nombre, [int(fila[str(b)]) for b in ANCHOS9], med.get(nombre))

@cifra('KS-SUELTA', 'docs/history/suma-fases-datos.csv, fila kogge_stone (EXP-SUMA-SIN-OR.md §3: 14L+18)')
def _(h, completo):
    out, _, codigo = corre(programa('conf', 'tools/kogge_stone/ks_suma.cpp', 13), *ANCHOS9)
    med, mal = lee_suma(out)
    h.tabla('ciclos, bits', {b: 14 * (b.bit_length() - 1) + 18 for b in ANCHOS9}, med)
    h.sin_mal('resultados MAL', mal)

# ---------------------------------------------------------------------------
# 4. aritmetica de prefijos contra la de 2004 (bench/aritmetica_ks.cpp)
# ---------------------------------------------------------------------------
import math
_HOST = {'suma': lambda a, b: a + b, 'resta': lambda a, b: a - b, 'mult': lambda a, b: a * b,
         'div': lambda a, b: a / b, 'raiz': lambda a, b: math.isqrt(int(a))}

def compara(h, op, nsaltos, casos, esp, nbits=None):
    """corre op con las dos aritmeticas; esp = {bits: (ciclos 2004, ciclos prefijos)}"""
    bits = sorted(esp)
    a = lee_pares(corre(programa('conf', 'bench/aritmetica_ks.cpp', nsaltos, nbits), op, casos, *bits)[0])
    b = lee_pares(corre(programa('l1', 'bench/aritmetica_ks.cpp', nsaltos, nbits), op, casos, *bits)[0])
    med, distinto, mal = {}, 0, 0
    for x, y in zip(a, b):
        if float(x[5]) != float(y[5]): distinto += 1
        if float(y[5]) != _HOST[op](float(x[3]), float(x[4])): mal += 1
        med.setdefault(int(x[1]), set()).add((int(x[6]), int(y[6])))
    med = {k: (v.pop() if len(v) == 1 else 'dependen del dato') for k, v in med.items()}
    h.tabla('%s, ciclos (2004, prefijos), bits' % op, esp, med)
    h.fila('%s: operaciones' % op, len(bits) * casos, min(len(a), len(b)))
    h.fila('%s: resultados distintos entre 2004 y prefijos' % op, 0, distinto)
    h.fila('%s: resultados distintos de a %s b' % (op, op), 0, mal)

PREFIJOS13 = {
    'suma':  dict(zip(ANCHOS9, zip((89, 111, 138, 170, 207, 249, 296, 348, 405),
                                   (89, 111, 138, 148, 160, 172, 184, 196, 208)))),
    'resta': dict(zip(ANCHOS9, zip((113, 139, 170, 206, 247, 293, 344, 400, 461),
                                   (113, 139, 170, 154, 166, 178, 190, 202, 214)))),
    'mult':  dict(zip(ANCHOS9, zip((521, 1057, 2263, 4993, 11179, 25173, 56735, 127657, 286387),
                                   (521, 1057, 2263, 4641, 9675, 20245, 42399, 88745, 185523)))),
    'div':   dict(zip(ANCHOS9, zip((1439, 3613, 9163, 23001, 56807, 137973, 329987, 778513, 1814815),
                                   (1439, 3613, 7755, 16985, 37095, 80629, 174339, 375057, 803103)))),
    'raiz':  dict(zip(ANCHOS9, zip((1215, 2923, 7071, 16995, 40423, 95083, 221295, 510067, 1165431),
                                   (1215, 2923, 6367, 13987, 30567, 66411, 143471, 308339, 659575)))),
}
CASOS_DOC = {'suma': 40, 'resta': 40, 'mult': 16, 'div': 10, 'raiz': 12}
for _op in PREFIJOS13:
    def _pref(op):
        def f(h, completo):
            tope = 2048 if op in ('suma', 'resta') else 512
            esp = {b: v for b, v in PREFIJOS13[op].items() if completo or b <= tope}
            compara(h, op, 13, CASOS_DOC[op] if completo else 8, esp)
        return f
    cifra('PREF-%s' % _op.upper(), 'docs/history/es/EXP-ARITMETICA-PREFIJOS.md §3 y §5 (escalera de 13 saltos)')(_pref(_op))

@cifra('PREF-16BITS', 'docs/history/es/EXP-ARITMETICA-PREFIJOS.md §3: las mismas cifras con 16 bits por celda')
def _(h, completo):
    for op in ('suma', 'div'):
        compara(h, op, 13, 6, {b: PREFIJOS13[op][b] for b in (64, 512)}, nbits=16)

REAL = {
    'suma':  {64: (170, 148), 512: (296, 184), 1024: (360, 220), 2048: (442, 292), 4096: (558, 436)},
    'resta': {1024: (412, 226), 2048: (500, 298)},
    'mult':  {256: (25173, 20245), 512: (57250, 42914), 1024: (131774, 95934)},
    'div':   {256: (137973, 80629), 512: (331014, 187654), 1024: (788806, 481606)},
    'raiz':  {256: (95083, 66411), 512: (222831, 151151), 1024: (525441, 371841)},
}
for _op in REAL:
    def _real(op):
        def f(h, completo):
            compara(h, op, 10, 12 if completo else 4, REAL[op])
        return f
    cifra('REAL-%s' % _op.upper(), 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §2 (escalera real)')(_real(_op))

@cifra('REAL-LIMITE', 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §6 (mas alla de 4096 bits)', 'completo')
def _(h, completo):
    compara(h, 'suma', 10, 4, {8192: (740, 724), 16384: (1052, 1052)})

@cifra('REAL-16BITS', 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §2: 16 bits por celda')
def _(h, completo):
    compara(h, 'suma', 10, 4, {1024: (360, 220), 4096: (558, 436)}, nbits=16)
    compara(h, 'raiz', 10, 2, {1024: (525441, 371841)}, nbits=16)

# ---------------------------------------------------------------------------
# 5. punto flotante (bench/flotante_ks.cpp)
# ---------------------------------------------------------------------------
def compara_flot(h, op, exp, casos, esp, nbits=None, solo2004=False):
    mant = sorted(esp)
    a = lee_pares(corre(programa('conf', 'bench/flotante_ks.cpp', 13, nbits), op, casos, exp, *mant)[0])
    b = a if solo2004 else lee_pares(corre(programa('l1', 'bench/flotante_ks.cpp', 13, nbits),
                                            op, casos, exp, *mant)[0])
    med, distinto, fuera = {}, 0, 0
    for x, y in zip(a, b):
        if x[5] != y[5]: distinto += 1
        va, vb, r = float(x[3]), float(x[4]), float(y[5])
        exacto = _HOST[op](va, vb)
        ref = max(abs(va), abs(vb), abs(exacto)) if op in ('suma', 'resta') else abs(exacto)
        if abs(r - exacto) / (ref or 1) > max(2.0 ** -(int(x[1]) - 4), 1e-15): fuera += 1
        c = int(x[6]) if solo2004 else (int(x[6]), int(y[6]))
        med.setdefault(int(x[1]), set()).add(c)
    med = {k: (v.pop() if len(v) == 1 else 'dependen del dato') for k, v in med.items()}
    h.tabla('%s, exponente %d, ciclos, mantisa' % (op, exp), esp, med)
    if not solo2004: h.fila('%s: resultados distintos entre 2004 y prefijos' % op, 0, distinto)
    h.fila('%s: fuera de tolerancia' % op, 0, fuera)

FLOT16 = {
    'suma':  {32: (1020, 1020), 64: (1152, 1130), 128: (1296, 1249), 256: (1449, 1372)},
    'resta': {32: (1052, 1052), 64: (1188, 1166), 128: (1336, 1289), 256: (1493, 1416)},
    'mult':  {32: (4960, 4960), 64: (9893, 9541), 128: (20621, 19117), 256: (44024, 39096)},
    'div':   {32: (11908, 10500), 64: (27945, 21929), 128: (66289, 46577), 256: (156860, 99516)},
}
for _op in FLOT16:
    def _flot(op):
        def f(h, completo):
            compara_flot(h, op, 16, 12 if completo else 6, FLOT16[op])
        return f
    cifra('FLOT-%s' % _op.upper(), 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §4.2')(_flot(_op))

@cifra('FLOT-16BITS', 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §4.2: division con 16 bits por celda')
def _(h, completo):
    compara_flot(h, 'div', 16, 6, {b: FLOT16['div'][b] for b in (64, 256)}, nbits=16)

@cifra('FLOT-2004', 'docs/history/es/EXP-16-BITS-POR-CELDA.md §3 (mantisa 32, exponente 8, 8 y 16 bits por celda)')
def _(h, completo):
    for nbits in (8, 16):
        for op, c in (('suma', 948), ('resta', 980), ('mult', 4754), ('div', 11668)):
            compara_flot(h, op, 8, 6, {32: c}, nbits=nbits, solo2004=True)

# ---------------------------------------------------------------------------
# 6. capacidad del bloque
# ---------------------------------------------------------------------------
def _cabe(clave, *args):
    out, err, codigo = corre(clave, *args)
    return 'entra' if codigo == 0 and re.search(r'\bOK\b', out) else 'no entra'

@cifra('CAPACIDAD', 'docs/history/es/EXP-16-BITS-POR-CELDA.md §2')
def _(h, completo):
    for nbits, n in ((8, 42), (16, 106)):
        clave = programa('conf', 'tools/cost/capacidad.cpp', None, nbits)
        h.fila('punto fijo, 64 bits, %d bits por celda: %d variables' % (nbits, n), 'entra', _cabe(clave, 64, n))
        h.fila('punto fijo, 64 bits, %d bits por celda: %d variables' % (nbits, n + 1), 'no entra', _cabe(clave, 64, n + 1))
    for nbits, n in ((8, 20), (16, 52)):
        clave = programa('conf', 'tools/cost/capacidad_flot.cpp', None, nbits)
        h.fila('flotante 32/8, %d bits por celda: %d variables' % (nbits, n), 'entra', _cabe(clave, 32, 8, n))
        h.fila('flotante 32/8, %d bits por celda: %d variables' % (nbits, n + 1), 'no entra', _cabe(clave, 32, 8, n + 1))

# ---------------------------------------------------------------------------
# 7. pi
# ---------------------------------------------------------------------------
def _pi(h, clave, d, ciclos, dec, referencia=None):
    out, err, _ = corre(clave, d)
    h.fila('pi %d: clock_1' % d, ciclos, lee_clock(err))
    n, digitos = decimales(out)
    if dec is not None: h.fila('pi %d: decimales correctos' % d, dec, n)
    return digitos

@cifra('PI-PREFIJOS', 'docs/history/es/EXP-ARITMETICA-PREFIJOS.md §5.3 (radicales anidados, 13 saltos)')
def _(h, completo):
    for d, c04, cks in ((10, 1338434, 1013105), (20, 6187140, 4323345), (40, 28557877, 18518427)):
        a = _pi(h, programa('conf', 'repro/bench/pi.cpp', 13), d, c04, None)
        b = _pi(h, programa('l1', 'repro/bench/pi.cpp', 13), d, cks, PI_REPRO[d][1])
        h.fila('pi %d: digitos de prefijos iguales a los de 2004' % d, 'iguales', 'iguales' if a == b else 'distintos')

@cifra('PI-REAL', 'docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md §3 (escalera real)')
def _(h, completo):
    a = _pi(h, programa('repro', 'repro/bench/pi.cpp'), 40, 28756021, 74)
    b = _pi(h, programa('l1', 'repro/bench/pi.cpp', 10), 40, 19509147, 74)
    h.fila('pi 40: digitos de prefijos iguales a los de 2004', 'iguales', 'iguales' if a == b else 'distintos')
    g = _pi(h, programa('conf', 'bench/pi_gl.cpp', 10), 40, 2309618, 83)
    k = _pi(h, programa('l1', 'bench/pi_gl.cpp', 10), 40, 1576270, 83)
    h.fila('Gauss-Legendre 40: digitos de prefijos iguales a los de 2004', 'iguales', 'iguales' if g == k else 'distintos')
    _pi(h, programa('conf', 'bench/pi_gl.cpp', 10), 20, 849050, 40)
    _pi(h, programa('l1', 'bench/pi_gl.cpp', 10), 20, 602689, 40)

@cifra('PI-16BITS', 'docs/history/es/EXP-16-BITS-POR-CELDA.md §1 (pi.cpp, escalera real, 16 bits por celda)')
def _(h, completo):
    _pi(h, programa('conf', 'repro/bench/pi.cpp', 10, 16), 40, 28756005, 74)

@cifra('PI-GL', 'docs/history/es/EXP-PI-GAUSS-LEGENDRE.md §1 (13 saltos)')
def _(h, completo):
    for d, c04, cks, dec in ((10, 303540, 233202, 18), (20, 849050, 602689, 40), (40, 2293710, 1511210, 83)):
        a = _pi(h, programa('conf', 'bench/pi_gl.cpp', 13), d, c04, dec)
        b = _pi(h, programa('l1', 'bench/pi_gl.cpp', 13), d, cks, dec)
        h.fila('pi %d: digitos de prefijos iguales a los de 2004' % d, 'iguales', 'iguales' if a == b else 'distintos')

for _d, _ns, _c04, _cks, _dec in ((80, 13, 5256755, 3212007, 83), (160, 13, 13713100, 7844821, 170),
                                  (320, 14, 34947047, 18777017, 344)):
    def _grande(d, ns, c04, cks, dec):
        def f(h, completo):
            a = _pi(h, programa('conf', 'bench/pi_gl.cpp', ns), d, c04, dec)
            b = _pi(h, programa('l1', 'bench/pi_gl.cpp', ns), d, cks, dec)
            h.fila('pi %d: digitos de prefijos iguales a los de 2004' % d, 'iguales', 'iguales' if a == b else 'distintos')
        return f
    cifra('PI-GL-%d' % _d, 'docs/history/es/EXP-PI-GAUSS-LEGENDRE.md §6', 'completo')(_grande(_d, _ns, _c04, _cks, _dec))

# el programa de 2008 a 80, 160 y 320 decimales: solo con el simulador rapido (con f_MAP tardaria de horas
# a dias); los valores, los que estimaba EXP-PI-GAUSS-LEGENDRE.md §6 antes de poder correrlo
for _d, _ns, _c04, _cks, _dec, _nivel in ((80, 13, 131105745, 79261451, 151, 'rapido'),
                                         (160, 13, 597899540, 338395165, 305, 'completo'),
                                         (320, 14, 2708156802, 1440239701, 614, 'completo')):
    def _pi2008(d, ns, c04, cks, dec):
        def f(h, completo):
            a = _pi(h, programa('fs', 'repro/bench/pi.cpp', ns), d, c04, dec)
            b = _pi(h, programa('fs_l1', 'repro/bench/pi.cpp', ns), d, cks, dec)
            h.fila('pi %d: digitos de prefijos iguales a los de 2004' % d, 'iguales', 'iguales' if a == b else 'distintos')
        return f
    cifra('PI-2008-%d' % _d, 'docs/history/es/EXP-SIMULADOR-RAPIDO.md §3 (el programa de 2008, medido)',
          _nivel)(_pi2008(_d, _ns, _c04, _cks, _dec))

@cifra('FASTSIM-FUZZ', 'docs/history/es/EXP-SIMULADOR-RAPIDO.md §2.2 (instruccion por instruccion, contra f_MAP)')
def _(h, completo):
    out, _, codigo = corre(programa('fs', 'tools/conformance/fuzz.cpp', 13), 200000, 1)
    m = re.search(r'(\d+) diferencias', out)
    h.fila('200.000 instrucciones al azar, semilla 1: diferencias', 0, int(m.group(1)) if m else out.strip()[:80])
    h.fila('codigo de salida', 0, codigo)

def _otro(h, clave, alg, d, ciclos, dec, iter=None, cual='prefijos, 13 saltos'):
    args = (alg, d) if iter is None else (alg, d, iter)
    out, err, _ = corre(clave, *args)
    nombre = '%s %d%s, %s' % (alg, d, '' if iter is None else ' (%d it.)' % iter, cual)
    h.fila(nombre + ': clock_1', ciclos, lee_clock(err))
    n, digitos = decimales(out)
    h.fila(nombre + ': decimales correctos', dec, n)
    return digitos

@cifra('PI-OTROS', 'docs/history/es/EXP-PI-BORWEIN-CHUDNOVSKY.md §2')
def _(h, completo):
    ks, v04 = programa('l1', 'bench/pi_otros.cpp', 13), programa('conf', 'bench/pi_otros.cpp', 13)
    for alg, d, c, dec in (('borwein', 10, 406182, 33), ('borwein', 20, 864975, 40), ('borwein', 40, 2602409, 148),
                           ('chudnovsky', 10, 121477, 13), ('chudnovsky', 20, 400770, 27),
                           ('chudnovsky', 40, 1459882, 55)):
        _otro(h, ks, alg, d, c, dec)
    _otro(h, ks, 'chudnovsky', 20, 545361, 41, 3)          # ~40 correctos con el ancho de 256 bits
    _otro(h, ks, 'chudnovsky', 40, 2070396, 84, 6)         # ~83 correctos con el ancho de 512 bits
    for alg, c04, cks, dec in (('borwein', 4073863, 2602409, 148), ('chudnovsky', 2459978, 1459882, 55)):
        a = _otro(h, v04, alg, 40, c04, dec, cual='2004, 13 saltos')
        b = decimales(corre(ks, alg, 40)[0])[1]
        h.fila('%s 40: digitos de prefijos iguales a los de 2004' % alg, 'iguales', 'iguales' if a == b else 'distintos')
    for alg, c, dec in (('borwein', 2720244, 148), ('chudnovsky', 1539287, 55)):
        _otro(h, programa('l1', 'bench/pi_otros.cpp', 10), alg, 40, c, dec, cual='prefijos, escalera real')

@cifra('PI-OTROS-GRANDE', 'docs/history/es/EXP-PI-BORWEIN-CHUDNOVSKY.md §2 (80 y 160 decimales)', 'completo')
def _(h, completo):
    ks = programa('l1', 'bench/pi_otros.cpp', 13)
    for alg, d, c, dec in (('borwein', 80, 5533892, 170), ('chudnovsky', 80, 4385898, 84),
                           ('borwein', 160, 11738386, 170), ('chudnovsky', 160, 17473194, 169)):
        _otro(h, ks, alg, d, c, dec)

# ---------------------------------------------------------------------------
# 8. division corta
# ---------------------------------------------------------------------------
@cifra('DIV-CORTA-PROTO', 'docs/history/es/EXP-DIVISION-CORTA.md §2.1 (prototipo suelto: 15 log2 W + 51 por bit)')
def _(h, completo):
    out, _, codigo = corre(programa('conf', 'tools/short_division/div_corta.cpp', 13),
                           512, 2, 512, 6, 64, 14, 512, 14, 512, 30, 512, 62)
    med = {}
    for l in out.splitlines():
        p = l.split()
        if len(p) == 6 and p[0].isdigit():
            med[(int(p[0]), int(p[1]))] = (int(p[3]), p[5])
    for n, d, w in ((512, 2, 4), (512, 6, 8), (64, 14, 16), (512, 14, 16), (512, 30, 32), (512, 62, 64)):
        h.fila('n %d, divisor de %d bits: ciclos y verificacion' % (n, d),
               (n * (15 * (w.bit_length() - 1) + 51), 'ok'), med.get((n, d)))

@cifra('DIV-CORTA', 'docs/history/es/EXP-DIVISION-CORTA.md §2.2 (en la libreria, contra la de 2004)')
def _(h, completo):
    for bits, c04, cc in ((256, 137973, 36509), (512, 329987, 65238)):
        args = (14, 64, 12 if completo else 8, bits)
        a = lee_pares7(corre(programa('conf', 'bench/division_corta.cpp', 13), *args)[0])
        b = lee_pares7(corre(programa('l1', 'bench/division_corta.cpp', 13), *args)[0])
        h.fila('%d bits: ciclos (2004, corta)' % bits, (c04, cc),
               (a[0][5], b[0][5]) if a and b and len({x[5] for x in a}) == 1 and len({x[5] for x in b}) == 1 else 'dependen del dato')
        h.fila('%d bits: divisiones' % bits, args[2], min(len(a), len(b)))
        h.fila('%d bits: valor completo distinto del de 2004' % bits, 0, sum(1 for x, y in zip(a, b) if x[6] != y[6]))

def lee_pares7(out):
    """division_corta: 'bits caso a b resultado ciclos digitos'"""
    return [l.split()[:5] + [int(l.split()[5]), l.split()[6]] for l in out.splitlines() if len(l.split()) == 7]

@cifra('PI-CORTA', 'docs/history/es/EXP-DIVISION-CORTA.md §2.3 (Chudnovsky con division corta)')
def _(h, completo):
    ks = programa('l1', 'bench/pi_otros.cpp', 13)
    for d, it, c, dec in ((20, 3, 408222, 41), (40, 0, 1006240, 55), (40, 6, 1398552, 84)):
        out, err, _ = corre(ks, 'chudnovsky', d, it, 'corta')
        nombre = 'chudnovsky %d (%s), division corta' % (d, '%d terminos' % it if it else 'regla')
        h.fila(nombre + ': clock_1', c, lee_clock(err))
        n, dig = decimales(out)
        h.fila(nombre + ': decimales correctos', dec, n)
        normal = decimales(corre(ks, 'chudnovsky', d, it)[0])[1]
        h.fila(nombre + ': digitos iguales a los de la division completa', 'iguales', 'iguales' if dig == normal else 'distintos')

@cifra('PI-CORTA-GRANDE', 'docs/history/es/EXP-DIVISION-CORTA.md §2.3 (80 y 160 decimales)', 'completo')
def _(h, completo):
    ks = programa('l1', 'bench/pi_otros.cpp', 13)
    for d, c, dec in ((80, 2838792, 84), (160, 10621248, 169)):
        out, err, _ = corre(ks, 'chudnovsky', d, 0, 'corta')
        h.fila('chudnovsky %d, division corta: clock_1' % d, c, lee_clock(err))
        h.fila('chudnovsky %d, division corta: decimales correctos' % d, dec, decimales(out)[0])

# ---------------------------------------------------------------------------
# 9. el perfil vigente (prefijos+csa+srt+raiz desde el 9-nov-2026; antes prefijos+csa): las cifras de
#    REPORT.md y es/INFORME.md que no estan en los grupos de los experimentos (docs/history/es/PERFILES.md)
# ---------------------------------------------------------------------------
VIG = 'fs_l1raiz'

def _vig(h, prog, ns, args, ciclos, dec, nombre):
    out, err, _ = corre(programa(VIG, prog, ns), *args)
    h.fila(nombre + ': clock_1', ciclos, lee_clock(err))
    if dec is not None: h.fila(nombre + ': decimales correctos', dec, decimales(out)[0])

@cifra('VIGENTE', 'REPORT.md / es/INFORME.md §1, §6.3, §7, §8.2 (perfil vigente prefijos+csa+srt+raiz)')
def _(h, completo):
    _vig(h, 'bench/pi_gl.cpp', 10, (40,), 1338692, 83, 'gauss-legendre 40, escalera real')
    _vig(h, 'repro/bench/pi.cpp', 10, (40,), 19509147, 74, 'radicales 40, escalera real')
    _vig(h, 'bench/pi_gl.cpp', 13, (20,), 304837, 40, 'gauss-legendre 20')
    _vig(h, 'bench/pi_gl.cpp', 13, (40,), 709995, 83, 'gauss-legendre 40')
    _vig(h, 'bench/pi_otros.cpp', 13, ('borwein', 20), 456705, 40, 'borwein 20')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 20, 3), 318833, 41, 'chudnovsky 20 (3 it.)')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 40, 6), 1131201, 84, 'chudnovsky 40 (6 it.)')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 20, 3, 'corta'), 272606, 41, 'chudnovsky 20 (3 it.), corta')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 40, 6, 'corta'), 898107, 84, 'chudnovsky 40 (6 it.), corta')
    _vig(h, 'repro/bench/pi.cpp', 13, (80,), 31978077, 151, 'radicales (2008) 80')
    f = lee_pares(corre(programa(VIG, 'bench/flotante_ks.cpp', 13), 'mult', 4, 16, 256)[0])
    h.fila('mult flotante, mantisa 256, exponente 16: ciclos', 29134,
           int(f[0][6]) if f and len({x[6] for x in f}) == 1 else 'dependen del dato')
    out, _, _ = corre(programa(VIG, 'tools/cost/sweep_ops.cpp', 10), 1024)
    h.fila('mult 1024, escalera real (vuelve a la de prefijos)', 95934, lee_ops(out)[0].get(('mult', 1024)))

@cifra('VIGENTE-GRANDE', 'REPORT.md / es/INFORME.md §7.2, §7.3 (perfil vigente, 80 a 320 decimales)', 'completo')
def _(h, completo):
    for d, ns, c in ((80, 13, 1427297), (160, 13, 3312446), (320, 14, 7587299)):
        _vig(h, 'bench/pi_gl.cpp', ns, (d,), c, {80: 83, 160: 170, 320: 344}[d], 'gauss-legendre %d' % d)
    _vig(h, 'bench/pi_otros.cpp', 13, ('borwein', 160), 5251548, 170, 'borwein 160')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 160), 8661889, 169, 'chudnovsky 160')
    _vig(h, 'bench/pi_otros.cpp', 13, ('chudnovsky', 160, 0, 'corta'), 6455251, 169, 'chudnovsky 160, corta')
    _vig(h, 'repro/bench/pi.cpp', 13, (160,), 129060385, 305, 'radicales (2008) 160')
    _vig(h, 'repro/bench/pi.cpp', 14, (320,), 522559251, 614, 'radicales (2008) 320')

# ---------------------------------------------------------------------------
# 10. demanda y costo (tools/demanda/, EXP-DEMANDA-Y-COSTO.md): los ciclos de pi en
#     cada perfil, PREDICHOS desde la demanda medida con el de 2004
# ---------------------------------------------------------------------------
_spec_dm = importlib.util.spec_from_file_location('demanda', os.path.join(ROOT, 'tools', 'demanda', 'demanda.py'))
_dem = importlib.util.module_from_spec(_spec_dm); _spec_dm.loader.exec_module(_dem)

# (programa, argumentos, saltos): {perfil: ciclos que citan los documentos}
DEMANDA = {
    ('bench/pi_gl.cpp', (40,), 13): {'2004': 2293710, 'prefijos': 1511210, 'prefijos+csa': 1273632},
    ('bench/pi_gl.cpp', (40,), 10): {'2004': 2309618, 'prefijos': 1576270, 'prefijos+csa': 1338692},
    ('bench/pi_otros.cpp', ('chudnovsky', 40, 6, 'corta'), 13): {'prefijos': 1398552, 'prefijos+csa': 1052984},
}
DEMANDA_GRANDE = {
    ('bench/pi_gl.cpp', (160,), 13): {'2004': 13713100, 'prefijos': 7844821, 'prefijos+csa': 6555975},
    ('bench/pi_otros.cpp', ('borwein', 160), 13): {'2004': 21449451, 'prefijos': 11738386, 'prefijos+csa': 9656404},
    ('bench/pi_otros.cpp', ('chudnovsky', 160), 13): {'2004': 34565016, 'prefijos': 17473194, 'prefijos+csa': 14102366},
    ('bench/pi_otros.cpp', ('chudnovsky', 160, 0, 'corta'), 13): {'prefijos': 10621248, 'prefijos+csa': 7250420},
}

# el perfil prefijos+csa+srt (EXP-DIVISION-SRT-LIBRERIA.md §5): sin volver a medir la demanda
DEMANDA_SRT = {
    ('bench/pi_gl.cpp', (40,), 13): {'2004': 2293710, 'prefijos+csa': 1273632, 'prefijos+csa+srt': 1200507},
    ('bench/pi_otros.cpp', ('borwein', 20), 13): {'2004': 1250895, 'prefijos+csa': 725507, 'prefijos+csa+srt': 634595},
    ('bench/pi_otros.cpp', ('chudnovsky', 20, 3), 13): {'2004': 838213, 'prefijos+csa': 475627, 'prefijos+csa+srt': 354411},
}

# el perfil prefijos+csa+srt+raiz (EXP-RAIZ-SRT-LIBRERIA.md §5)
DEMANDA_RAIZ = {k: dict(v, **{'prefijos+csa+srt+raiz': c}) for (k, v), c in
                zip(DEMANDA_SRT.items(), (709995, 456705, 318833))}

def _demanda(h, casos):
    for (fuente, args, saltos), esp in casos.items():
        perfiles = tuple(esp)
        _, _, res = _dem.caso(fuente, args, saltos, perfiles[0], perfiles, verboso=False)
        nombre = '%s %s, %d saltos' % (os.path.basename(fuente).replace('.cpp', ''), ' '.join(map(str, args)), saltos)
        for p, pred, med, igual in res:
            h.fila('%s, %s: predicho desde %s' % (nombre, p, perfiles[0]), esp[p], pred)
            h.fila('%s, %s: medido, y la demanda' % (nombre, p), (esp[p], 'igual'), (med, 'igual' if igual else 'distinta'))

@cifra('DEMANDA', 'docs/history/es/EXP-DEMANDA-Y-COSTO.md §3 (prediccion de los ciclos de pi por perfil); fe de erratas del 1-dic-2026')
def _(h, completo):
    _demanda(h, DEMANDA)

@cifra('DEMANDA-GRANDE', 'docs/history/es/EXP-DEMANDA-Y-COSTO.md §3 (160 decimales); fe de erratas del 1-dic-2026', 'completo')
def _(h, completo):
    _demanda(h, DEMANDA_GRANDE)

# ---------------------------------------------------------------------------
# principal
# ---------------------------------------------------------------------------
def fmt(v):
    if isinstance(v, int): return '{:,}'.format(v).replace(',', '.')
    if isinstance(v, tuple): return ' / '.join(fmt(x) for x in v)
    if isinstance(v, list): return ' '.join(fmt(x) for x in v)
    return str(v)

def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[2])
    ap.add_argument('--nivel', choices=('rapido', 'completo'), default='rapido')
    ap.add_argument('--solo', default='', help='expresion regular sobre el id de la cifra')
    ap.add_argument('-j', type=int, default=os.cpu_count() or 2)
    ap.add_argument('--informe', help='escribe la tabla completa en Markdown')
    ap.add_argument('--lista', action='store_true', help='lista las cifras y sale')
    ap.add_argument('--simulador', choices=('original', 'rapido'), default='original',
                    help='rapido: tools/fastsim/ en lugar de f_MAP (tools/conformance/)')
    ap.add_argument('--l1', choices=tuple(L1_OTRO_DE), default='prefijos',
                    help='perfil de src/l1/ para los constructores l1 y fs_l1 (PERFILES.md); las que cambian '
                         'son las que dependen de ella')
    a = ap.parse_args()
    completo = a.nivel == 'completo'
    sel = [c for c in CIFRAS if re.search(a.solo, c[0]) and (completo or c[2] == 'rapido')]
    if a.lista:
        for ident, doc, nivel, _ in CIFRAS: print('%-16s %-9s %s' % (ident, nivel, doc))
        return 0
    global SIMULADOR, WORK, BIN, L1_OTRO
    SIMULADOR = a.simulador
    L1_OTRO = L1_OTRO_DE[a.l1]
    if SIMULADOR == 'rapido':
        WORK = os.path.join(ROOT, '.reproduce', 'rapido'); BIN = os.path.join(WORK, 'bin')
    os.makedirs(BIN, exist_ok=True)
    t0 = time.time()
    hojas = {}
    def una(c):
        ident, doc, nivel, f = c
        h = Hoja(ident, doc); t = time.time()
        try: f(h, completo)
        except Exception as e: h.fila('error', 'sin error', str(e).splitlines()[0][:200])
        malas = sum(not ok for *_, ok in h.filas)
        print('  %-16s %3d cifras  %s  %5.0f s' % (ident, len(h.filas), 'ok' if not malas else '%d DIFIEREN' % malas,
                                                 time.time() - t), file=sys.stderr, flush=True)
        return h
    print('reproduciendo %d grupos de cifras (nivel %s, %d en paralelo)' % (len(sel), a.nivel, a.j), file=sys.stderr)
    with cf.ThreadPoolExecutor(a.j) as ex:
        for h in ex.map(una, sel): hojas[h.ident] = h
    total = sum(len(h.filas) for h in hojas.values())
    malas = [(h, f) for h in hojas.values() for f in h.filas if not f[3]]
    for h in hojas.values():
        print('\n%s — %s' % (h.ident, h.doc))
        for etiqueta, esp, med, ok in h.filas:
            print('  %s %-58s %18s %18s' % ('  ' if ok else '✘ ', etiqueta[:58], fmt(esp), fmt(med)))
    print('\n%d cifras en %d grupos, %d distintas de lo que dicen los documentos (%.0f s)'
          % (total, len(hojas), len(malas), time.time() - t0))
    for h, (etiqueta, esp, med, _) in malas:
        print('  ✘ %s: %s — el documento dice %s, medido %s' % (h.ident, etiqueta, fmt(esp), fmt(med)))
    if a.informe:
        with open(a.informe, 'w') as f:
            f.write('# Cifras reproducidas\n\n`python3 tools/reproduce/cifras.py --nivel %s`: %d cifras, '
                    '%d distintas.\n' % (a.nivel, total, len(malas)))
            for h in hojas.values():
                f.write('\n## %s\n\n%s\n\n| cifra | documento | medido | |\n|---|---:|---:|---|\n' % (h.ident, h.doc))
                for etiqueta, esp, med, ok in h.filas:
                    f.write('| %s | %s | %s | %s |\n' % (etiqueta, fmt(esp), fmt(med), '✅' if ok else '❌'))
    return 1 if malas else 0

if __name__ == '__main__':
    sys.exit(main())
