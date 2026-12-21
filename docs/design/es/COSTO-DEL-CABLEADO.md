# Dónde está el margen: algoritmo, suma, o cableado

**Capa de proyección, sobre mediciones.** 16 de septiembre de 2026
**Perfiles:** `2004` (`docs/history/es/PERFILES.md`)
**Mide:** `docs/history/costo-aritmetico-datos.csv` y las corridas de presupuesto de §3
**No mide:** nada de silicio. El modelo de largo de cable de §3 es un **modelo declarado**, no una medición.

> Esto contesta tres intuiciones planteadas el 16-sep-2026: (a) que el algoritmo de multiplicación
> tiene bastante para optimizar por su cuenta; (b) que al tener margen la suma, la multiplicación se
> achica sola; (c) que del lado del cableado hay margen pero hace falta un estudio de presupuesto.
> *Fe de erratas (9-nov-2026, `EXP-MULTIPLICACION-CARRY-SAVE.md` §5): §1 leyó mal su propio conteo y el
> "techo duro" de §2 no existe. El 79 % de las instrucciones sin cascada de la multiplicación está dentro de
> las rutinas de suma; una multiplicación con carry-save es 3,78× más rápida a 512 bits.*
>
> **(a) se confirma y se cuantifica. (b) tiene un techo duro en 1,96×. (c) es donde está el margen
> grande, y la tabla ya se puede armar con lo medido.**

---

## 1. El algoritmo de multiplicación: la mitad del costo no toca la cascada

El bit 1 del código de operación es *"analiza el acarreo"*. Sin ese bit la instrucción **no usa el
cableado en cascada en absoluto** — el campo de salto es irrelevante para ella. El histograma de
`tools/cost/trace_mult.cpp` parte los ciclos al uno, así que la separación es exacta:

| ancho | total | **sin cascada** | con cascada | % sin cascada |
|---:|---:|---:|---:|---:|
| 64 | 4993 | **2720** | 2273 | **54,5 %** |
| 256 | 25173 | **13208** | 11965 | **52,5 %** |
| 512 | 57250 | **29276** | 27974 | **51,1 %** |

**Más de la mitad de la multiplicación es tráfico local**: desplazar, enmascarar, seleccionar el bit
del multiplicador, escribir el producto parcial. Ni el árbol de acarreo ni el cableado ni la ley de la
suma tocan ese 51 %.

> ⚠️ **Corregido el 9-nov-2026.** El conteo es correcto; la lectura no. Repartidas por la función que las
> emite, **23.199 de esas 29.276 instrucciones están en las rutinas de suma** (el incremento del acarreo y
> la suma de 4 bits): una suma también busca y escribe sin cascada. Desplazar, seleccionar el bit y el
> cuerpo de la multiplicación son unas 6.000 (`EXP-MULTIPLICACION-CARRY-SAVE.md` §1).

Puesto por producto parcial, que es la unidad en la que se piensa un multiplicador:

| ancho | instrucciones locales por bit del multiplicador |
|---:|---:|
| 64 | 42,5 |
| 256 | 51,6 |
| 512 | 57,2 |

**Ése es el blanco.** Cincuenta y siete instrucciones locales por bit del multiplicador es mucho, y
crece con el ancho — o sea que no es un costo fijo de preparación sino algo que escala. Bajarlo a la
mitad recortaría la multiplicación un **25 %**, y no necesita ni un cable más ni un ciclo menos en la
suma.

> **La intuición (a) queda confirmada, y con el número puesto: el margen algorítmico es del orden del
> 51 % del costo, y es territorio exclusivo del algoritmo.**

Dos aclaraciones, para no salir a buscar en el lugar equivocado:

- **El árbol de acarreo del multiplicador ya no es ingenuo.** El coeficiente del término `n·L²` medido
  es **0,641** (exacto: **5/8**, `EXP-ESCALADO-ARITMETICO.md` §1.3), contra el `2,5·L²` de una suma completa. Si la multiplicación fueran `n` sumas
  completas encadenadas, ese coeficiente tendría que ser ~2,5. Es una cuarta parte, así que el acarreo
  ya está diferido o guardado en la mayoría de los pasos. **No esperar un 4× de ahí.**
