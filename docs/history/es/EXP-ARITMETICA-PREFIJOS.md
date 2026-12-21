# Las cuatro operaciones y la raíz cuadrada con prefijos

**Capa de evidencia — experimento cerrado.** 22 de octubre de 2026
**Perfiles:** `2004`, `prefijos`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `src/l1/mapk_suma.c`, `src/l1/patch.py` · **Verificación:** `bench/compara_ks.sh`
**Sigue a:** `EXP-SUMA-SIN-OR.md` (la suma por prefijos con las instrucciones de 2002) y
`EXP-16-BITS-POR-CELDA.md`.

---

## 0. El resultado, en cinco líneas

1. **La suma, la resta, la multiplicación y la división de la librería de 2004 usan ahora prefijos** donde
   les conviene, sin cambiar nada más de la librería: el desvío se hace sobre la copia del build.
2. **El operador de prefijos se lleva como dos marcas monótonas, `G` (genera) y `K` (anula).** Eso permite
   que cada nivel lea a la vecina ya actualizada, elimina la columna que pedía `P` exacta y **deja los
   operandos intactos**: tres columnas de escritura, como las rutinas de 2004. Es lo que hizo posible la
   división, que no tiene columnas de sobra.
3. **A 512 bits:** suma 1,61×, resta 1,81×, multiplicación 1,34×, división 1,89×. **A 2048 bits:** 1,95×,
   2,15×, 1,54× y 2,26×.
4. **Resultados idénticos a los de la librería de 2004** en 1.096 operaciones (§3.1), con 8 y con 16 bits
   por celda, y π con los mismos dígitos. **La raíz cuadrada** también pasa por los prefijos (§5): π a 40
   decimales baja de **28,56 a 18,52 millones de ciclos (1,54×)**, mismos dígitos, con la escalera de 13
   saltos. Con la escalera real de 10, a 40 decimales la raíz necesita sumas de 1024 bits y no aplica.
   La raíz sola: 1,54× a 512 bits y 1,77× a 2048; 104 raíces idénticas a las de 2004.
5. **Las 8 columnas de más de la celda de 16 bits no hacen falta para esto:** con `G`/`K` alcanzan las
   columnas que la librería ya da. Su beneficio es la capacidad (`EXP-16-BITS-POR-CELDA.md`), no la
   velocidad.

---

## 1. `G` y `K` en lugar de `G` y `P`

Kogge–Stone combina rangos con `(G, P) ∘ (G', P') = (G ∨ P·G', P·P')`. La `G` es monótona: si el rango que
cubre es más ancho que el debido, sigue siendo correcta. La `P` no: tiene que cubrir exactamente el rango, y
por eso la versión de `EXP-SUMA-SIN-OR.md` necesitaba una columna de marca para actualizarla sin leer
vecinas ya modificadas.

**Con `K` (el rango anula el acarreo) en lugar de `P`,** "propaga" es "ni `G` ni `K`", y las dos marcas
son monótonas:

```
G |= (no G y no K) · G[i − 2^k]
K |= (no G y no K) · K[i − 2^k]
```

Un rango más ancho tiene el mismo bit decisivo más cercano, así que leer a la vecina ya actualizada en el
mismo nivel no cambia el resultado. Cada actualización es una búsqueda sobre `G` (o `K`), una búsqueda con
cascada que pide `G = K = 0` en la celda propia, y una escritura: **6 instrucciones por marca y por nivel**,
partidas en las dos paridades del bit `k` para que ninguna instrucción lea lo que escribe (profundidad de
cadena 1).

**El borde de instancia** se resuelve haciendo decisivo el bit 0: `K₀` si no hay acarreo inicial, `G₀` en la
resta (`a + ¬b + 1`). Ningún rango sale de su instancia. La suma final `R = H ⊕ G[i−1]` se hace en el lugar,
con `K` de marca, que ya no hace falta.

| | `G`/`P` (`EXP-SUMA-SIN-OR`, `tools/kogge_stone`) | **`G`/`K` (`src/l1/`)** |
|---|---|---|
| instrucciones por nivel | 14 | **12** |
| columnas de escritura | 5 (pisa los operandos) | **3** (resultado y dos auxiliares) |
| operandos | se destruyen | **intactos** |
| suma en la librería | `14·L + 26` | **`12·L + 24`** |
| resta en la librería | — | **`12·L + 30`** |

## 2. Qué se desvió

`src/l1/patch.py` reemplaza llamadas concretas dentro de funciones concretas de la copia de las fuentes, y
falla si alguna no aparece exactamente como se espera.

