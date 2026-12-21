# La suma no necesita el OR: el `log²` es del algoritmo, y la celda de 2002 ya suma en `Θ(log n)`

**Capa de evidencia — experimento cerrado.** 21 de octubre de 2026 · **Corregido el 22 de octubre** (§8, fe de erratas)
**Perfiles:** `2004`, `suelto`; §3.3, `prefijos-v0` (histórico) (`docs/history/es/PERFILES.md`)
**Datos crudos:** `docs/history/suma-fases-datos.csv` · **Herramientas:** `tools/site_trace/`, `tools/kogge_stone/`
**Cierra:** el paso siguiente de `docs/design/es/MARGEN-ALGORITMICO.md` §2.3 — *"contar en `Ap/mapfap.c` qué
instrucciones existen únicamente para suplir la falta de un encadenamiento disyuntivo"*.

---

## 0. El resultado, en cinco líneas

1. **Ninguna instrucción de la suma existe para suplir un OR.** Toda la parte cuadrática son dos cosas:
   un **prefijo-AND** sobre la mitad alta de cada nivel (que la celda ya encadena) y una **difusión** del
   acarreo (una copia). Contado línea por línea, partición exacta de `clock_1`.
2. **El OR ya está en la celda.** La escritura condicional (`op1`) escribe solo donde `q = 1` y deja el
   resto: escribir un 1 así **es** `G := G OR q`, en una instrucción.
3. **Con eso, Kogge–Stone sale con las instrucciones de 2002 tal cual: `14·L + 18` ciclos**, residuo cero,
   verificado contra aritmética del anfitrión en 9 anchos de 8 a 2048 bits.
4. **Contra el núcleo de 2004: 1,16× a 64 bits, 1,69× a 512, 2,05× a 2048**, y la brecha crece como
   `L²/L`. A 32 bits y abajo gana el de 2004. **Integrada a la librería** (`src/l1/`): `c = a + b`
   1,45× a 512 bits y 1,75× a 2048, con resultados idénticos a los de 2004 (§3.3).
5. **El `Θ(log²)` de `A4-SCALING.md` es una medición correcta de *esa* implementación**, no una cota de la
   arquitectura — como ya sospechaba `MARGEN-ALGORITMICO.md` §2.2 — **pero la causa no es la falta de OR.**

---

## 1. Qué hace la suma de 2004, contado

`c = a + b` en la librería llega a `MAPOLUE_suma_con_dos_auxiliares_c2` (`archive/MAP/Ap/mapfap.c:517`).
Es una **suma condicional por duplicación**: en cada nivel la palabra se parte en dos mitades, la baja ya
está sumada, y su acarreo se le suma a la alta como un incremento (`MAPLOUET3_incremento_cdym`, línea
6823) seguido de una difusión (`MAPUE_expansion_con_escritura`, línea 8182).

`tools/site_trace/` registra, por cada instrucción emitida, la línea del microcódigo que la emite. Cada
fila es un tramo de código; **las filas suman `clock_1` al ciclo** en los 9 anchos. Escalera de 13 saltos,
para que nada esté tocado por el techo de `EXP-ANOMALIA-1024.md`:

| fase | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 | crece |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---|
| preparación + niveles 1 y 2 | 37 | 37 | 37 | 37 | 37 | 37 | 37 | 37 | 37 | constante |
| D2 + D4 — prefijo-AND, ida y vuelta | 0 | 6 | 16 | 30 | 48 | 70 | 96 | 126 | 160 | `L²` (Δ² = 4) |
| F — difusión del acarreo | 0 | 3 | 7 | 12 | 18 | 25 | 33 | 42 | 52 | `L²` (Δ² = 1) |
| D1, D3, E, G, H — fijo por nivel | 0 | 13 | 26 | 39 | 52 | 65 | 78 | 91 | 104 | `L`, 13 por nivel |
| envoltorio C++ de 2008 | 52 | 52 | 52 | 52 | 52 | 52 | 52 | 52 | 52 | constante |
| **total = `clock_1`** | **89** | **111** | **138** | **170** | **207** | **249** | **296** | **348** | **405** | |