- **El sobrecosto de la capa C++ ya no está.** Los ~60 ciclos por llamada de la librería se pagan una
  vez por multiplicación, no por producto parcial: son el **1,2 %** del total a 64 bits. Ese margen,
  el de *"citar el microcódigo y no la librería"*, **ya está gastado** en la multiplicación.

---

## 2. El techo duro de todo lo que venga del lado de la suma y del cableado

La intuición (b) va en la dirección correcta pero tiene una cota que conviene tener escrita antes de
invertir tiempo ahí. Como el 51 % de la multiplicación no toca la cascada:

| ancho | mult medida | si el árbol de acarreo fuera **gratis** | aceleración máxima |
|---:|---:|---:|---:|
| 64 | 4993 | 2720 | **1,84×** |
| 256 | 25173 | 13208 | **1,91×** |
| 512 | 57250 | 29276 | **1,96×** |

**Con el árbol de acarreo a costo cero —cableado infinito y suma perfecta— la multiplicación se achica
menos de 2×.** Y eso es la cota absoluta, no una estimación: es el conteo de instrucciones que no
usan la cascada.

> ❌ **REFUTADO el 9-nov-2026.** La cota suponía que las instrucciones sin cascada no cambian cuando
> cambia la suma, y el 79 % de ellas son de la suma (§1). Una multiplicación con carry-save, escrita con
> las instrucciones de 2002, cuesta 15.006 a 512 bits: **3,78×**, el doble de la "cota"
> (`EXP-MULTIPLICACION-CARRY-SAVE.md`; con cascadas simétricas, desde el 1-dic-2026, 17.054: **3,33×**, ver la fe de
> erratas de ese documento). Lo que sigue en esta sección queda como estaba, para registro.

> **La suma no apalanca hacia arriba: se diluye.** Precisamente porque la multiplicación es mitad
> tráfico local, mejorar la suma le llega amortiguado.

Eso no dice que no valga la pena — un 1,5× real sería excelente — dice **con qué comparar el
esfuerzo**. Y tiene un corolario que se usa en §3 y que juega a favor: si la multiplicación es la
operación menos sensible al árbol de acarreo, es también **la que mejor tolera un cableado barato**.

---

## 3. El presupuesto de cableado

### 3.1 El modelo de costo del cableado, declarado

**Esto es un modelo, no una medición.** El nivel `j` de la escalera conecta cada celda con la que está
`2^j` más allá: **`m` cables de largo `2^j`** en un arreglo de `m` celdas. Largo total de cable de una
escalera que llega hasta `S = 2^J`:

```
largo(S)  ∝  m · (1 + 2 + 4 + … + S)  =  m · (2S − 1)
```

De ahí sale lo único que hace falta entender: **cada nivel que se agrega arriba duplica el largo total
de cable de la escalera.** El nivel de más arriba, solo, es la mitad de todo el cableado paralelo.

El modelo es conservador en el sentido que importa: en silicio un cable largo cuesta **más** que lineal
en su largo (repetidores, buffers). Todo lo que el modelo subestima empeora los niveles de arriba, que son
los que el modelo ya señala como caros.

### 3.2 La tabla, con lo medido

Operandos de **512 bits**. Referencia: la escalera completa que la multiplicación necesita, salto
máximo **1024** (`2n`, por `EXP-ESCALADO-ARITMETICO.md` §3).

| salto máx | **largo de cable** | suma | resta | mult | div |
|---:|---:|---:|---:|---:|---:|
| 1024 | 100 % | 296 | 344 | 56735 | 329987 |
| 512 | **50 %** | 296 (—) | 344 (—) | 57250 (**+0,9 %**) | 331014 (+0,3 %) |
| 256 | **25 %** | 308 (+4,1 %) | 356 (+3,5 %) | 58804 (**+3,6 %**) | 335160 (+1,6 %) |
| 128 | **12,5 %** | 333 (+12,5 %) | 383 (+11,3 %) | 62558 (**+10,3 %**) | 348580 (+5,6 %) |
| 64 | **6,2 %** | 387 (+30,7 %) | 443 (+28,8 %) | 71096 (+25,3 %) | 383620 (+16,3 %) |
| 32 | **3,1 %** | 502 (+69,6 %) | 572 (+66,3 %) | 89586 (+57,9 %) | 464972 (+40,9 %) |
| 16 | **1,5 %** | 742 (+151 %) | 842 (+145 %) | 128364 (+126 %) | 642020 (+95 %) |
| 8 | **0,7 %** | 1235 (+317 %) | 1397 (+306 %) | 208102 (+267 %) | 1013532 (+207 %) |

