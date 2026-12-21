# Dos ideas para bajar ciclos: Karatsuba, y el encadenamiento por OR

**Capa de proyección, sobre mediciones.** 16 de septiembre de 2026
**Perfiles:** `2004` (`docs/history/es/PERFILES.md`)
**Mide:** `docs/history/costo-aritmetico-datos.csv` y los histogramas de `tools/cost/trace_mult.cpp`
y `tools/anomaly1024/trace_suma.cpp`
**Compañero de:** `docs/design/es/COSTO-DEL-CABLEADO.md`, que trata el eje del cableado

> ⚠️ **La idea (2) quedó refutada** por `docs/history/es/EXP-SUMA-SIN-OR.md` (21-oct-2026): el OR ya está
> en la celda de 2002 como escritura condicional, y el `Θ(log²)` se debe a que la suma de 2004 recalcula
> el prefijo en cada nivel, no a la falta de OR. Kogge–Stone con las instrucciones de 2002 suma en
> `Θ(log n)`. Este documento se conserva como registro del razonamiento; ver §2 y §4.

> Dos ideas planteadas el 16-sep-2026: **(1) usar Karatsuba** para números grandes, y **(2) que la celda
> pueda encadenar su coincidencia como OR además de como AND**, lo que bajaría los ciclos de la suma
> con un aumento de circuito insignificante.
>
> **(1) está muerta, y se demuestra con una línea sobre los datos ya medidos.**
> **(2) es la más prometedora de todo lo que hay abierto, y es más grande de lo que parecía: el
> `Θ(log²)` de la suma no es un piso de la arquitectura, es el precio de no tener el OR.**

---

## 1. Karatsuba: no paga nunca en esta máquina

Karatsuba cambia **cuatro** productos de `n` bits por **tres**, más sumas y restas. Conviene solo si
duplicar el ancho más que **triplica** el costo:

```
Karatsuba paga   ⟺   mult(2n) > 3 · mult(n)
```

En una máquina convencional la multiplicación escolar es `Θ(n²)`, así que la razón es **4** y Karatsuba
gana. Acá la multiplicación medida es `Θ(n·log² n)`. La razón, con los números de
`EXP-ESCALADO-ARITMETICO.md`:

| n | mult(n) | mult(2n) | **razón** | Karatsuba: 3·mult(n) + sumas | ¿conviene? |
|---:|---:|---:|---:|---:|---|
| 8 | 521 | 1057 | **2,029** | 2285 | **NO** — 2,16× peor |
| 16 | 1057 | 2263 | **2,141** | 4063 | **NO** — 1,80× peor |
| 32 | 2263 | 4993 | **2,206** | 7881 | **NO** — 1,58× peor |
| 64 | 4993 | 11179 | **2,239** | 16301 | **NO** — 1,46× peor |
| 128 | 11179 | 25173 | **2,252** | 35119 | **NO** — 1,40× peor |
| 256 | 25173 | 56735 | **2,254** | 77391 | **NO** — 1,36× peor |
| 512 | 56735 | 127657 | **2,250** | 172397 | **NO** — 1,35× peor |
| 1024 | 127657 | 286387 | **2,243** | 385513 | **NO** — 1,35× peor |

**La razón es 2,25 y no sube: baja.** Asintóticamente, con `mult ~ n·L²`, la razón tiende a
`2·((L+1)/L)² → 2`. Nunca llega a 3, así que **no hay ancho a partir del cual Karatsuba empiece a
convenir.** No es "todavía no": es nunca.

### 1.1 Y eso es una buena noticia, no una mala

Dicho al revés: **la multiplicación nativa de MAP ya es asintóticamente mejor que Karatsuba.**
`n·log² n` contra `n^1,585`. La razón es que el cuello de Karatsuba —la acumulación de los productos
parciales— acá es **paralela**: las `n` sumas parciales no se pagan una por una, se pagan en el árbol.
Karatsuba es una técnica para ahorrar multiplicaciones cuando multiplicar es caro; acá lo caro no es
multiplicar sino acumular, y ya está resuelto.

> **Para la nota técnica es un argumento fuerte y contraintuitivo:** en esta arquitectura los
> algoritmos subcuadráticos clásicos —Karatsuba, Toom-Cook— son **contraproducentes**, porque compiten
> contra un escolar que ya es casi lineal. Es exactamente el tipo de afirmación que un revisor va a
> querer verificar, y se verifica con la tabla de arriba y una división.

**Lo que sí habría que mirar, y es otra cosa:** las técnicas que reducen el **número de productos
parciales** en vez del número de multiplicaciones — recodificación de Booth, radix-4. Ésas atacan el
51 % de tráfico local de `COSTO-DEL-CABLEADO.md` §1, que es donde está el margen. No están evaluadas.
*(9-nov-2026: ese 51 % está casi todo dentro de las sumas. Lo que bajó la multiplicación fue el carry-save,
3,78× a 512 bits; Booth, con ese esquema, no parece pagar: `EXP-MULTIPLICACION-CARRY-SAVE.md` §4.)*