**La segunda diferencia 5 de la ley `2,5·L² + 4,5·L + 53` queda repartida exacta: 4 del prefijo-AND, 1
de la difusión.** El resto es lineal o constante. El detalle por fase está en el CSV.

Por qué cuadrático: en el nivel `k`, el incremento de la mitad alta necesita saber, para cada bit, si
todos los bits de abajo dentro de esa mitad son 1. Eso es un prefijo-AND sobre `2^(k−1)` celdas, y el
microcódigo lo hace **de nuevo en cada nivel**, recorriendo todos los saltos menores, ida y vuelta. Lo
mismo para la difusión. **`L` niveles × `O(k)` por nivel = `L²`.** Es el costo de la estructura elegida,
y ninguna de esas instrucciones compone un OR: el prefijo es conjuntivo y la difusión es una copia.

> Eso descarta las dos bandas de `MARGEN-ALGORITMICO.md` §2.3 (1,39× y 3-5× *por agregar el OR*): las
> dos partían de que el tráfico cuadrático existía para sintetizar la disyunción. No existe para eso.

### 1.1 El modelo de un ciclo por instrucción, verificado de paso

En `f_MAP` la cascada descendente lee la `q` de la celda fuente; si la fuente ya se procesó **en la misma
instrucción**, la lee actualizada, y la cascada se propaga en cadena dentro de un solo ciclo. Eso sería un
camino combinacional largo cobrado como un ciclo.

`build_sitio.sh` mide la **profundidad de cadena** de cada instrucción en la copia del simulador.
**Es 1 en todas las instrucciones de la suma, en los 9 anchos:** ninguna celda lee a una vecina que haya
cambiado en el mismo ciclo. El conteo de ciclos de 2004 no esconde caminos largos.

---

## 2. El OR que ya estaba

`f_MAP`, escritura sin cascada (`archive/MAP/map2_def.c`, rama `op1`):

```c
if(map_g.p[i].q){ map_g.p[i].d&=(~M); map_g.p[i].d|=(d&M); }   /* solo donde q = 1 */
```

Con `d = M = G`, las celdas con `q = 1` quedan con `G = 1` y las demás no cambian: **`G := G OR q`**.
Y `q` puede valer, por la búsqueda con cascada, `G[i−s] AND P[i]`. Las dos instrucciones juntas son
exactamente el operador de prefijos de Kogge–Stone, `G := G OR (P AND G')`.

La consulta por OR descartada por De Morgan (`MARGEN-ALGORITMICO.md` §2.5) sigue descartada: era otra cosa (una
consulta, no la acumulación en una columna).

---

## 3. Kogge–Stone con las instrucciones de 2002

`tools/kogge_stone/ks_suma.cpp`. Solo `op0` (búsqueda), `op1` (escritura donde `q`) y `op6` (búsqueda con
cascada de salto `2^k`). Una celda por bit; seis columnas: `A`, `B`, `G`, `P`, `Y` y `S`. (Hasta el 9 de
noviembre de 2026 había una séptima, `H = A xor B`; ver §3.4.)

| tramo | instrucciones |
|---|---:|
| preparación: `G = a·b`, `S = P = a⊕b`, `P = 0` en el borde de palabra | 10 |
| por nivel: `G |= P·G[i−2^k]` | 6 |
| por nivel salvo el último: `P &= P[i−2^k]` | 8 |
| suma final `S ⊕= G[i−1]` en el lugar, con `Y` de marca, sin acarreo entre palabras | 16 |
| **total** | **`14·L + 18`** |

Dos decisiones que hacen que el resultado **no dependa del modelo de cascada**:

- **Cada paso de nivel `k` se parte en dos instrucciones**, celdas con el bit `k` del desplazamiento en 1 y
  en 0. Así ninguna instrucción lee una celda que ella misma escribe. Medido: **profundidad de cadena 1**
  en todas las instrucciones, en los 9 anchos. Encadene o no la cascada, el resultado es el mismo.