| operación | dónde | qué |
|---|---|---|
| suma | `MAP_S_suma_n` | la suma en complemento a dos |
| resta | `MAP_S_resta_n` | complemento + copia + suma → **una sola pasada `a + ¬b + 1`**: la negación entra gratis en `G` y `K`, el `+1` como acarreo inicial |
| multiplicación | `MAPOLUES_multiplicacion_c2` | las dos "sumas completas" de doble longitud (una cada 4 bits del multiplicador). Las sumas de 4 bits del lazo interno quedan con la de 2004 |
| división | `MAPOLUES_division_c2` | las dos sumas de doble longitud del lazo (una por bit del cociente) |

Abajo de 64 bits (`MAPK_L_MINIMO`) se usa siempre la rutina de 2004. A 32 bits los prefijos ganarían por 2
ciclos (84 contra 86); no vale el cambio.

## 3. Resultados

Escalera de 13 saltos, 8 bits por celda, ciclos de la operación completa de la librería (`clock_1`).

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| suma, 2004 | 89 | 111 | 138 | 170 | 207 | 249 | 296 | 348 | 405 |
| suma, prefijos | 89 | 111 | 138 | **148** | **160** | **172** | **184** | **196** | **208** |
| | | | | 1,15× | 1,29× | 1,45× | **1,61×** | 1,78× | **1,95×** |
| resta, 2004 | 113 | 139 | 170 | 206 | 247 | 293 | 344 | 400 | 461 |
| resta, prefijos | 113 | 139 | 170 | **154** | **166** | **178** | **190** | **202** | **214** |
| | | | | 1,34× | 1,49× | 1,65× | **1,81×** | 1,98× | **2,15×** |
| mult, 2004 | 521 | 1.057 | 2.263 | 4.993 | 11.179 | 25.173 | 56.735 | 127.657 | 286.387 |
| mult, prefijos | 521 | 1.057 | 2.263 | **4.641** | **9.675** | **20.245** | **42.399** | **88.745** | **185.523** |
| | | | | 1,08× | 1,16× | 1,24× | **1,34×** | 1,44× | **1,54×** |
| div, 2004 | 1.439 | 3.613 | 9.163 | 23.001 | 56.807 | 137.973 | 329.987 | 778.513 | 1.814.815 |
| div, prefijos | 1.439 | 3.613 | **7.755** | **16.985** | **37.095** | **80.629** | **174.339** | **375.057** | **803.103** |
| | | | 1,18× | 1,35× | 1,53× | 1,71× | **1,89×** | 2,08× | **2,26×** |

La división gana ya a 32 bits porque sus sumas son de doble longitud (64 bits).

### 3.1 Verificación

`bench/compara_ks.sh` compila la librería dos veces —con la aritmética de 2004 y con la de `src/l1/`— y
corre los mismos casos: acarreos de punta a punta, cruces de signo, ceros, el caso de la fe de erratas de
`EXP-SUMA-SIN-OR.md` y pseudoaleatorios con signo; en la división, `a = b·q` exacto.

| | operaciones | distintas de 2004 | distintas de `a OP b` |
|---|---:|---:|---:|
| suma, 9 anchos | 360 | **0** | **0** |
| resta, 9 anchos | 360 | **0** | **0** |
| multiplicación, 9 anchos | 144 | **0** | **0** |
| división, 9 anchos | 84 | **0** | **0** |
| las cuatro con **16 bits por celda** (64 a 2048) | 148 | **0** | **0** |

En todas, los ciclos no dependen del dato.

### 3.2 π, de punta a punta, sin la raíz

Con solo las cuatro operaciones desviadas, π a 40 decimales da **los mismos dígitos** y `clock_1` = 28.755.867
contra 28.756.021: **154 ciclos menos**. π gasta casi todo en las raíces cuadradas. Eso lleva a §5.

## 4. Lo que esto NO dice

- **La multiplicación gana menos** porque la mitad de su costo son las sumas de 4 bits y el tráfico local
  (`MARGEN-ALGORITMICO.md` §1): los prefijos solo tocan las sumas completas. *(9-nov-2026: con carry-save,
  sin sumas completas en el lazo, 2,83× sobre esta a 512 bits: `EXP-MULTIPLICACION-CARRY-SAVE.md`.)*
- **El punto flotante** usa estas rutinas por dentro solo donde pasa por `MAP_S_suma_n` y compañía; no se
  midió el efecto.
- **La raíz cuadrada sigue siendo bit a bit:** una suma de doble longitud por cada bit del resultado,
  `O(n·log n)` aunque cada suma sea óptima. Bajarla pide otro algoritmo (Newton con multiplicación y
  división), no otra suma (§5.3).