Lo mismo con operandos de **256 bits**, para ver que la forma no depende del ancho:

| salto máx | largo de cable | suma | resta | mult | div |
|---:|---:|---:|---:|---:|---:|
| 512 | 100 % | 249 | 293 | 25173 | 137973 |
| 256 | 50 % | 249 (—) | 293 (—) | 25432 (+1,0 %) | 138488 (+0,4 %) |
| 128 | 25 % | 261 (+4,8 %) | 305 (+4,1 %) | 26218 (+4,2 %) | 140586 (+1,9 %) |
| 64 | 12,4 % | 286 (+14,9 %) | 332 (+13,3 %) | 28116 (+11,7 %) | 147350 (+6,8 %) |
| 32 | 6,2 % | 340 (+36,5 %) | 392 (+33,8 %) | 32430 (+28,8 %) | 164982 (+19,6 %) |

### 3.3 Lo que la tabla dice

**El margen está acá, y es grande.**

1. **El nivel de más arriba es casi regalado.** Es la **mitad** de todo el cableado paralelo y compra
   **0,9 %** en la multiplicación. Fabricar alcance `2n` en vez de `n` es duplicar el cableado para
   ganar menos del 1 %.
2. **Un octavo del cableado cuesta un 10 %.** Salto máximo 128 para operandos de 512 bits: **12,5 %
   del largo de cable, +10,3 % de ciclos.** Si el cable pesa más de un 12 % del área, el cambio se
   paga solo.
3. **La rodilla está entre 64 y 128**, o sea entre `n/8` y `n/4` de alcance. Abajo de ahí el costo en
   ciclos se dispara: de 128 a 64 el cable cae a la mitad pero los ciclos suben 15 puntos más.
4. **La multiplicación es la que mejor tolera el recorte, y la división más todavía** — +0,9 % y +0,3 %
   contra +4,1 % de la suma en el primer recorte. Es el corolario de §2: mitad del costo es local, así
   que el cableado le llega amortiguado. **Si la carga está dominada por multiplicaciones y divisiones
   —que es el caso de la precisión arbitraria— la escalera se dimensiona más barata que si se
   la dimensionara mirando la suma.**
5. **La suma es la que paga el recorte, y es la operación barata.** Hay una asimetría útil: lo que
   duele recortar es lo que cuesta 296 ciclos, no lo que cuesta 56.735.

### 3.4 Una regla de diseño que sale medida: no saltear niveles, truncar arriba

El espacio de diseño parece de dos dimensiones —cuáles saltos y cuántos— pero se reduce a una.
La escalera de potencias de cuatro `{1,4,16,64,256}` tiene largo de cable `341`; una escalera completa
truncada en 128 tiene largo `255`, **menos cable**. A 256 bits de operando:

| escalera | largo de cable | suma |
|---|---:|---:|
| `{1,4,16,64,256}` potencias de cuatro | 341 | **302** |
| `{1,2,4,…,128}` completa truncada | **255** | **261** |

**Menos cable y menos ciclos.** Saltear niveles queda estrictamente dominado: la descomposición greedy
necesita dos saltos para cubrir una distancia `2^impar`, y ese sobrecosto aparece **en todos los
anchos**, incluso muy por debajo del techo (`EXP-ANOMALIA-1024.md` §7.2).

*Con la forma cerrada de `EXP-ANOMALIA-1024.md` §7.3 (9-nov-2026) esto se ve para cualquier escalera: la
escalera entra solo por la descomposición greedy de los recorridos y por el desplazamiento de ancho
completo, que en la librería de 2004 **solo usa potencias de dos**. Una escalera sin potencias de dos (de
3, 5 o 7) cuesta 55 veces más a 4.096 bits; con la mitad de los niveles (`{1,4,16,…,4096}`), un 25 % más.*

> **El estudio de presupuesto es de un solo parámetro: `J`, la altura de la escalera.** Y su curva de
> costo ya está medida. Eso simplifica mucho el estudio que falta.

### 3.5 La pregunta invertida: **el óptimo casi no depende del dato que falta**