---

## 2. El encadenamiento por OR: más grande de lo que parecía

> ⚠️ **Corregido el 21-oct-2026 por `docs/history/es/EXP-SUMA-SIN-OR.md`.** El conteo de §2.3 está hecho:
> **ninguna** instrucción de la suma suple un OR. El `L²` es un prefijo-AND recalculado en cada nivel más
> una difusión, y la celda ya tiene el OR implícito en la escritura condicional. Con eso, Kogge–Stone sale
> con las instrucciones de 2002 en `14·L + 18`. El razonamiento de abajo queda como se escribió; se
> actualizaron el cierre de §2.5 y las filas de §3 y §4.

### 2.1 Qué hace hoy la celda

`f_MAP` (`archive/MAP/map2_def.c:615`), rama con acarreo:

```c
if(map_g.p[i+ac].q){            /* la celda de la que viene la cascada */
   if( ((d^(map_g.p[i].d))&M)==0 ) map_g.p[i].q=1;   /* y además coincide acá */
   else                            map_g.p[i].q=0;
}
else map_g.p[i].q=0;
```

Es decir: **`q_i := q_{i+s} AND coincide_i`.** Un encadenamiento **conjuntivo**, y nada más.

### 2.2 Por qué eso obliga a un `Θ(log²)` en vez de `Θ(log)`

El operador de prefijos de un sumador —Kogge-Stone, 1973, que es la estructura que la patente de 2002
ya reivindica— es:

```
(G, P) ∘ (G', P')  =  ( G  OR  (P AND G') ,  P AND P' )
```

**Tiene un OR y un AND.** La celda sabe hacer el `AND`; el `OR` hay que sintetizarlo con instrucciones
adicionales. Y eso se ve en el histograma: instrucciones del árbol (`op7`, escritura con acarreo) por
nivel de salto, con escalera suficiente:

| ancho | s1 | s2 | s3 | s4 | s5 | s6 | s7 | s8 | s9 | s10 | total |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 64 | 22 | 9 | 7 | 4 | 1 | 2 | · | · | · | · | 47 |
| 128 | 27 | 12 | 10 | 7 | 4 | 1 | 2 | · | · | · | 65 |
| 256 | 32 | 15 | 13 | 10 | 7 | 4 | 1 | 2 | · | · | 86 |
| 512 | 37 | 18 | 16 | 13 | 10 | 7 | 4 | 1 | 2 | · | 110 |
| 1024 | 42 | 21 | 19 | 16 | 13 | 10 | 7 | 4 | 1 | 2 | 137 |

**Un árbol de prefijos hace UNA operación por nivel.** Acá cada nivel cuesta varias instrucciones, y
—lo decisivo— **el costo de un mismo nivel crece con el ancho total**: el nivel `s3` cuesta 7, 10, 13,
16, 19 al pasar de 64 a 1024 bits. **Exactamente +3 por duplicación**, en todos los niveles.

> **Ahí está el `L²`.** `L` niveles, y cada nivel cuesta del orden de `3·L`. El `Θ(log²)` de la suma
> **no es una propiedad de la arquitectura: es el precio de emular un operador de prefijos con una
> celda que solo sabe encadenar conjuntivamente.**

Eso corrige lo que veníamos diciendo. El `2,5·L²` con residuo cero es una **medición** impecable de
*esta implementación*; no es una cota inferior del diseño.

### 2.3 Cuánto se ganaría, con la incertidumbre puesta

Dos escenarios, y no se puede elegir entre ellos sin leer el algoritmo:

| escenario | qué supone | suma de 512 bits | ganancia |
|---|---|---:|---:|
| **conservador** | solo el árbol (`op7`) colapsa a ~1 instrucción por nivel; el resto queda igual | 296 → **~213** | **1,39×** |
| **optimista** | la suma entera pasa a `Θ(L)`, porque el tráfico local también existe para suplir el OR | 296 → **~60-90** | **3-5×** |

El `resto` —las 186 instrucciones de 512 bits que no son `op7`— **también crece cuadráticamente**
(123, 142, 163, 186, 211 al duplicar: segundas diferencias = 2). Si esa parte está ahí para sintetizar
la disyunción, se va con el OR y el escenario es el optimista. Si está ahí por otra cosa —alineación,
enmascarado, manejo de la línea auxiliar— se queda y el escenario es el conservador.

> **Lo que decide es contable, no opinable: hay que identificar en `Ap/mapfap.c` qué instrucciones
> existen únicamente para suplir la falta de un encadenamiento disyuntivo.** Es leer una función, no
> correr un experimento. Es el paso siguiente más barato y el de mayor palanca de todo lo que hay
> abierto.

Y si da el escenario optimista, se lleva por delante todo lo demás: **la suma en `Θ(log)` cambia la
multiplicación, la división y todo lo que se construye encima.** No hay ninguna otra idea abierta
con ese alcance.

