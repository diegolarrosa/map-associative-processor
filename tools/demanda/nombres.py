"""direcciones relativas a f_MAP (tools/demanda/ganchos.c) -> nombres de funcion, con nm"""
import subprocess
def tabla(binario):
    nm, f0 = {}, None
    for l in subprocess.run(['nm', binario], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) != 3 or p[1] not in 'tTwW': continue
        a = int(p[0], 16); nombre = p[2].split('.')[0]
        nm.setdefault(a, nombre)
        if p[2] == 'f_MAP': f0 = a
    return lambda rel: nm.get(f0 + rel, hex(f0 + rel))