En 2002 el estudio no se pudo cerrar porque faltaban los números de silicio. **No hacen falta.**
En vez de preguntar *"¿cuánto cuesta el cable?"*, se pregunta *"¿qué tendría que costar para que
convenga cada altura?"*, y queda **un solo parámetro**:

> **`φ` = la fracción del área total que ocuparía el cableado con la escalera completa.**

Con eso, el rendimiento por área es `1 / (ciclos(S) · [(1−φ) + φ·largo(S)])`, y el óptimo sobre `S`
sale de la tabla ya medida. Operandos de 512 bits:

| φ con escalera completa | altura óptima (mult) | ganancia contra la escalera completa | óptima (suma) |
|---:|---:|---:|---:|
| 5 % | 512 | +2 % | 512 |
| 10 % | 512 | +4 % | 512 |
| 20 % | **256** | +14 % | 256 |
| 30 % | **256** | +25 % | 256 |
| 40 % | **128** | +40 % | 256 |
| 50 % | **128** | +61 % | 128 |
| 60 % | **128** | +91 % | 128 |
| 70 % | **128** | +134 % | 128 |
| 80 % | 64 | +220 % | 64 |

**Lo importante de esta tabla no son los números: es que el óptimo casi no se mueve.** Para cualquier
`φ` entre 20 % y 70 % —un rango enorme, que cubre cualquier incertidumbre razonable sobre el costo del
cable— la respuesta es **128 o 256**, o sea entre `n/4` y `n/2` de alcance para operandos de 512 bits.

Y coincide para la suma y para la multiplicación en casi todo el rango, así que **no hay conflicto de
dimensionamiento entre operaciones**.

> **Ésa es la decisión robusta:** la elección de cableado **no depende del dato que no se tiene**. No
> hace falta un estudio de silicio para elegir la altura de la escalera; hace falta uno para saber
> *cuánto* se gana, que es otra pregunta y menos urgente.

La tabla cruda de la que sale, por si conviene rehacer la cuenta con otro objetivo:

| salto máx | largo de cable | ciclos (mult) | ciclos × área, φ=30 % | φ=50 % | φ=70 % |
|---:|---:|---:|---:|---:|---:|
| 8 | 0,7 % | 208102 | 146.129 | 104.813 | 63.498 |
| 16 | 1,5 % | 128364 | 90.438 | 65.154 | 39.870 |
| 32 | 3,1 % | 89586 | 63.537 | 46.172 | 28.806 |
| 64 | 6,2 % | 71096 | 51.090 | 37.753 | 24.416 |
| 128 | 12,5 % | 62558 | 46.129 | **35.176** | **24.223** |
| 256 | 25,0 % | 58804 | **45.567** | 36.742 | 27.917 |
| 512 | 50,0 % | 57250 | 48.658 | 42.931 | 37.203 |
| 1024 | 100,0 % | 56735 | 56.735 | 56.735 | 56.735 |

Dos salvedades que van con la tabla: el objetivo elegido es **rendimiento por área**, y si el objetivo
fuera energía la conclusión se corre **hacia escaleras más cortas todavía** (los cables largos también
dominan el consumo, no solo el área); y `φ` es del cableado **paralelo**, que es el caro — el cableado
en serie de la cadena logarítmica es O(log m) cables y no entra en esta cuenta.

### 3.6 El ancho eficiente, declarado (9-nov-2026)

Una máquina con escalera de salto máximo `S` celdas tiene **tres anchos** que conviene declarar por
separado, porque una escalera elegida para un ancho se degrada en otro:

| ancho | qué es | con la escalera real (`S = 512`) |
|---|---|---|
| **exacto** | hasta dónde cada operación cumple su ley exacta (la de la escalera completa) | suma y resta: `S` = **512 bits**; multiplicación y división: `S/2` = **256** (piden alcance `2n`, `EXP-ESCALADO-ARITMETICO.md` §3) |
| **eficiente** | hasta dónde conviene correrla: sobrecosto de un dígito, y donde cae el óptimo de §3.5 (`n = 2S … 4S`) | **2.048 bits**: +9,1 % la suma, +8,1 % la multiplicación, +4,1 % la división |
| **máximo** | hasta dónde da resultados correctos | **el del bloque**: la escalera no limita el ancho, solo lo encarece (correcto hasta 32.768 bits, `EXP-ANOMALIA-1024.md` §6) |