- **El borde de palabra se resuelve con datos, no con patrones**: `P = 0` en el desplazamiento 0 hace que
  ningún rango que cruce el borde propague, y borrar `G` en la celda de arriba antes de la suma final evita
  que el desplazamiento 0 reciba el acarreo de la palabra anterior. Un patrón por rango costaría `L − k`
  instrucciones por nivel y devolvería el `L²`.

La actualización de `G` puede leer una `G` vecina que ya se actualizó en el mismo nivel: eso solo agranda
el rango que cubre, y `G` es monótona en el rango. `P` tiene que ser exacta, y por eso pasa por `Y`.

### 3.1 Verificación

Cada corrida suma **48 palabras a la vez** en un bloque, con basura aleatoria en las columnas de trabajo y
casos borde fijos (`11…1 + 1`, `0111…1 + 1`, `0 + 0`, `11…1 + 11…1`, y en la **primera palabra del bloque**
un bit 0 de `a ⊕ b` en 1, que es el caso de la fe de erratas), y compara bit a bit contra un sumador del
anfitrión. **Cero fallas** en los 11 anchos de 2 a 2048 bits.

### 3.2 La comparación, núcleo contra núcleo

Sin el envoltorio C++ de 2008 (52 ciclos fijos, §1), misma escalera:

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| suma de 2004, núcleo | 37 | 59 | 86 | 118 | 155 | 197 | 244 | 296 | 353 |
| **Kogge–Stone** | **60** | **74** | **88** | **102** | **116** | **130** | **144** | **158** | **172** |
| razón | 0,62× | 0,80× | 0,98× | **1,16×** | 1,34× | 1,52× | **1,69×** | 1,87× | **2,05×** |

```
2004:          2,5·L² + 4,5·L + 1        (la ley de A4 menos el envoltorio)
Kogge–Stone:   14·L + 18                 residuo cero en 9 puntos
empate:        2,5·L² − 9,5·L − 17 = 0  →  L ≈ 5,1: entre 32 y 64 bits
```

**Cada duplicación del ancho cuesta 14 ciclos, siempre.** En la de 2004 cuesta `5·L + 2` y sube.

### 3.3 Integrada a la librería

`src/l1/mapk_suma.c` implementa la misma suma con el contrato de `MAPOLUE_suma_con_dos_auxiliares_c2`:
las mismas cinco columnas que la librería le pasa (dos copias de los operandos, el resultado y dos
auxiliares), en el formato de la librería (bits a paso 2, varias instancias por la distribución
compleja). `src/l1/build.sh` desvía a ella **solo** la llamada de `MAP_S_suma_n`, sobre la copia temporal
de las fuentes; la resta, la multiplicación y la división siguen con la suma de 2004.

En ese formato cuesta `14·L + 26`: los 8 de más son el `a ⊕ b` sin columna propia y la copia final al
resultado. Gana desde 64 bits (110 contra 118 de núcleo) y pierde a 32 (96 contra 86), así que se usa
desde 64 bits y abajo queda la de 2004 (`MAPK_L_MINIMO`).

`bench/compara_ks.sh suma` compila la librería con las dos sumas y corre los mismos casos: acarreos de
punta a punta, cruces de signo, ceros, el caso de la fe de erratas y pseudoaleatorios con signo.

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `c = a + b`, 2004 | 89 | 111 | 138 | 170 | 207 | 249 | 296 | 348 | 405 |
| `c = a + b`, `src/l1/` | 89 | 111 | 138 | **162** | **176** | **190** | **204** | **218** | **232** |
| razón | 1 | 1 | 1 | 1,05× | 1,18× | 1,31× | **1,45×** | 1,60× | **1,75×** |

**540 sumas: 0 resultados distintos de los de 2004, y 0 distintos de `a + b`.** Los ciclos no dependen
del dato en ninguna de las dos.

