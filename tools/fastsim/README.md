# fastsim — el simulador de la celda, sobre vectores de bits

Carril evolutivo. Reemplaza, en la copia de las fuentes que arma el build, las seis funciones de
`archive/MAP` que tocan las celdas: `f_MAP` (cada instrucción), `MAP_salida` (la salida asociativa),
`lee_MAP` y `escribe_MAP` (leer y escribir una celda), y `lee_registro_MAP` y `escribe_registro_MAP` (el
registro `q`). El resto de la librería, el microcódigo y la aritmética no cambian. `archive/` no se toca.

```bash
NSALTOS=13      bash tools/fastsim/build.sh prog.cpp /tmp/prog       # librería de 2004
NSALTOS=13 L1=1 bash tools/fastsim/build.sh prog.cpp /tmp/prog       # con src/l1/
OPT=-O2 ...                                                          # optimización del compilador
```

Mismas variables que `tools/anomaly1024/build_conf.sh` (`NSALTOS`, `SALTOS`, `NBITS`, y ahora `OPT`).

## Cómo está hecho

- **Cada columna de la celda y el registro `q` son un vector de bits** sobre todas las celdas, 64 por palabra
  de máquina. Una búsqueda es un AND de comparaciones de columnas; una escritura, dos operaciones lógicas por
  columna de la máscara.
- **La selección por patrón** (`(DATO|DIR) == (DATO|i)`, desde `base + DIR`, de a `incremento_minimo`) se
  recorre **una vez por patrón** con el mismo lazo que `f_MAP` y queda como máscara en un caché, indexado
  por el patrón sin normalizar y el bloque.
- **La cascada.** `f_MAP` recorre las celdas en orden creciente. Si la celda lee `i + s`, la fuente todavía no
  se procesó: el resultado es un desplazamiento del `q` anterior. Si lee `i − s` y la fuente también está
  seleccionada, ya se procesó en esta misma instrucción, y el resultado **encadena**: `q(i)` es el AND de las
  coincidencias a lo largo de `i, i − s, i − 2s, …` hasta la primera celda cuya fuente no está seleccionada.
  Ese caso se calcula con saltos de puntero, en `log₂` del largo de la cadena pasos.
- Una fuente fuera del bloque da `q = 0`, como en `f_MAP`. Los contadores (`clock_1`, `clock_2`, `clock_5`,
  `clock_6`) avanzan en los mismos puntos.

## Lo que no cubre

Los programas que escriben las celdas directamente (`map_g.p[...]`), como los prototipos
`tools/kogge_stone/ks_suma.cpp` y `tools/short_division/div_corta.cpp`, no pasan por las funciones de acceso:
con el simulador rápido no verían sus datos. Se compilan con el original (en `tools/reproduce/cifras.py`, la
lista `TOCA_CELDAS`, y algunos programas de experimentos).

**Aviso** (desde el 1-dic-2026): `map_g.p` se crea en cero y el rápido no la usa. Si deja de estar en cero, el
programa la escribió por fuera, y el rápido imprime una vez en stderr
`fastsim: AVISO: el programa escribio la celda … directamente (map_g.p)`. Se revisa en la primera instrucción y
cada 4.096. `tools/conformance/fuzz.cpp`, que usa `map_g.p` a propósito para correr el `f_MAP` de 2004 al lado,
lo apaga con `fs_sin_aviso_memoria = 1`. Una lectura directa sin escritura no se detecta.

## Conformidad

`tools/conformance/`: todas las cifras del proyecto con los dos simuladores, y la salida cruda de cada corrida
comparada byte por byte. Resultados en `docs/history/es/EXP-SIMULADOR-RAPIDO.md`.