Medido con la escalera real contra la completa, que para la multiplicación y la división llega a `2n`
celdas (simulador rápido; grupo `ANCHO-EFICIENTE` de `cifras.py`; hasta 2.048 bits,
`docs/history/costo-aritmetico-datos.csv`):

| bits | `n/S` | suma | resta | mult | div |
|---:|---:|---:|---:|---:|---:|
| 512 | 1 | 296 (—) | 344 (—) | 57.250 (+0,9 %) | 331.014 (+0,3 %) |
| 1.024 | 2 | 360 (+3,4 %) | 412 (+3,0 %) | 131.774 (+3,2 %) | 788.806 (+1,3 %) |
| 2.048 | 4 | 442 (+9,1 %) | 500 (+8,5 %) | 309.490 (+8,1 %) | 1.888.704 (+4,1 %) |
| 4.096 | 8 | 558 (+19,5 %) | 626 (+18,8 %) | 754.006 (+17,8 %) | 4.612.782 (+10,2 %) |
| 8.192 | 16 | 740 (+38,6 %) | 826 (+38,1 %) | 1.946.138 (+36,5 %) | 11.715.716 (+22,4 %) |

**Arriba del ancho exacto, el sobrecosto se duplica, más o menos, con cada duplicación del ancho**, en las
cuatro operaciones: es la población clavada en el salto máximo, que se duplica por nivel ausente
(`EXP-ANOMALIA-1024.md` §3.2). Para la suma es exacto: `16·(2ᵏ − 1) − 1,5k² − 2,5k` ciclos sobre la ley, con
`k = log₂(n/S)`, y para cualquier escalera, `EXP-ANOMALIA-1024.md` §7.3.

**El porcentaje depende de `n/S` y también de `n`.** A 512 bits, `n/S = 4` (salto máximo 128) cuesta +10,3 %
en la multiplicación (§3.2); a 2.048 bits, con `S = 512`, +8,1 %. La ley crece con el ancho y el exceso de
cada nivel ausente no, así que con operandos más grandes el mismo cociente pesa un poco menos. Por eso la
tabla se declara **por escalera**, no como una regla de `n/S` solo.

> **La declaración para la nota técnica:** *escalera de salto máximo 512 celdas; ancho exacto 512 bits
> (suma y resta) y 256 (multiplicación y división); ancho eficiente 2.048 bits, con sobrecosto de hasta
> +9 %; arriba de eso, el sobrecosto se duplica por cada duplicación del ancho; ancho máximo, el del
> bloque.* Una escalera elegida mirando 512 bits corre 4.096 bits un 18-20 % más lenta que la completa, y
> 8.192 un 36-39 % (la división, más o menos la mitad).

---

## 4. Lo que el estudio todavía necesita — y no sale del simulador

La tabla de §3.2 da el eje de los ciclos. Falta el otro eje, y **ninguno de los tres números sale de
acá**:

| falta | qué es | de dónde sale |
|---|---|---|
| área por celda | 8 bits de memoria + comparador + lógica de acarreo, en el nodo elegido | biblioteca de celdas / síntesis |
| área por cable, por largo | incluyendo repetidores; es superlineal | reglas de trazado del nodo |
| mezcla de la carga | qué fracción son multiplicaciones, divisiones, sumas | la aplicación, no la máquina |

Con esos tres, la tabla de §3.2 se convierte en una sola curva con un mínimo, y se sabe **cuánto** se
gana. Pero §3.5 muestra que para **elegir la altura** no hacen falta: el óptimo es el mismo en todo el
rango plausible de `φ`. Lo que falta cuantifica la ganancia, no cambia la decisión.

⚠️ **Y una salvedad de las de declarar antes de que la encuentren:** truncar la escalera no es gratis
fuera de los ciclos. El exceso crece geométricamente con los niveles que faltan (`16·(2ᵏ−1) − 1,5k² −
2,5k` en la suma, `EXP-ANOMALIA-1024.md` §5), así que una escalera elegida para `n = 512` se degrada
rápido si después se corren operandos de 4096. Una máquina de precisión arbitraria **tiene que declarar
su ancho eficiente**, no solo su ancho máximo: declarado en §3.6.

---

## 5. Las tres capas, separadas