> **Superado** por `EXP-ARITMETICA-PREFIJOS.md`: la formulación `G`/`K` cuesta `12·L + 24` en la librería
> (148 … 208 en lugar de 162 … 232). La fila `src/l1/` de esta tabla es la de la primera versión y ya no se
> reproduce con el código actual; `tools/reproduce/cifras.py` controla la vigente (grupo `PREF-SUMA`).

### 3.4 Sin la columna `H` (9-nov-2026)

La primera versión guardaba `a ⊕ b` en una columna propia, `H`, para la suma final `S = H ⊕ G[i−1]`. Ahora
`a ⊕ b` se escribe directamente en `S` durante la preparación (las mismas 4 instrucciones que escribían `H`
y `P`) y la suma final invierte `S` en el lugar donde llega acarreo:

| paso | instrucciones |
|---|---:|
| borrar `G` en la celda de arriba (sin acarreo entre palabras) | 2 |
| acarreo de abajo y `S = 0`: marcar `Y` (dos mitades por el bit 0 del desplazamiento) | 6 |
| acarreo de abajo y `S = 1`: `S = 0` (ídem) | 6 |
| marcadas: `S = 1` | 2 |

Los mismos 16 de antes, así que el total sigue en **`14·L + 18`**. La marca `Y` hace falta porque los dos
casos se leen de `S`: sin ella, las celdas que pasan de 0 a 1 en el primer paso se volverían a invertir en el
segundo. Verificado igual que en §3.1 (cero fallas, 2 a 2048 bits) y **profundidad de cadena 1** medida a
8, 512 y 2048 bits. **Usa 6 de las 8 columnas**: quedan dos libres para las operaciones compuestas.

---

## 4. Lo que esto NO dice

- **No toca la multiplicación ni la división.** Tienen su propio árbol de acarreo, ya diferido
  (`MARGEN-ALGORITMICO.md` §1, coeficiente `n·L²` de 0,641; exacto 5/8, `EXP-ESCALADO-ARITMETICO.md` §1.3). El techo de 1,96× que ese documento fijaba para
  todo lo que viniera del lado de la suma **no era un techo** (refutado el 9-nov-2026: una multiplicación con
  carry-save da 3,78× a 512 bits, `EXP-MULTIPLICACION-CARRY-SAVE.md`).
- **Usa 6 de las 8 columnas de la celda**, contra 5 de la suma de 2004 (7 hasta el 9-nov-2026, §3.4). Deja
  dos libres para las operaciones compuestas.
- **Integrado solo en `c = a + b`.** La resta, la multiplicación y la división siguen usando la suma de
  2004 por dentro; cambiarlas es el paso siguiente de `src/`.
- **Necesita la escalera hasta `n/2`.** Con la real de 10 saltos llega a 1024 bits; más arriba el programa
  avisa en vez de dar un resultado mal (`tipo_de_salto_MAP` devuelve 1 en silencio fuera de rango).
- **Ciclos contados, no tiempo.** Igual que todo el proyecto: `f` sigue sin medir.
- **Abajo de 32 bits es peor.** 58 contra 37 a 8 bits. La de 2004 sigue siendo la que conviene ahí.

---

## 5. Las tres capas, separadas

| Capa | Qué corresponde |
|---|---|
| **Patente 2002** | Todo lo que usa este experimento: la celda, la búsqueda, la escritura condicional, la cascada y los saltos potencia de dos. **No agrega mecanismo de hardware.** El algoritmo es Kogge–Stone, 1973 |
| **Medido** | La partición de la suma de 2004 por fase. La profundidad de cadena 1 de ambas sumas. `14·L + 18` con residuo cero. La verificación. La suma integrada a la librería, idéntica en resultados |
| **Hipótesis** | ~~Que una multiplicación reescrita sobre esta suma recupere parte del techo de 1,96×~~ Sin objeto: el techo no existía; con carry-save, 3,78× (`EXP-MULTIPLICACION-CARRY-SAVE.md`) |
| **Proyección** | Ninguna |

---

## 6. Estado

