#!/usr/bin/env python3
"""tools/dates/manifiesto.py — CARRIL EVOLUTIVO

Manifiesto de fechas de archive/: por cada archivo, las fechas que traen los
ZIP en que se recupero del disco externo, y las fechas internas de los
documentos de Office. Git no guarda fechas de archivo; este manifiesto si, y
queda atado al contenido por el SHA-256 de cada archivo y de cada ZIP.

  python3 -I tools/dates/manifiesto.py MAP.zip PFSV.zip sis_con_obj.zip \\
      > docs/history/archive-fechas.tsv

Los ZIP se leen en memoria: no se extrae ni se ejecuta nada. Cada entrada se
empareja con su archivo de archive/ por SHA-256 (docs/history/archive-sha256.txt)
y por ruta; el resumen va a stderr y sale con 1 si algun archivo de archive/
no aparece en los ZIP con el mismo contenido.

Columnas:
  ruta              la de archive/
  bytes
  sha256_ok         el contenido del ZIP es identico al de archive/
  modificado_utc    ultima modificacion, del campo NTFS del ZIP (UTC)
  creado_utc        creacion en el sistema de archivos, del campo NTFS (UTC).
                    Windows la renueva al copiar: puede ser posterior a la
                    modificacion y entonces fecha la copia, no la escritura
  dos_local         la fecha DOS del ZIP (hora local del equipo, 2 s)
  doc_creado        fechas guardadas DENTRO del documento (Office 97-2003,
  doc_guardado      propiedades de resumen); viajan con el contenido
  zip               de que ZIP sale

Las fechas internas de los documentos se leen con olefile si esta instalado;
si no, esas dos columnas quedan vacias.
"""
import datetime, hashlib, io, os, sys, zipfile

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
EPOCA_NTFS = datetime.datetime(1601, 1, 1, tzinfo=datetime.timezone.utc)

def ntfs(extra):
    """(modificado, creado) del campo extra 0x000a, o (None, None)"""
    k = 0
    while k + 4 <= len(extra):
        tipo = int.from_bytes(extra[k:k + 2], 'little'); tam = int.from_bytes(extra[k + 2:k + 4], 'little')
        cuerpo = extra[k + 4:k + 4 + tam]
        if tipo == 0x000a:
            j = 4                                   # 4 bytes reservados
            while j + 4 <= len(cuerpo):
                t = int.from_bytes(cuerpo[j:j + 2], 'little'); s = int.from_bytes(cuerpo[j + 2:j + 4], 'little')
                if t == 1 and s >= 24:
                    m, a, c = (int.from_bytes(cuerpo[j + 4 + 8 * i:j + 12 + 8 * i], 'little') for i in range(3))
                    f = lambda x: EPOCA_NTFS + datetime.timedelta(microseconds=x // 10)
                    return f(m), f(c)
                j += 4 + s
        k += 4 + tam
    return None, None

def nombre(info):
    """la ruta tal como la escribio Windows: campo Unicode 0x7075 si esta,
    si no los bytes originales en la pagina de codigos OEM (cp850)"""
    e, k = info.extra, 0
    while k + 4 <= len(e):
        tipo = int.from_bytes(e[k:k + 2], 'little'); tam = int.from_bytes(e[k + 2:k + 4], 'little')
        if tipo == 0x7075: return e[k + 9:k + 4 + tam].decode('utf-8')
        k += 4 + tam
    if info.flag_bits & 0x800: return info.filename
    return info.filename.encode('cp437').decode('cp850')

def fechas_doc(datos):
    try:
        import olefile
    except ImportError:
        return '', ''
    try:
        if not olefile.isOleFile(io.BytesIO(datos)): return '', ''
        m = olefile.OleFileIO(io.BytesIO(datos)).get_metadata()
        f = lambda d: d.strftime('%Y-%m-%d %H:%M') if d else ''
        return f(m.create_time), f(m.last_saved_time)
    except Exception:
        return '', ''

def iso(d):
    return d.strftime('%Y-%m-%d %H:%M:%S') if d else ''

def main(zips):
    esperado = {}                                    # ruta -> sha256, de archive-sha256.txt
    for l in open(os.path.join(ROOT, 'docs', 'history', 'archive-sha256.txt'), encoding='utf-8'):
        h, ruta = l.rstrip('\n').split('  ', 1)
        esperado[ruta[2:] if ruta.startswith('./') else ruta] = h
    filas, vistos, distintos = [], set(), []
    print('# Manifiesto de fechas de archive/ — tools/dates/manifiesto.py')
    for z in zips:
        h = hashlib.sha256(open(z, 'rb').read()).hexdigest()
        print('# zip %s  sha256 %s' % (os.path.basename(z).split('-', 1)[-1], h))
    for z in zips:
        zf, corto = zipfile.ZipFile(z), os.path.basename(z).split('-', 1)[-1]
        for info in zf.infolist():
            if info.is_dir(): continue
            ruta = nombre(info)
            datos = zf.read(info)
            h = hashlib.sha256(datos).hexdigest()
            ok = esperado.get(ruta) == h
            if ruta in esperado:
                vistos.add(ruta)
                if not ok: distintos.append(ruta)
            mod, cre = ntfs(info.extra)
            dc, dg = fechas_doc(datos) if ruta.lower().endswith(('.doc', '.xls', '.ppt')) else ('', '')
            filas.append((ruta, len(datos), 'si' if ok else ('NO' if ruta in esperado else 'no esta en archive/'),
                          iso(mod), iso(cre), '%04d-%02d-%02d %02d:%02d:%02d' % info.date_time, dc, dg, corto))
    print('\t'.join(('ruta', 'bytes', 'sha256_ok', 'modificado_utc', 'creado_utc', 'dos_local',
                     'doc_creado', 'doc_guardado', 'zip')))
    for f in sorted(filas):
        print('\t'.join(str(x) for x in f))
    faltan = sorted(r for r in esperado if r not in vistos and r != 'PROCEDENCIA.md')
    print('%d entradas en %d ZIP; %d de %d archivos de archive/ con el mismo contenido; '
          'faltan %d; contenido distinto %d; fuera de archive/ %d'
          % (len(filas), len(zips), len(vistos) - len(distintos), len(esperado) - 1, len(faltan), len(distintos),
             sum(1 for f in filas if f[2] == 'no esta en archive/')), file=sys.stderr)
    for r in faltan[:20]: print('  falta en los ZIP: ' + r, file=sys.stderr)
    for r in distintos[:20]: print('  contenido distinto: ' + r, file=sys.stderr)
    return 1 if (faltan or distintos) else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
