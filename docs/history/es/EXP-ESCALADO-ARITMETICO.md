# Escalado de las cuatro operaciones — cierra el experimento 1 de la cola

**Capa de evidencia — experimento cerrado.** 16 de septiembre de 2026
**Perfiles:** `2004` (`docs/history/es/PERFILES.md`)
**Datos crudos:** `docs/history/costo-aritmetico-datos.csv` (72 puntos) · **Herramientas:** `tools/cost/`
**Depende de:** `docs/history/es/EXP-ANOMALIA-1024.md` — sin el techo de la escalera resuelto, la mitad de
estos números estarían contaminados y no se sabría.

> **Qué decidía.** Cómo crecen la multiplicación y la división con el ancho del operando, y qué alcance de
> cableado necesita cada operación.

---

## 0. El resultado, en cuatro líneas

1. **La multiplicación es `Θ(n·log² n)`**, no `Θ(log² n)`: el ancho entra **lineal**. A 64 bits cuesta
   **29 veces** una suma; a 2048 bits, **707 veces**.
2. **El costo no depende de los datos.** Medido: `0×0`, `7×5` y `65535×65535` cuestan **exactamente lo
   mismo**. La máquina es de tiempo constante por construcción, no por cuidado del programador.
3. **La multiplicación y la división necesitan el doble de alcance de cableado que la suma**: `2n`
   celdas contra `n`, porque el producto es de `2n` bits. Predicho y después medido.
4. **La resta tiene ley exacta propia**: `2,5·L² + 8,5·L + 65`, residuo **cero** en 9 puntos. Misma
   segunda diferencia 5 que la suma — el mismo árbol de prefijos, con `4L + 12` de trabajo extra.
5. **La multiplicación y la división también tienen ley exacta** (agregado el 9-nov-2026, §1.3):
   `mult = 5/8·n·L² + 17/8·n·L + 163/4·n + 10·L + 69` y `div = 5·n·L² + 21·n·L + 50·n + 14·L + 133`,
   contadas por línea del microcódigo, con residuo cero en 9 anchos y **cuatro predicciones exactas** a
   4.096 y 8.192 bits.

---

## 1. La tabla de costo

Punto fijo, `clock_1`, 8 bits por celda, **escalera larga (salto máximo 4096 celdas)** para que ningún
punto esté tocado por el techo. Resultado verificado en cada celda de la tabla:
`35+5=40`, `35−5=30`, `7×5=35`, `35÷5=7`.

| bits | suma | resta | mult | div | mult/suma | div/mult |
|---:|---:|---:|---:|---:|---:|---:|
| 8 | 89 | 113 | 521 | 1439 | 6× | 2,8× |
| 16 | 111 | 139 | 1057 | 3613 | 10× | 3,4× |
| 32 | 138 | 170 | 2263 | 9163 | 16× | 4,0× |
| 64 | 170 | 206 | 4993 | 23001 | 29× | 4,6× |
| 128 | 207 | 247 | 11179 | 56807 | 54× | 5,1× |
| 256 | 249 | 293 | 25173 | 137973 | 101× | 5,5× |
| 512 | 296 | 344 | 56735 | 329987 | 192× | 5,8× |
| 1024 | 348 | 400 | 127657 | 778513 | 367× | 6,1× |
| 2048 | 405 | 461 | 286387 | 1814815 | 707× | 6,3× |

### 1.1 Leyes exactas — suma y resta

| operación | ley | residuo |
|---|---|---|
| suma | `2,5·L² + 4,5·L + 53` | **0** en 9 puntos |
| resta | `2,5·L² + 8,5·L + 65` | **0** en 9 puntos |

`L = log₂(bits)`. La resta es un hallazgo nuevo de esta corrida: **misma segunda diferencia, 5 exacto**,
o sea el mismo árbol de prefijos, con `4L + 12` ciclos de trabajo adicional (el complemento). Que las
dos den residuo cero con la misma forma es la confirmación más fuerte de que el `2,5·L²` es la
estructura del árbol y no un ajuste afortunado.

### 1.2 Modelos asintóticos — multiplicación y división

> **Superado el 9-nov-2026 por las leyes exactas de §1.3.** Se deja como estaba.

**No son identidades, y hay que decirlo.** A diferencia de la suma y la resta, acá el mejor ajuste
deja residuo:

| operación | modelo | error relativo máximo |
|---|---|---|
| mult | `0,641·n·L² + 1,765·n·L + 42,8·n + 94` | **0,82 %** |
| div | `5,022·n·L² + 20,5·n·L + 52,9·n + 168` | **0,41 %** |