### 2.4 Sobre el costo de circuito

Lo de *"el aumento del circuito es insignificante"* es plausible pero **no está verificado acá y no se
puede verificar en el simulador**: una compuerta OR por celda contra un arreglo de celdas que ya tienen
memoria, comparador y lógica de acarreo. Suena a fracción de un por ciento. Pero es una afirmación de
silicio y necesita una síntesis, igual que los tres números de `COSTO-DEL-CABLEADO.md` §4.

### 2.5 Novedad: qué está descartado y qué no

**Hay que separar dos cosas que se venían tratando como una.**

Lo que está cerrado es la **consulta asociativa por OR**: `any-match(P) = ¬all-match(¬P)` por De Morgan,
verificado exhaustivamente sobre 44 consultas mixtas, **ahorro máximo 1 ciclo por consulta**. Cota
dura, y la demostración de De Morgan es literalmente el argumento de obviedad. Eso sigue muerto.

**Lo de acá es otra cosa:** no es responder una consulta, es **ejecutar el operador de prefijos en una
instrucción**. La equivalencia de De Morgan no lo salva, porque el problema no es *poder calcular* la
disyunción —siempre se pudo— sino **cuántas instrucciones cuesta**, y la reescritura por De Morgan
cuesta instrucciones. Es justamente la diferencia entre `Θ(log²)` y `Θ(log)`.

Y el orden correcto es el mismo de siempre en este proyecto: **primero medir el beneficio**. El conteo de
§2.3 decide si el OR vale `20-30 %` de una operación o cambia el orden de la suma.

> **Cerrado en `docs/history/es/EXP-SUMA-SIN-OR.md`:** el conteo da que ningún ciclo de la suma suple un OR,
> y que el OR ya está en la celda como escritura condicional. El modo OR no es lo que separa `log²` de
> `log`.

---

## 3. Las tres capas, separadas

| Capa | Qué corresponde |
|---|---|
| **Patente 2002** | La cadena en cascada en los dos sentidos y la estructura de prefijos. El encadenamiento **conjuntivo** es lo que el código de 2004 implementa; si el modo disyuntivo está o no en la reivindicación **hay que leerlo en el expediente**, no asumirlo |
| **Medido** | La razón `mult(2n)/mult(n) = 2,25` y que no sube. El histograma del árbol por nivel, y el `+3 por duplicación` en cada nivel. El crecimiento cuadrático de la parte no-árbol |
| **Hipótesis** | Que el tráfico local de la suma exista para suplir el OR. Es lo que separa 1,39× de 3-5×, y es **contable en el código** |
| **Proyección** | Que el costo de circuito de un modo OR sea insignificante |

---

## 4. Estado

| Ítem | Estado |
|---|---|
| Karatsuba para números grandes | ❌ **DESCARTADO, medido.** Requiere razón > 3; la medida es 2,25 y **baja**. Peor en los 8 anchos, entre 1,35× y 2,16× |
| Que exista un ancho donde Karatsuba empiece a convenir | ❌ **REFUTADO** — la razón tiende a 2, nunca a 3 |
| Que la multiplicación nativa gane a Karatsuba asintóticamente | ✅ **Cerrado** — `n·log² n` contra `n^1,585`. Argumento fuerte para la nota técnica |
| Booth / radix-4 (reducir productos parciales, no multiplicaciones) | ⬜ **Sin evaluar**; con carry-save (`EXP-MULTIPLICACION-CARRY-SAVE.md`, 3,78× a 512 bits) el término que crece es la difusión, y Booth la aumenta (§4 de ese documento) |
| Que la celda encadene solo conjuntivamente | ✅ **Cerrado** — `q_i := q_{i+s} AND coincide_i`, `map2_def.c:615` |
| Que el `Θ(log²)` de la suma sea un piso de la arquitectura | ❌ **REFUTADO** — Kogge–Stone con las instrucciones de 2002 da `14·L + 18` (`EXP-SUMA-SIN-OR.md`). La causa **no** es la falta de OR, como decía esta fila: es el prefijo recalculado en cada nivel |
| Ganancia del encadenamiento por OR | ❌ **Sin objeto** — el OR ya existe como escritura condicional (`EXP-SUMA-SIN-OR.md` §2) |
| Contar en `Ap/mapfap.c` qué instrucciones suplen la falta de OR | ✅ **Cerrado — ninguna** (`EXP-SUMA-SIN-OR.md` §1) |
| Que el aumento de circuito del modo OR sea insignificante | ⬜ **ABIERTO** — afirmación de silicio, no verificable en el simulador |
| Que la consulta asociativa por OR esté descartada | ✅ **Sigue descartada** — De Morgan, 1 ciclo por consulta, cota dura. **Alcance: consultas.** No cubre el operador de prefijos |
| Si el modo disyuntivo está en la reivindicación de 2002 | ➖ **Sin objeto** — el modo OR quedó descartado (`EXP-SUMA-SIN-OR.md`) |