| Ítem | Estado |
|---|---|
| Contar qué instrucciones de la suma suplen la falta de OR | ✅ **Cerrado — ninguna.** El `L²` es prefijo-AND (4/5) y difusión (1/5) |
| Que el `Θ(log²)` sea el precio de no tener OR (`MARGEN-ALGORITMICO.md` §2.2) | ❌ **REFUTADO** — es el precio de recalcular el prefijo en cada nivel |
| Bandas 1,39× / 3-5× por el modo OR | ❌ **Sin objeto** — el OR no es lo que falta |
| Que la celda de 2002 tenga OR | ✅ **Sí, implícito** — escritura condicional, una instrucción |
| Suma en `Θ(log n)` con el hardware de 2002 | ✅ **Medido** — `14·L + 18`, residuo cero, 9 anchos |
| Que el conteo de 2004 esconda cadenas largas en un ciclo | ❌ **REFUTADO** — profundidad 1 en todas las instrucciones |
| Ganancia sobre la multiplicación y la división | ✅ **Medida** en `EXP-ARITMETICA-PREFIJOS.md`: a 2048 bits, 1,54× y 2,26× |
| Liberar la columna `H` | ✅ **Hecho** (9-nov-2026, §3.4) — sin costo: `14·L + 18`, 6 columnas, profundidad 1 |
| Integrar Kogge–Stone a la librería | ✅ **Hecho**: la suma aquí (0 diferencias en 540 sumas); resta, multiplicación, división y raíz en `EXP-ARITMETICA-PREFIJOS.md` |
| Corregir `A4-SCALING.md` §3 (*"the signature of a prefix tree"*) | ✅ **Hecho** — fe de erratas del 8 de noviembre de 2026: la firma es de la suma condicional, no de un árbol de prefijos |

---

## 7. Cómo reproducirlo

```bash
# Kogge–Stone: verifica y cuenta (sale con 1 si algo falla)
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/kogge_stone/ks_suma.cpp /tmp/ks
/tmp/ks 8 16 32 64 128 256 512 1024 2048

# la suma de 2004, por fase, con profundidad de cadena
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/anomaly1024/trace_suma.cpp /tmp/ts
for b in 8 64 512 2048; do SITEOUT=/tmp/ts_$b.txt /tmp/ts $b > /dev/null; done
python3 tools/site_trace/clasifica.py /tmp/ts 8=/tmp/ts_8.txt 64=/tmp/ts_64.txt 512=/tmp/ts_512.txt 2048=/tmp/ts_2048.txt

# profundidad de cadena de Kogge–Stone
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/kogge_stone/ks_suma.cpp /tmp/kst
SITEOUT=/tmp/kst /tmp/kst 512 && awk '{if($5>m)m=$5} END{print "profundidad maxima", m}' /tmp/kst_512.txt
```

`archive/` no se toca: los dos scripts parchean una copia temporal.

---

## 8. Fe de erratas (22-oct-2026)

**La versión del 21 de octubre (`14·L + 16`) tenía un error.** La suma final calculaba `S = H ⊕ C` en dos
pasadas, y la segunda leía de la celda de abajo "**no** hay acarreo" (`¬G`). Para el bit 0 de la
**primera** palabra del bloque, la celda de abajo queda afuera del bloque y la cascada devuelve 0, que en
esa pasada significa "hay acarreo". El resultado salía mal en ese bit cuando `a ⊕ b` lo tenía en 1.

**No lo detectó la verificación** porque la primera palabra siempre era el caso `11…1 + 1`, que tiene ese
bit en 0. Lo detectó la comparación contra la librería de 2004 de §3.3 (`−2⁵⁰ + (2⁵⁰ − 1)` daba `−2`).

**Corrección:** `S = H`, y después se invierte donde llega acarreo, leyendo siempre `G`. Afuera del bloque
`G` vale 0, que es "sin acarreo": correcto. Cuesta **2 instrucciones más**. Las cifras de este documento
ya están corregidas; las conclusiones no cambian (`Θ(log n)`, la partición de la suma de 2004, la
profundidad de cadena 1). El empate con la de 2004 pasa de "32 bits exacto" a "entre 32 y 64 bits".