El error se concentra en los anchos chicos y se desvanece con `n`: el modelo es asintótico. **Regla
práctica más honesta que la fórmula** en el rango medido: `mult ≈ 12,3 · n · log₂ n`, con la pendiente
log-log estabilizada en **1,17**.

> **Predicción escrita antes de correr, con el modelo ajustado en 128…1024:** `mult 2048 bits → 286.397`.
> **Medido: 286.387.** Error 0,003 %. Confirma la forma, no la convierte en identidad.

### 1.3 Leyes exactas de la multiplicación y la división, contadas por sitio

`tools/cost/sitio_ops.cpp` hace una multiplicación o una división con la traza de sitio
(`tools/site_trace/build_sitio.sh`): por cada instrucción, la línea del microcódigo que la emite.
`tools/cost/sitios.py` reparte las instrucciones por línea a los 9 anchos (8 a 2048 bits, escalera de 13
saltos) y busca para cada línea una ley exacta en `n·L², n·L, n, L², L, 1`. **Todas las líneas tienen
ley** (174 de la multiplicación, 171 de la división), y la suma de las filas es `clock_1` al ciclo. Con
la escalera alcanzando `2n` celdas:

```
mult = 5/8·n·L² + 17/8·n·L + 163/4·n + 10·L + 69          residuo 0 en 9 anchos (5 coeficientes)
div  = 5·n·L²   + 21·n·L   + 50·n    + 14·L + 133         residuo 0 en 9 anchos (5 coeficientes)
```

Por función (la suma de cada grupo también tiene ley exacta):

| función | multiplicación | división |
|---|---|---|
| incremento del acarreo (`MAPLOUET3_incremento_cdym`) | `1/2·n·L² + 1/2·n·L − 6n + 8L + 8` | `4·n·L² + 12·n·L − 40n + 8L + 8` |
| difusión del acarreo (`MAPUE_expansion_con_escritura`) | `1/8·n·L² − 1/8·n·L − 3/4·n` | `n·L² + n·L − 6n` |
| la suma de doble longitud (`MAPOLUE_suma_con_dos_auxiliares_cdym`) | `3/4·n·L + 43/2·n − 17` | `6·n·L + 42n` |
| la operación misma (`MAPOLUES_multiplicacion_c2`, `MAPOLUES_division_c2`) | `21/2·n + 36` | `12n + 43` |
| desplazamientos, expansiones y el resto | lineal en `n`, `n·L` y `L` | ídem |

**Lo que dicen:** casi todo el costo está en las sumas, como ya decía §1.1, y el `log²` viene entero del
incremento y la difusión del acarreo, la misma suma condicional de `EXP-SUMA-SIN-OR.md` §1. El término
`n·L²` de la multiplicación es exactamente un octavo del de la división (`5/8` contra `5`), y un cuarto
del de `n` sumas completas de `2n` bits (`5/2`): el coeficiente ajustado `0,641` de §1.2 era `5/8`.

**Predicción escrita antes de correr, con las leyes exactas:** a 4.096 y 8.192 bits (14 y 15 saltos),
`mult → 640.189 y 1.425.607`, `div → 4.186.413 y 9.568.571`. **Medido con el simulador rápido: los cuatro,
exactos.**

---

## 2. El costo no depende de los datos — tiempo constante por construcción

A 64 y a 512 bits, la misma multiplicación con operandos distintos:

| operandos | ciclos a 64 bits | ciclos a 512 bits |
|---|---:|---:|
| 0 × 0 | 4993 | 56735 |
| 1 × 1 | 4993 | 56735 |
| 7 × 5 | 4993 | 56735 |
| 255 × 255 | 4993 | — |
| 170 × 170 | 4993 | — |
| 65535 × 65535 | 4993 | 56735 |

**Idénticos, al ciclo.** No es que el algoritmo esté escrito con cuidado para no ramificar: es que en
un arreglo SIMD puro todas las celdas ejecutan la misma instrucción y no hay nada sobre lo cual
ramificar. El multiplicador no saltea bits en cero porque no *puede*.

El costo del tiempo constante es que el caso promedio paga el peor caso: no hay atajo para `0×0`.

---

## 3. El alcance de cableado que pide cada operación

`EXP-ANOMALIA-1024.md` dejó que la suma necesita una celda de alcance por bit de ancho. **La
multiplicación necesita el doble**, y la razón es de una línea: el producto de dos números de `n` bits
es de `2n` bits, así que el árbol de acarreo del acumulador abarca `2n` celdas.