- **La complemento a uno** (`_c1`) no se tocó.

## 5. La raíz cuadrada, y π

### 5.1 Dónde gasta π

Perfil por línea de código (`tools/site_trace/`, ahora con `PATCH` y `EXTRA_C` para trazar la aritmética
de `src/l1/`), π a 10 decimales:

| parte | con las cuatro operaciones desviadas | con la suma de la raíz desviada |
|---|---:|---:|
| suma de doble longitud de la raíz (con el incremento, la difusión, etc. de 2004) | **~60 %** | — |
| la misma suma, por prefijos | — | **48 %** |
| comparación `≤` de la raíz (`MAPOLUI_menor_o_igual_cdym`) | 20 % | 27 % |
| cuerpo de la raíz y desplazamientos | ~20 % | ~25 % |

**Los incrementos de 2004 no eran un costo aparte:** estaban adentro de la suma que llama la raíz. Una vez
desviada esa suma, desaparecen del perfil.

### 5.2 Qué se desvió, y qué no

- **La suma de doble longitud del lazo de `MAPOLUES_raiz_cuadrada`** → `MAPK_suma_cdym`. Es el mismo contrato
  que en la división: los operandos se preservan, que es lo que la formulación `G`/`K` permite.
- **La comparación no.** Ya es logarítmica en 2004 (~69 instrucciones a 256 bits: cuatro rellenos por
  duplicación). Una versión por prefijos costaría ~`13·L + 10` (~114 a 256 bits), porque además tiene que
  llevar el resultado desde el bit más alto al bit 0, que es el único que la raíz lee. **Sería más lenta.**

### 5.3 Resultados

**Raíz cuadrada** (cuadrados perfectos, comparada con la de 2004 y con `isqrt` del anfitrión):

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| raíz, 2004 | 1.215 | 2.923 | 7.071 | 16.995 | 40.423 | 95.083 | 221.295 | 510.067 | 1.165.431 |
| raíz, prefijos | 1.215 | 2.923 | **6.367** | **13.987** | **30.567** | **66.411** | **143.471** | **308.339** | **659.575** |
| | | | 1,11× | 1,22× | 1,32× | 1,43× | **1,54×** | 1,65× | **1,77×** |

**104 raíces, 0 distintas de las de 2004 y 0 distintas de `isqrt`** (84 de 8 a 512 bits, 8 a 1024 y 2048,
12 con 16 bits por celda). Igual que en la división, gana desde 32 bits porque las sumas son de doble
longitud.

**π**, mismos dígitos en todos los casos:

| decimales | escalera | 2004 | prefijos | |
|---:|---|---:|---:|---:|
| 10 | 13 saltos | 1.338.434 | **1.013.105** | 1,32× |
| 20 | 13 saltos | 6.187.140 | **4.323.345** | 1,43× |
| 40 | 13 saltos | 28.557.877 | **18.518.427** | **1,54×** |
| 40 | 10 saltos (la real) | 28.756.021 | 28.755.867 | 1,00× |

Con la escalera real, a 40 decimales la raíz suma números de 1024 bits y la escalera llega a 512 celdas:
`MAPK_aplica` no encuentra el salto y vuelve a la suma de 2004. Es el mismo techo de
`EXP-ANOMALIA-1024.md`.

> **Superado** por `EXP-PREFIJOS-ESCALERA-REAL.md`: repitiendo el último nivel, la fila de la escalera real
> pasa a **19.509.147** (1,47×), con los mismos dígitos. La cifra 28.755.867 ya no se reproduce con el
> código actual.

**Lo que queda es del algoritmo:** la raíz de 2004 hace una suma de doble longitud y una comparación por
cada bit del resultado. Con sumas por prefijos eso es `O(n·log n)`; bajarlo pide calcular la raíz por
Newton con la multiplicación y la división, que ya están aceleradas.

## 6. Cómo reproducirlo

```bash
bash bench/compara_ks.sh suma 40
bash bench/compara_ks.sh resta 40
bash bench/compara_ks.sh mult 16
bash bench/compara_ks.sh div 10 8 16 32 64 128 256 512 1024
NBITS=16 bash bench/compara_ks.sh div 6 64 512
bash bench/compara_ks.sh raiz 12 8 16 32 64 128 256 512
NSALTOS=13 bash src/l1/build.sh tools/cost/sweep_ops.cpp /tmp/ops && /tmp/ops 64 512 2048
NSALTOS=13 bash src/l1/build.sh repro/bench/pi.cpp /tmp/pi && /tmp/pi 40
```