| Capa | Qué corresponde |
|---|---|
| **Patente 2002** | La escalera de saltos en cascada y los tamaños potencia de dos están en la reivindicación. Este documento **no agrega mecanismo**: elige un parámetro de algo ya reivindicado |
| **Medido** | La partición de la multiplicación en 51 % local / 49 % cascada. Las instrucciones locales por bit del multiplicador. Las dos tablas de §3.2 (ciclos contra altura de escalera). La dominancia de la escalera truncada sobre la de potencias de cuatro |
| **Hipótesis** | Que el largo de cable de la escalera sea `m·(2S−1)`. Es geometría directa del esquema, pero no está verificado contra un trazado |
| **Proyección** | Todo lo de §3.3 y §4: dónde conviene poner `J`, y que el nivel de arriba no se pague |

---

## 6. Estado

| Ítem | Estado |
|---|---|
| Margen algorítmico de la multiplicación | ✅ **Cuantificado — 51 % del costo no toca la cascada**; corregido el 9-nov-2026: el 79 % de eso está dentro de las sumas, no es tráfico local |
| Que el árbol de acarreo del multiplicador sea ingenuo (`n` sumas completas) | ❌ **REFUTADO** — coeficiente `n·L²` medido 0,641 (exacto 5/8) contra 2,5 de una suma. Ya está diferido. No esperar 4× de ahí |
| Que quede margen del sobrecosto de la librería en la multiplicación | ❌ **REFUTADO** — 1,2 % del total. Ese margen ya está gastado |
| Techo de todo lo que venga de la suma y del cableado | ❌ **REFUTADO** (9-nov-2026) — la "cota" de 1,96× suponía que el tráfico local no depende de la suma; el carry-save da **3,78×** a 512 bits (`EXP-MULTIPLICACION-CARRY-SAVE.md`) |
| Curva de ciclos contra altura de escalera, 4 operaciones, 2 anchos | ✅ **Cerrado** — §3.2, 8 alturas medidas |
| Que el nivel de más arriba valga su costo | ❌ **NO lo vale** — es el 50 % del cable y compra 0,9 % |
| Regla "no saltear niveles, truncar arriba" | ✅ **Cerrado** — la escalera de potencias de cuatro usa más cable y da más ciclos |
| Dimensión del espacio de diseño de la escalera | ✅ **Cerrado — uno: la altura `J`** |
| Área por celda en un nodo concreto | ⬜ **ABIERTO** — no sale del simulador |
| Área por cable según largo, con repetidores | ⬜ **ABIERTO** — no sale del simulador |
| Mezcla de la carga de trabajo | ⬜ **ABIERTO** — es una decisión de aplicación, no una medición |
| Elegir la altura de la escalera | ✅ **Se puede decidir YA** — §3.5: para cualquier `φ` entre 20 % y 70 % el óptimo es `n/4`…`n/2` de alcance. **La decisión es robusta al dato que falta** |
| Cuánto se gana exactamente | ⬜ **ABIERTO** — eso sí necesita los tres números de silicio. Es otra pregunta, y menos urgente |
| Reducir el tráfico local del multiplicador | ✅ **Hecho como prototipo** (9-nov-2026, `EXP-MULTIPLICACION-CARRY-SAVE.md`): carry-save, `n·L + 20n + 14L + 32`, 3,78× a 512 bits y 4,50× a 2.048 sobre 2004. Integrado a la librería (§7 de ese documento): 3,11× y 3,76×. **Con cascadas simétricas** (1-dic-2026, fe de erratas de ese documento): `n·L + 24n + 14L + 32`, 3,33× y 3,99×; en la librería, 2,73× y 3,32× |
| Declarar el "ancho eficiente" además del ancho máximo | ✅ **Hecho** (9-nov-2026, §3.6) — exacto 512 / 256, eficiente 2.048 (hasta +9 %), máximo el del bloque; a 4.096 bits la escalera real cuesta +18-20 %, a 8.192 +36-39 % |

---

## 7. Cómo reproducir la tabla de presupuesto

```bash
for n in 4 5 6 7 8 9 10 11 12 13; do
  NSALTOS=$n bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/bud_$n
  echo "salto maximo $((1<<(n-1)))"
  /tmp/bud_$n 256 512
done

# la particion local / cascada
bash tools/anomaly1024/build_trace.sh tools/cost/trace_mult.cpp /tmp/trm
/tmp/trm 64 256 512
# sumar los totales de op0 y op1 (bit 1 en cero = no analiza acarreo = no toca la cascada)
```
