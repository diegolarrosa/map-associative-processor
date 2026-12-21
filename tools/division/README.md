# division — división y raíz SRT con el resto en carry-save, con las instrucciones de 2002

Carril evolutivo. `srt_div.cpp` divide `x / d` (fracciones de `n` bits, `d` en `[1/2, 1)`, `0 ≤ x < d`) muchas
palabras a la vez, con un cociente exacto `⌊x·2ⁿ/d⌋`. Cada paso elige el dígito `q ∈ {−1, 0, 1}` mirando 4 bits
altos de cada mitad del resto y actualiza el resto en carry-save, sin propagar acarreos. Solo usa búsqueda,
escritura donde la marca está en uno y búsqueda o escritura con cascada. Ocho columnas, profundidad de cadena 1.

Costo exacto `2·n·L + 64·n + 13·L + 53` ciclos, `L = log₂(bits)`. Verifica contra el anfitrión y sale con 1 si
alguna división falla. En la librería: `src/l1/mapk_div_srt.c`, perfil `prefijos+csa+srt`
(`docs/history/es/EXP-DIVISION-SRT-LIBRERIA.md`); la raíz, `src/l1/mapk_raiz_srt.c`, perfil `prefijos+csa+srt+raiz`
(`docs/history/es/EXP-RAIZ-SRT-LIBRERIA.md`).

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_div.cpp /tmp/sd
/tmp/sd 4 8 16 32 64 128 256 512 1024 2048
SRT_PALABRAS=512 SRT_SEMILLA=3 /tmp/sd 64      # más casos, otra semilla
SRT_DEBUG=1 /tmp/sd 4                          # el resto paso a paso, primera palabra
```

`srt_raiz.cpp` hace la raíz cuadrada con la misma recurrencia (`x ∈ [1/4, 1)`, resultado `⌊√x·2ⁿ⌋`): el resto a
la mitad, la raíz parcial como divisor y conversión al vuelo, sin restas. `2·n·L + 82·n + 7·L + 34` ciclos. Mismas
variables (`SRT_PALABRAS`, `SRT_SEMILLA`).

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_raiz.cpp /tmp/sr
/tmp/sr 4 8 16 32 64 128 256 512 1024 2048
```

Los dos escriben las celdas directamente para cargar los operandos, así que corre con el simulador de 2004. Compilado con
`tools/site_trace/build_sitio.sh` vuelca la traza por instrucción (`SITEOUT=prefijo`).

Resultados y lo que no dice (signo, normalización, integración a la librería): `docs/history/es/EXP-DIVISION-SRT.md`.