Se vio primero en el histograma —a 64 bits la multiplicación usa el índice de salto `s7` = 128 celdas,
uno más que el `s6` = 64 de la suma— **se escribió la predicción, y después se midió**:

> *"Con salto máximo 512 la multiplicación queda limpia hasta 256 bits y se quiebra en 512; el 57250 de
> 512 bits tiene que **bajar** al pasar a una escalera de 1024."*

| bits | suma 512 | suma 4096 | resta 512 | resta 4096 | mult 512 | mult 4096 | div 512 | div 4096 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 256 | 249 | 249 | 293 | 293 | 25173 | 25173 | 137973 | 137973 |
| 512 | 296 | 296 | 344 | 344 | **57250** | 56735 | **331014** | 329987 |
| 1024 | **360** | 348 | **412** | 400 | **131774** | 127657 | **788806** | 778513 |
| 2048 | **442** | 405 | **500** | 461 | **309490** | 286387 | **1888704** | 1814815 |

**Negrita = pagando el techo.** La suma y la resta aguantan 512 bits con la escalera real; la
multiplicación y la división ya la pagan ahí. Bajó exactamente donde se dijo.

| operación | alcance necesario |
|---|---|
| suma, resta | **`n` celdas** |
| multiplicación, división | **`2n` celdas** |

> **Consecuencia de diseño, directa:** la escalera se dimensiona por el **producto más ancho** que la
> máquina tenga que sostener, no por el operando más ancho. Quien fabrique alcance `n` creyendo que
> cubre operandos de `n` bits va a tener una multiplicación serializada en el nivel de arriba.

Y el precio de equivocarse es chico pero no nulo: a 512 bits la multiplicación paga **+515 ciclos
sobre 56.735, un 0,9 %**; a 2048 bits, **+23.103 sobre 286.387, un 8,1 %**. Crece, como manda
`16·(2ᵏ−1)`.

### 3.1 Una validación cruzada que salió gratis, y una corrección al modelo del techo

La suma con escalera corta paga **+12 a 1024 bits y +37 a 2048**: exactamente los dos números de
`EXP-ANOMALIA-1024.md`, medidos de nuevo por otro camino, con otro banco y con otros operandos.

Pero la **resta** paga **+12 y +39**, no +37. Mismo `k`, exceso distinto. Entonces:

> **La forma `c·(2ᵏ−1) − …` se comparte, las constantes son por operación.** El `16` y el `12`
> de `EXP-ANOMALIA-1024.md` son de la **suma**, y ese documento no los declara como tales.
> Hay que agregarle esa aclaración; el modelo no cambia, su alcance sí.

Tiene sentido: el exceso es la población de instrucciones clavadas en el salto máximo, y esa población
depende de cuántos recorridos de ancho completo tenga cada operación. Nada que rehacer, una línea que
falta.

---

## 4. El sobrecosto de la librería: solo pesa en la suma

La regla de la casa era *"en la nota técnica citar el microcódigo, no la librería"*, porque la capa C++
de 2008 agrega ~60 ciclos fijos por llamada. Eso vale para la suma, donde 60 sobre 170 es el **35 %**.
Para la multiplicación y la división el mismo sobrecosto es **1,2 % y 0,26 %**: ruido.

> **Los números de multiplicación y división se pueden citar de la librería, tal cual.** La objeción
> del sobrecosto solo aplica a la suma y a la resta.

---

## 5. Lo que este experimento NO contesta

- **El costo de las operaciones flotantes** (experimento 3). Todo esto es punto fijo. La torre
  flotante existe y compila, pero su costo no está medido.
- **El defecto de precisión de 2008.** La multiplicación verifica exacto en los 9 anchos con estos
  operandos; eso **no** contradice la nota de 2008 sobre cifras erróneas, que es sobre otra cosa (la
  raíz cerca de uno, y el redondeo en cadenas largas). No se investigó acá. *Medido después
  (8-nov-2026, `EXP-PRECISION-2008.md`): la multiplicación, la división y la raíz son correctas hasta el
  último bit; la potencia y el logaritmo pierden bits.*
- **Nada sobre energía** (experimento 5).
- **El costo real en silicio.** Todo esto son ciclos contados en un simulador, sin frecuencia de reloj ni
  análisis de temporizado.

---

## 6. Las tres capas, separadas

