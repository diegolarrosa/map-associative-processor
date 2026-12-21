# Simulador rápido: las mismas cuentas, decenas de veces antes, y el programa de 2008 medido a 320 decimales

**Capa de evidencia — experimento cerrado.** 23 de octubre de 2026
**Perfiles:** `2004`, `prefijos`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/fastsim/` (el simulador), `tools/conformance/` (la conformidad: `fuzz.cpp`, `compara.py`)
· **Reproducción:** `tools/reproduce/cifras.py --simulador rapido`, grupos `PI-2008-*` y `FASTSIM-FUZZ`
**Sigue a:** `EXP-PI-GAUSS-LEGENDRE.md` §6, donde el programa de 2008 a 80, 160 y 320 decimales quedó estimado
porque con el simulador de 2004 tardaba de horas a días

---

## 0. El resultado, en cinco líneas

1. **Un segundo simulador de la celda de 2002, sobre vectores de bits** (64 celdas por palabra de máquina),
   reemplaza las seis funciones de `archive/MAP` que tocan las celdas. El resto (librería, microcódigo,
   aritmética) es el mismo código.
2. **Da exactamente lo mismo que el de 2004**: las 480 cifras del nivel rápido de `cifras.py` que dependen del simulador y la salida
   cruda de sus 121 corridas, byte por byte; el nivel completo, 615 cifras y 150 corridas (§2.3); y 23
   millones de instrucciones al azar comparadas celda por celda después de cada una, sobre bloques de hasta
   16.384 celdas, con 0 diferencias. El comparador detecta las cuatro fallas que se le
   inyectaron a propósito.
3. **De 23 a 37 veces más rápido** que el de 2004 tal como lo compila la reproducción (sin optimización), y de
   8 a 13 veces a igual optimización (§4): π por Gauss–Legendre a 320 decimales pasa de ~16 minutos a 30
   segundos.
4. **El programa de 2008, medido por primera vez a 80, 160 y 320 decimales** (§3): 131,1 M, 597,9 M y 2.708 M
   ciclos con la aritmética de 2004; 79,3 M, 338,4 M y 1.440 M con prefijos. **Las estimaciones de
   `EXP-PI-GAUSS-LEGENDRE.md` §6 se confirman** (131 M, 597 M, 2.706 M; 79 M, 338 M, 1.439 M), y también los
   decimales correctos (~150, ~300: medidos 151, 305 y 614). A 320 decimales el contador de 2004 da la vuelta (§3.1).
5. **No cambia ninguna cifra medida.** Cambia qué se puede correr: lo que antes se estimaba ahora se mide.

---

## 1. Cómo está hecho

`f_MAP` recorre, en cada instrucción, todas las celdas del bloque que el patrón selecciona, una por una. El
costo de simular una instrucción crece con el ancho del bloque, y los programas grandes hacen muchas
instrucciones sobre bloques grandes: π a 320 decimales son 18,8 M instrucciones sobre bloques de miles de
celdas.

`tools/fastsim/fastsim.c` guarda **cada columna de la celda (cada bit) y el registro `q` como un vector de
bits** sobre toda la memoria. Entonces:

- **La selección por patrón** (`(DATO|DIR) == (DATO|i)`, desde `base + DIR`, de a `incremento_minimo`) se
  recorre una vez por patrón, con el mismo lazo que `f_MAP`, y queda en un caché como máscara de bits. La
  clave es el patrón sin normalizar y el bloque (inicio, fin y largo de palabra, porque la normalización
  depende del largo de palabra). Los programas repiten pocos patrones: el caché acierta casi siempre.
- **Una búsqueda** es, por palabra de máquina, el AND de `columna XOR dato` sobre las columnas de la
  máscara: 64 celdas por operación.
- **Una escritura** donde `q = 1` son dos operaciones lógicas por columna.
- **La cascada.** `f_MAP` recorre las celdas en orden creciente y escribe `q` en el lugar. Si la celda lee la
  de `i + s`, esa todavía no se procesó en esta instrucción: el resultado es el `q` anterior desplazado `s`
  bits. Si lee la de `i − s` y esa también está seleccionada, ya se procesó en esta misma instrucción, y el
  resultado **encadena**: `q(i)` es el AND de las coincidencias a lo largo de `i, i − s, i − 2s, …` hasta la
  primera celda cuya fuente no está seleccionada, y el `q` anterior de esa fuente. Se calcula con saltos de
  puntero (duplicando la distancia), en `log₂` del largo de la cadena pasos. `f_MAP` lo permite, así que el
  simulador rápido lo reproduce.
- **Una fuente fuera del bloque da `q = 0`**, como en `f_MAP`.
- **Los contadores** (`clock_1` por instrucción, `clock_2` por salida asociativa, `clock_5` y `clock_6` por
  lectura y escritura de celda) avanzan en los mismos puntos.

`tools/fastsim/patch.sh` renombra las seis funciones originales en la copia temporal de las fuentes
(`f_MAP` → `f_MAP_original`, etc.) y `fastsim.c` las redefine; `archive/` no se toca. Las originales quedan en
el mismo binario, con su propia memoria (`map_g.p`), y eso es lo que usa la conformidad instrucción por
instrucción (§2.2).

Las variantes `f2_MAP` y `s2_MAP` de `map2_def.c` no se reemplazan: la librería no las llama.

## 2. La conformidad

`tools/conformance/README.md` lo pedía desde el principio: un simulador rápido que da otras cuentas es otra
máquina, no una versión más rápida de la misma. Se controla de dos maneras, que se complementan.

### 2.1 Todas las cifras, con los dos simuladores

```bash
python3 tools/reproduce/cifras.py                      # f_MAP de 2004   -> .reproduce/salidas/
python3 tools/reproduce/cifras.py --simulador rapido   # tools/fastsim/  -> .reproduce/rapido/salidas/
python3 tools/conformance/compara.py
```

| | resultado |
|---|---|
| cifras del nivel rápido, con el simulador rápido | **480 de 480** iguales a los documentos |
| salida cruda de cada corrida (stdout, stderr, código de salida) | **121 corridas, 57.948 bytes: 0 distintas** |

Los grupos `PI-2008-80` y `FASTSIM-FUZZ` (7 cifras más, con las que el nivel rápido llega a 487) se sumaron
después y usan siempre el simulador rápido; se repitió todo con ellos: 487 cifras iguales con los dos modos y
124 corridas idénticas.

La salida cruda incluye los resultados, los dígitos de π, `clock_1` y `clock_2` donde el programa los
imprime, y los mensajes de error. Cubre la librería de 2004 y la de prefijos, la escalera real y las cortas,
8 y 16 bits por celda, flotante, división corta, π por los cinco caminos, y las barridas de suma y de las
cuatro operaciones hasta 2.048 bits.

Los dos prototipos que escriben las celdas directamente (`map_g.p[...]`, sin pasar por las funciones de
acceso), `tools/kogge_stone/ks_suma.cpp` y `tools/short_division/div_corta.cpp`, siguen con `f_MAP` en los
dos modos: con el simulador rápido no verían sus datos.

### 2.2 Instrucción por instrucción, al azar

`tools/conformance/fuzz.cpp` carga los mismos datos y los mismos `q` en las dos memorias, ejecuta la misma
instrucción al azar con las dos implementaciones y compara **cada celda (dato y `q`) de la memoria usada**,
el valor de retorno, el incremento de `clock_1` o `clock_2`, y `sa`/`sb` de la salida asociativa, **después
de cada instrucción**.

Al azar: el código de operación (los ocho: búsqueda y escritura, con y sin cascada, hacia arriba y hacia
abajo), el salto de la escalera, el dato, la máscara de columnas y el patrón (bits libres y fijos, una
celda, el bloque entero, patrones que salen del bloque o negativos). La mitad de los patrones sale de un
repertorio que se repite, como en los programas. Siete bloques de 16 formas (de 1 × 2 a 3 × 512 celdas,
varias del mismo tamaño con distinto largo de palabra), que se liberan y se vuelven a asignar cada 20.000
instrucciones, en otro orden.

| configuración | instrucciones | diferencias |
|---|---:|---:|
| 13 saltos, 8 bits por celda, semillas 1, 2 y 3 | 15.000.000 | **0** |
| 10 saltos (la escalera real), 16 bits por celda, semilla 4 | 5.000.000 | **0** |

**El comparador detecta fallas.** Se le inyectaron cuatro, cada una en una copia de `fastsim.c`, y las cuatro
dan una diferencia:

| falla inyectada | detectada en la instrucción |
|---|---:|
| la cascada hacia abajo no encadena | 27 |
| la lectura de la fuente ignora los bordes del bloque | 5 |
| la salida asociativa no actualiza `q` | 1 |
| el caché de patrones ignora el largo de palabra del bloque | 108.217 |

La última muestra por qué hace falta reasignar bloques: sin eso no aparecía.

### 2.3 Bloques grandes

Los bloques de §2.2 llegan a 1.536 celdas; los programas grandes usan decenas de miles. Dos controles más
(8 de noviembre de 2026):

**El fuzzer con bloques grandes** (`fuzz N semilla grande`): tres bloques a la vez, de 10 formas entre 4.096
y 16.384 celdas (palabras de 64 a 16.384 celdas), con la misma comparación celda
por celda después de cada instrucción.

| configuración | instrucciones | celdas comparadas por instrucción | diferencias |
|---|---:|---:|---:|
| 15 saltos, 8 bits por celda, semillas 2 y 3 | 2.000.000 | ~45.000 | **0** |
| 10 saltos (la escalera real), 16 bits por celda, semilla 4 | 1.000.000 | ~45.000 | **0** |

Las cuatro fallas inyectadas de §2.2 también se detectan en este modo, en las instrucciones 37, 7, 4 y 20.005.

**El nivel completo de `cifras.py` con los dos simuladores**: agrega a §2.1 la suma a 4.096, 8.192 y 16.384
bits con la escalera real, los anchos grandes de cada escalera, Gauss–Legendre a 80, 160 y 320 decimales (variables
de hasta 4.096 bits) y el programa de 2008 a 160 y 320. **615 cifras iguales a los documentos con los dos
simuladores, y la salida cruda de las 150 corridas (186.455 bytes) idéntica byte por byte**, sin ninguna
corrida de un solo lado. Con el de 2004, el nivel completo tardó 83 minutos.

## 3. El programa de 2008, medido

`repro/bench/pi.cpp` (radicales anidados, congelado) con el simulador rápido, compilado con `-O2`. Con
`f_MAP` estos tamaños llevaban de horas a días de simulación; `EXP-PI-GAUSS-LEGENDRE.md` §6 los estimaba como
`raíces × costo medido de una raíz al ancho`.

| decimales pedidos | ancho | raíces | **2004, medido** | estimado | **prefijos, medido** | estimado | decimales correctos | estimado |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 80 | 1.024 | 256 | **131.105.745** | 131 M | **79.261.451** | 79 M | **151** | ~150 |
| 160 | 2.048 | 512 | **597.899.540** | 597 M | **338.395.165** | 338 M | **305** | ~300 |
| 320 | 4.096 | 1.024 | **2.708.156.802** ¹ | 2.706 M | **1.440.239.701** | 1.439 M | **614** | — |

¹ El programa imprime `clock_1=-1586810494`: ver §3.1.

Escalera de 13 saltos a 80 y 160, de 14 a 320 (como Gauss–Legendre). **Las dos aritméticas dan los mismos
dígitos** en los tres tamaños, byte por byte. Contados con `bench/verifica_pi.py`. Las seis estimaciones,
redondeadas al millón, quedan dentro del 0,4 % de lo medido.

### 3.1 El contador de 2004 da la vuelta

`clock_1` es un `int` de 32 bits (`archive/MAP/map2_def.h`, `struct` global `map_g`), y `pi.cpp` imprime la
diferencia de dos lecturas con `%d`. Pasados 2³¹ = 2.147.483.648 ciclos, se imprime negativo: a 320
decimales con la aritmética de 2004 sale `-1586810494`, que en complemento a dos es
`-1.586.810.494 + 2³² = 2.708.156.802`. Es una sola vuelta: la estimación (2.706 M) y la corrida con prefijos
(1.440 M, sin vuelta) lo acotan muy por debajo de 2³² = 4.295 M. `cifras.py` lee el contador módulo 2³².

No se corrige: está en `archive/`. Cualquier programa de más de 2³¹ instrucciones tiene que leerlo así, o
agregar un contador de 64 bits fuera del archivo.

**Contra Gauss–Legendre, ahora con los dos lados medidos:**

| | decimales correctos | ciclos (prefijos) | |
|---|---:|---:|---:|
| 2008 a 80 decimales | 151 | 79,3 M | |
| Gauss–Legendre a 160 | 170 | 7,84 M | **10,1× menos**, y más dígitos |
| 2008 a 160 decimales | 305 | 338,4 M | |
| Gauss–Legendre a 320 | 344 | 18,8 M | **18,0× menos**, y más dígitos |

Con la aritmética de 2004 en los dos lados: 131,1 M contra 13,7 M (9,6×) y 597,9 M contra 34,9 M (17,1×).
`EXP-PI-GAUSS-LEGENDRE.md` comparaba el de 2008 con la aritmética de 2004 contra Gauss–Legendre con prefijos
(17× y 32×); acá cada aritmética se compara con la misma. A los mismos decimales pedidos (80, 160, 320),
Gauss–Legendre hace 24,9×, 43,6× y 77,5× menos instrucciones con la aritmética de 2004, y 24,7×, 43,1× y
76,7× con prefijos. La brecha casi se duplica cada vez que se duplican los dígitos, como se había estimado.

## 4. Velocidad

Tiempo de pared en este contenedor, un núcleo, la máquina sin otra carga. 13 saltos. `clock_1` es el mismo
en las cuatro columnas.

| programa | `clock_1` | `f_MAP`, `-O0` | `f_MAP`, `-O2` | rápido, `-O0` | **rápido, `-O2`** | contra `-O0` | a igual `-O2` |
|---|---:|---:|---:|---:|---:|---:|---:|
| 2008, π a 40, aritmética de 2004 | 28.557.877 | 65,9 s | 21,8 s | 6,6 s | **2,85 s** | 23× | 7,7× |
| Gauss–Legendre a 40, prefijos | 1.511.210 | 13,7 s | 4,8 s | 0,92 s | **0,38 s** | 36× | 12,7× |
| Gauss–Legendre a 160, prefijos | 7.844.821 | 244 s | 87 s | 14,4 s | **6,5 s** | 37× | 13,3× |

Los scripts de reproducción compilan sin optimización (`-O0`), y así se midieron todos los tiempos de
simulación citados hasta ahora; el simulador rápido se usa con `-O2` (`OPT=-O2`). La ganancia crece con el
ancho, porque el simulador de 2004 recorre las celdas de a una y el rápido de a 64: Gauss–Legendre a 320
decimales, ~16 minutos con `f_MAP` sin optimizar, lleva 30 segundos. El programa de 2008 a 320 decimales
llevó 27 minutos con la aritmética de 2004 y 15 con prefijos (con otras corridas en paralelo); con `f_MAP` sin
optimizar serían, a la razón de la tabla, del orden de diez horas.

El nivel rápido entero de `cifras.py` pasa de ~7 minutos a ~4 con 4 núcleos: ahí pesa la compilación.

## 5. Lo que esto NO dice

- **Que el simulador rápido sea la máquina.** La máquina es la de 2004: el rápido vale porque da lo mismo, y
  solo en lo que se comparó. Cualquier cambio en `fastsim.c` tiene que volver a pasar §2.
- **Tiempo real del procesador.** Sigue siendo ciclos contados; el tiempo de §4 es el de la simulación.
- **Los prototipos que escriben `map_g.p`.** Siguen con el simulador de 2004.
- **Que la cobertura sea total.** §2.1 y §2.3 cubren lo que el proyecto usa, y las instrucciones al azar llegan
  a bloques de 16.384 celdas. Más allá, la comparación es por las cifras y por los dígitos de π, que salen
  bien.

## 6. Cómo reproducirlo

```bash
NSALTOS=13 bash tools/fastsim/build.sh tools/conformance/fuzz.cpp /tmp/fuzz && /tmp/fuzz 1000000 1
NSALTOS=15 bash tools/fastsim/build.sh tools/conformance/fuzz.cpp /tmp/fz15 && /tmp/fz15 1000000 2 grande
python3 tools/reproduce/cifras.py && python3 tools/reproduce/cifras.py --simulador rapido
python3 tools/conformance/compara.py                                   # 0 distintas
python3 tools/reproduce/cifras.py --nivel completo --solo 'PI-2008'    # el programa de 2008, medido
OPT=-O2 NSALTOS=14 L1=1 bash tools/fastsim/build.sh repro/bench/pi.cpp /tmp/pi14
/tmp/pi14 320 > d.txt && python3 bench/verifica_pi.py d.txt
```