| Capa | Qué corresponde |
|---|---|
| **Patente 2002** | La estructura de prefijos y los tamaños potencia de dos. Nada de este documento agrega o quita nada a la reivindicación |
| **Medido** | Las 72 mediciones de las cuatro operaciones en dos escaleras. Las leyes exactas de suma, resta, multiplicación y división (las dos últimas contadas por línea del microcódigo, §1.3). La independencia de los datos. El alcance `2n` de multiplicación y división. La predicción de 2048 bits, y las cuatro de 4.096 y 8.192 |
| **Hipótesis** | Ninguna sobre la forma del costo. *(Hasta el 9-nov-2026: que los modelos asintóticos de §1.2 fueran la forma correcta.)* |
| **Proyección** | Ninguna |

---

## 7. Estado

| Ítem | Estado |
|---|---|
| Serie de la multiplicación, 8 a 2048 bits, escalera limpia | ✅ **Cerrado** — 9 puntos verificados |
| Escalado de la multiplicación: ¿lineal, log², n·log²? | ✅ **Cerrado** — `Θ(n·log² n)`, pendiente log-log 1,17 |
| Independencia del costo respecto de los datos | ✅ **Cerrado** — idéntico al ciclo en 6 pares de operandos, a 64 y a 512 bits |
| Alcance de cableado de la multiplicación y la división | ✅ **Cerrado — `2n` celdas.** Predicho del histograma y después medido |
| Alcance de la suma y la resta | ✅ **Cerrado — `n` celdas** |
| Ley exacta de la resta | ✅ **Cerrado** — `2,5L² + 8,5L + 65`, residuo 0 en 9 puntos |
| Serie de la división | ✅ **Cerrado** — 9 puntos; `div ≈ 6×` la multiplicación a partir de 1024 bits |
| Predicción `mult 2048 → 286.397` escrita sin correr | ✅ **CONFIRMADA** — medido 286.387, 0,003 % |
| Que el sobrecosto de la librería obligue a citar microcódigo | ❌ **REFUTADO para mult y div** — 1,2 % y 0,26 %. Sigue valiendo para suma y resta |
| Que las constantes del exceso del techo sean universales | ❌ **REFUTADO** — la resta paga +39 donde la suma paga +37 (§3.1). El `16` y el `12` son de la suma |
| Aclarar eso en `EXP-ANOMALIA-1024.md` | ✅ **Hecho** — §5 lo advierte ("Las constantes son de la SUMA") y la tabla de estado lo da por refutado |
| Forma cerrada exacta de mult y div | ✅ **Cerrado** (9-nov-2026, §1.3) — contada por línea del microcódigo; residuo 0 en 9 anchos y 4 predicciones exactas |
| Costo de las operaciones flotantes (experimento 3) | ✅ **Medido** en `EXP-PREFIJOS-ESCALERA-REAL.md` §4 |

---

## 8. Cómo reproducirlo

```bash
# la tabla completa, escalera larga (nada tocado por el techo)
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops
/tmp/ops 8 16 32 64 128 256 512 1024 2048

# la escalera real, para ver el techo de cada operación
NSALTOS=10 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops10
/tmp/ops10 256 512 1024 2048

# verificar las leyes y los modelos contra todos los puntos; sale con 1 si algo se desvía
python3 tools/cost/modelo_costo.py docs/history/costo-aritmetico-datos.csv

# las leyes exactas de mult y div, por línea del microcódigo (§1.3)
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/cost/sitio_ops.cpp /tmp/so
for b in 8 16 32 64 128 256 512 1024 2048; do SITEOUT=/tmp/m$b.txt /tmp/so mult $b; done
python3 tools/cost/sitios.py [--por-funcion] /tmp/so 8=/tmp/m8.txt 16=/tmp/m16.txt ... 2048=/tmp/m2048.txt

# de dónde sale el 2n: el índice de salto más alto que usa la multiplicación
bash tools/anomaly1024/build_trace.sh tools/cost/trace_mult.cpp /tmp/trm
/tmp/trm 8 16 32 64        # a 64 bits aparece s7 = 128 celdas = 2n
```

`tools/cost/` usa el build configurable de `tools/anomaly1024/`; no hay una tercera copia de
`repro/build.sh`. `archive/` no se toca.

**La trampa de medición sigue vigente**, y está aplicada en `sweep_ops.cpp`: `lee()` cuesta ciclos y
C++ no fija el orden de evaluación de los argumentos de una llamada, así que `clock_1` se congela en
una variable antes de formatear.
