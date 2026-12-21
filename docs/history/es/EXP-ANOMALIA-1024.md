# La anomalía de ≥1024 bits — RESUELTA: es la descomposición greedy del recorrido

**Capa de evidencia — experimento cerrado.** 15 de septiembre de 2026
**Perfiles:** `2004` (`docs/history/es/PERFILES.md`)
**Sustituye** al borrador `anomalia-1024.md` del 15-sep-2026, cuyo modelo quedó refutado (§2)
**Datos crudos:** `docs/history/anomalia-1024-datos.csv` · **Herramientas:** `tools/anomaly1024/`

---

## 0. El resultado, en cinco líneas

1. El quiebre de la ley `Θ(log² n)` **no es un límite del método**: es el **salto máximo configurado**.
2. El mecanismo está en el código y ahora está **contado**, no supuesto: `MAP_busca_maximo_salto_en_cascada`
   descompone cada recorrido en el mayor salto disponible, de forma **greedy**. Pasado el salto máximo,
   el recorrido se serializa y la población de instrucciones clavadas en el salto máximo **se duplica
   en cada nivel ausente**.
3. **Se produce a demanda.** Truncando la escalera, el quiebre aparece exactamente en
   `bits = 2 × salto_máximo`, en los 7 anchos que se eligieron.
4. **La predicción se escribió antes de correr y acertó al ciclo en tres anchos nuevos:**
   4096 → 558, 8192 → 740, 16384 → 1052.
5. **El salto indexa celdas**, y la suma usa como salto máximo el ancho del operando en celdas:
   **una celda de alcance por bit de ancho** (§7.1). El enunciado de hardware se puede escribir en
   cantidad de cableado, sin factores de conversión pendientes.

**El ítem deja de ser bloqueante para publicar.** Pasa a ser el modelo de costo parametrizado que
`MAP-ALCANCE-CONSTRUCCION.md` pide del lado hardware.

---

## 1. El dato, sin interpretar

Suma de punto fijo `c = a + b`, resultado verificado (`7+5 == 12`) en cada ancho. Ciclos de
`clock_1`. Configuración `conf/cmap.h` = `SIS_MAP_8_POTENCIA_DE_DOS_10`: 8 bits por celda,
escalera de saltos `{1,2,4,…,512}`.

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 | 4096 | 8192 | 16384 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| ciclos | 89 | 111 | 138 | 170 | 207 | 249 | 296 | **360** | **442** | **558** | **740** | **1052** |

Ley ajustada sobre el tramo limpio, con `L = log₂(bits)`:

```
ley(L) = 2,5·L² + 4,5·L + 53
```

**Residuo exactamente cero de 8 a 512 bits.** Arriba de 512 el residuo es `+12, +37, +91, +206, +446`.

---

## 2. Lo primero que hay que corregir: el techo no son 6 niveles de celdas

El borrador anterior decía que el techo estaba en *"6 niveles = 64 celdas = 512 bits"*. **Eso es
falso, y se verifica leyendo el encabezado.** `archive/MAP/conf/cmap.h` declara:

```c
#define CANTIDAD_DE_SALTOS_MAP   10
#define SALTO1_MAP 1  … SALTO10_MAP 512     /* SALTO11..16 quedan definidos pero no se usan */
#define CANTIDAD_DE_BITS_MAP      8
```

Son **10 niveles**, no 6, y la escalera llega a **512**. Coincide con
`{"SIS_MAP_8_POTENCIA_DE_DOS_10", 6, 8, 10, 0, {1,2,4,…,512}}` de `archive/MAP/pfsv/sis_map2.c`,
que es lo que `repro/build.sh` compila. El número 512 del borrador estaba bien; el razonamiento que
lo producía, no.

**Y el techo no se mueve con los bits por celda.** Control directo: la misma corrida con
`CANTIDAD_DE_BITS_MAP = 16` da la serie **byte-idéntica** — 89, 111, …, 360, 442, 558. El quiebre
sigue cayendo en 1024 bits de operando.

> Corolario que no se buscaba: **el costo en ciclos de la suma no depende de los bits por celda.**
> Coincide con A1 (una instrucción = un ciclo, independiente de la cantidad de celdas).

La unidad del salto es la **celda** —está en `f_MAP`, §7.1— y la relación con el ancho del operando
es **una celda de alcance por bit de ancho**. Los bits de una celda no son más bits del mismo número:
son **variables distintas** (operando, auxiliar, resultado) en la misma rodaja, y por eso agregarle
bits a la celda no cambia nada del alcance que la suma necesita.

*(Con `CANTIDAD_DE_BITS_MAP = 4` el resultado sale mal —`MAL` en el verificador `7+5==12`— igual que
con el `cmap.h` básico. La librería solo es correcta con 8 o 16 bits por celda. Declarado, no
investigado: no hace falta para esta pregunta.)*

---

## 3. El mecanismo, en el código y contado

### 3.1 La rama que serializa

`archive/MAP/Ap/mapext.c:36` — `MAP_busca_maximo_salto_en_cascada` recorre la escalera **de arriba
hacia abajo** y devuelve el primer salto que no se pasa:

```c
for(i=CANTIDAD_DE_SALTOS_MAP-1;i>=0;i--){
 aux1=TIPO_DE_SALTO_MAP(i);
 if(dif>=aux1) break;          /* el mayor salto que cabe en la distancia */
}
salto=i; (*desde)+=aux1;
```

y `MAP_recorrido_con_salto_ascendente` (misma unidad, línea 119) la llama en bucle, emitiendo **una
instrucción por salto**:

```c
salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
while(hasta_mas>j){
 _F_MAP(map,6,salto, 0, 0,dto,j);
 salto=MAP_busca_maximo_salto_en_cascada(&j,hasta_mas,dto);
}
```

**Sí serializa** — §5.1 del borrador queda contestada. Y serializa de una forma precisa: el costo de
mover una distancia `d` es **la longitud de la descomposición greedy de `d` en la escalera
configurada**. Con la escalera completa de potencias de dos y `d = 2^i ≤ salto_máximo`, eso es **una**
instrucción. Con `d = 2^i > salto_máximo`, son `2^i / salto_máximo` instrucciones del salto máximo.

Nada de esto es una rama de excepción: es el caso general del mismo bucle. **No hay un "modo
degradado" que haya que confiar en que exista.**

### 3.2 La duplicación, medida instrucción por instrucción

`tools/anomaly1024/build_trace.sh` tabula `(código de operación, índice de salto)` de cada
instrucción emitida. El total tabulado **coincide con `clock_1` al ciclo**, así que el histograma es
una partición completa de los ciclos, no una muestra.

Con `k = max(0, log₂(bits) − log₂(salto_máximo))`, instrucciones que llevan el salto **máximo**
(índice 9 = salto 512):

| bits | k | recorrido descendente (op 2) | total con salto máximo | `16·2ᵏ − 3k − 4` |
|---:|---:|---:|---:|---:|
| 512 | 0 | 4 | 12 | 12 |
| 1024 | 1 | 12 | 25 | 25 |
| 2048 | 2 | 28 | 54 | 54 |
| 4096 | 3 | 60 | 115 | 115 |
| 8192 | 4 | 124 | 240 | 240 |

El recorrido descendente solo sigue **`8·2ᵏ − 4`** exacto en los cinco puntos. **Eso es literalmente
el bloque que se duplica en cada nivel ausente** — la descripción física, ahora contada en el
simulador, no inferida de que un exponente ajustara.

Y el exceso de ciclos es la **suma acumulada** de esa población:

```
exceso(k) = Σ  (instrucciones con salto máximo en el nivel j),  j = 0 … k−1
          = 12 + 25 + 54 + 115 + …
```

| k | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|
| acumulado | 12 | 37 | 91 | 206 | 446 |
| exceso medido | **12** | **37** | **91** | **206** | **446** |

> **El `2ᵏ` del modelo no es un parámetro ajustado: es una población contada.** Y el `c = 12` del
> borrador no era una constante libre: es `16·2⁰ − 3·0 − 4`, la cantidad de instrucciones que ya
> estaban clavadas en el salto máximo justo en el techo.

---

## 4. El experimento de control: producir el quiebre donde uno quiera

Más fuerte que explicar el quiebre donde apareció. `tools/anomaly1024/run_sweep.sh` trunca la
escalera y mide la serie completa para cada una. **7 escaleras × 9 anchos, más 3 anchos extra y el
control de 16 bits por celda = 78 puntos.**

**Negrita = arriba del techo de esa escalera.** La diagonal es el quiebre, y cae siempre en
`bits = 2 × salto_máximo`:

| bits | salto máx 8 | 16 | 32 | 64 | 128 | 256 | 512 | ley |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 8 | 89 | 89 | 89 | 89 | 89 | 89 | 89 | 89 |
| 16 | **123** | 111 | 111 | 111 | 111 | 111 | 111 | 111 |
| 32 | **175** | **150** | 138 | 138 | 138 | 138 | 138 | 138 |
| 64 | **261** | **207** | **182** | 170 | 170 | 170 | 170 | 170 |
| 128 | **413** | **298** | **244** | **219** | 207 | 207 | 207 | 207 |
| 256 | **695** | **455** | **340** | **286** | **261** | 249 | 249 | 249 |
| 512 | **1235** | **742** | **502** | **387** | **333** | **308** | 296 | 296 |
| 1024 | **2289** | **1287** | **794** | **554** | **439** | **385** | **360** | 348 |
| 2048 | **4369** | **2346** | **1344** | **851** | **611** | **496** | **442** | 405 |
| 4096 | — | — | — | — | — | — | **558** | 467 |
| 8192 | — | — | — | — | — | — | **740** | 534 |
| 16384 | — | — | — | — | — | — | **1052** | 606 |

**28 puntos con `k = 0`, residuo cero en todos.** La ley no es un artefacto de la configuración real:
vale en cualquier escalera, hasta su propio techo.

Y el exceso **colapsa a una función de `k` sola** — el mismo valor en hasta 7 escaleras independientes:

| k | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---|---|---|---|---|---|---|---|---|---|
| exceso | 0 | 12 | 37 | 91 | 206 | 446 | 939 | 1941 | 3964 |
| escaleras que lo confirman | 7 | 7 | 7 | 7 | 6 | 5 | 3 | 2 | 1 |

**Ni un punto se sale.** La anomalía no está en 1024 bits: está en `2 × salto_máximo`, y 1024 es
dónde cae con la escalera que quedó compilada.

---

## 5. El modelo de costo

Con `J = log₂(salto máximo configurado)` y `k = max(0, log₂(bits) − J)`:

```
ciclos = ley(J) + 5·J·k + k² + 2·k + 16·(2ᵏ − 1)

ley(x) = 2,5·x² + 4,5·x + 53
```

Con `k = 0` se reduce a `ley(log₂ bits)`, que es la ley A4. **Residuo cero en los 78 puntos**
(`python3 tools/anomaly1024/modelo.py docs/history/anomalia-1024-datos.csv` sale con código 0 o
lista el desvío).

Descomposición en la configuración real (`J = 9`, salto máximo 512):

| bits | k | ley(9) | 5·J·k | k² | 2k | 16(2ᵏ−1) | total | **medido** |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 512 | 0 | 296 | 0 | 0 | 0 | 0 | 296 | **296** |
| 1024 | 1 | 296 | 45 | 1 | 2 | 16 | 360 | **360** |
| 2048 | 2 | 296 | 90 | 4 | 4 | 48 | 442 | **442** |
| 4096 | 3 | 296 | 135 | 9 | 6 | 112 | 558 | **558** |
| 8192 | 4 | 296 | 180 | 16 | 8 | 240 | 740 | **740** |
| 16384 | 5 | 296 | 225 | 25 | 10 | 496 | 1052 | **1052** |

⚠️ **Las constantes son de la SUMA.** El `16` y el `12` cuentan recorridos de ancho completo de la
suma, y cada operación tiene los suyos: medido después en `EXP-ESCALADO-ARITMETICO.md` §3.1, la resta
paga **+39** donde la suma paga **+37** (mismo `k = 2`). La **forma** se comparte —el exceso es la
población de instrucciones clavadas en el salto máximo, y esa población se duplica por nivel ausente—
pero el modelo de arriba hay que leerlo como *el de la suma*, no como universal.

Los términos, en palabras: `ley(J)` es el costo en el techo; `5·J·k` es que cada duplicación de ancho
arriba del techo sigue costando lo que cuesta una duplicación en el techo; `16·(2ᵏ−1)` es la
serialización acumulada de §3.2; `k² + 2k` corrige que los niveles ausentes ya no existen como
niveles propios del árbol.

**Lo que NO es el modelo.** El borrador proponía `exceso = c·(2ᵏ−1)` con `c = 12` ajustado con un
punto. Predice 551 y 714 para 4096 y 8192; lo medido es 558 y 740. Estaba mal, y el error crecía:
1 ciclo a 2048, 7 a 4096, 26 a 8192. Era la forma correcta a primer orden con la constante
equivocada, por ajustar un solo punto sin contar la población.

---

## 6. La predicción — escrita el 15-sep-2026 antes de correr, y confirmada

Regla de la casa: el número se asienta primero. Las predicciones se escribieron con el modelo
ajustado **sin ningún punto arriba de 2048 bits**, y recién después se corrió.

Precisión sobre qué tan independiente es la prueba, para no venderla de más: los valores de `k` que
hacían falta ya estaban observados en las escaleras truncadas (`k = 3` aparece a 256 bits con salto
máximo 32, por ejemplo). Lo nuevo son los **anchos**: 4096, 8192 y 16384 bits no se habían corrido
nunca, con la cantidad de celdas, el bloque y el recorrido que eso implica. Es una predicción de
extrapolación en ancho sobre un modelo ajustado en otro eje, no un punto totalmente ciego.

| bits | predicho antes de correr | medido | error |
|---:|---:|---:|---:|
| 4096 | **558** | 558 | **0** |
| 8192 | **740** | 740 | **0** |
| 16384 | **1052** | 1052 | **0** |

Y la predicción de unidad: *"si el techo está en bits y no en celdas, el quiebre queda en 1024 bits
con cualquier `CANTIDAD_DE_BITS_MAP`"* → con 16 bits por celda la serie salió idéntica. Confirmada.

Predicción asentada sin correr, como otro punto independiente: **32768 bits → 1622 ciclos** (`k = 6`).
**Medido el 8 de noviembre de 2026: 1622**, con el simulador rápido (`EXP-SIMULADOR-RAPIDO.md`), en 10
segundos. Con el de 2004 costaba del orden de diez minutos.

---

## 7. Lo que esto le hace a la nota técnica

La afirmación pasa de defensiva a completa, y con su límite cuantificado:

> El costo de la suma es **Θ(log² n) mientras la escalera de saltos en cascada cubra el ancho del
> operando**. Cada nivel ausente serializa el recorrido: la población de instrucciones clavadas en el
> salto máximo se duplica, y el costo extra acumulado es **`16·(2ᵏ−1) − 1,5k² − 2,5k`** ciclos, con
> `k` = niveles faltantes. Medido en 78 puntos sobre 7 escaleras, residuo cero, con la escalera
> truncada a voluntad para producir el quiebre en el ancho que se elija.

Eso no es *"es log² hasta 512 y después pasa algo raro"*. Es un **modelo de costo parametrizado por
la escalera de cableado**, que contesta las dos preguntas de ingeniería: **cuánto cableado paralelo
conviene fabricar** y **qué se paga exactamente por no fabricarlo**. Que es la pregunta que el límite
estaba puesto para contestar desde 2002.

### 7.1 La unidad del salto: **la celda**, y una celda de alcance por bit de ancho

*(Ésta era la salvedad que quedaba abierta. Cerrada el 15-sep-2026; sin ella el eje de la tabla de
"cuánto conviene fabricar" podía estar corrido un factor `CANTIDAD_DE_BITS_MAP`. No lo está.)*

**El salto indexa celdas.** Está en `f_MAP` (`archive/MAP/map2_def.c:615`), sin ambigüedad posible:

```c
ac = TIPO_DE_SALTO_MAP(codigo_de_salto);       /* el salto, p.ej. 512          */
if(codigo_de_operacion&0x4) ac = -ac;          /* sentido de la cascada        */
...
for(i = base + DIR_PATRON; i < map->i_b_s2; i += incremento_minimo){
   if((DATO_PATRON|DIR_PATRON) != (DATO_PATRON|i)) continue;   /* patrón, sin decodificador */
   if(map_g.p[i+ac].q){ ... }                  /* <-- el salto suma a un índice de CELDA */
}
```

`map_g.p[]` es el arreglo de celdas: `p[i].d` es el dato de la celda y `p[i].q` su bit de acarreo.
`p[i+ac]` es la celda a distancia `ac`. **El salto en cascada conecta la celda `i` con la celda
`i+s`.** La "dirección por patrón" es una máscara sobre el índice de celda —los bits libres van en
`DATO_PATRON` y los fijos en `DIR_PATRON`— que es exactamente el direccionamiento sin decodificador
de la reivindicación de 2002.

**Y el salto máximo que la suma usa es el ancho del operando, en celdas.** Medido con el histograma
de `(operación, salto)`, mirando el índice más alto que aparece:

| ancho del operando | índice de salto más alto usado | salto en celdas |
|---:|---:|---:|
| 8 bits | 3 | **8** |
| 64 bits | 6 | **64** |
| 128 bits | 7 | **128** |
| 512 bits | 9 | **512** |

Una celda de alcance por bit de ancho, en los cuatro puntos. Por eso la escalera que llega a **512
celdas** cubre operandos de hasta **512 bits** y se quiebra en 1024: no era una confusión entre bit y
celda, era la relación 1:1 entre el alcance que hace falta —en celdas— y el ancho —en bits.

**Entonces no hay ningún factor 8, y el enunciado de hardware queda limpio:**

> Para mantener `Θ(log² n)` sumando operandos de `n` bits, el cableado en cascada tiene que alcanzar
> **`n` celdas**. Cada nivel que falte se paga con `16·(2ᵏ−1) − 1,5k² − 2,5k` ciclos.

Eso sí se puede llevar a la nota técnica y traducir a silicio, porque `n` celdas de alcance es una
cantidad de cableado, no un número del simulador.

Lo que queda, y es menor: **por qué con 4 bits por celda el resultado sale mal.** La lectura natural
es que la suma necesita más líneas de bit por celda que las cuatro que hay —operando, auxiliar,
resultado y acarreo conviven en la misma rodaja— pero **no está verificado**, y no hace falta para
nada de lo anterior. Declarado, no investigado. *Investigado el 9-nov-2026 (`EXP-CELDA-DE-4-BITS.md`):
la suma de la librería empieza con `#if CANTIDAD_DE_BITS_MAP < 8 return 1`, y el error se ignora; con
las instrucciones de 2002 y dos celdas por bit, la suma con celdas de 4 bits funciona.*

### 7.2 Un resultado extra, gratis: la escalera no tiene que ser de potencias de dos

Con la escalera `{1,4,16,64,256}` (`SIS_MAP_8_POTENCIA_DE_CUATRO_5`, que también está tabulada en
`sis_map2.c`):

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1024 | 2048 | 4096 |
|---|---|---|---|---|---|---|---|---|---|---|
| ciclos | 108 | 124 | 171 | 200 | 260 | 302 | 375 | 466 | 591 | 782 |
| ley | 89 | 111 | 138 | 170 | 207 | 249 | 296 | 348 | 405 | 467 |

El residuo es positivo **en todos los anchos**, incluso a 8 bits (108 contra 89) y muy por debajo del
techo. Es coherente con §3: el costo es la longitud de la descomposición greedy, y una distancia
`2^impar` necesita dos saltos en una escalera de potencias de cuatro. **El techo es el caso extremo
de un fenómeno más general**, y el modelo de costo real es "costo = Σ longitud greedy sobre los
recorridos", del cual `16(2ᵏ−1)−1,5k²−2,5k` es la especialización a escaleras completas de potencias
de dos.

Eso convierte la escalera en una **variable de diseño con costo medible**, que es bastante más de lo
que pedía el experimento. *La forma cerrada para escaleras arbitrarias está en §7.3 (9-nov-2026); "Σ
longitud greedy" resultó ser la mitad de la historia.*

### 7.3 La forma cerrada, para cualquier escalera (9-nov-2026)

**Código:** `tools/anomaly1024/escalera.py` (la forma cerrada y su verificación),
`recorridos_patch.sh` + `demanda.cpp` (cuentan la demanda), `run_escaleras.sh` (mide) · **Datos:**
`docs/history/escaleras-datos.csv` · **Reproducción:** `cifras.py`, grupos `ESCALERA-FORMA` y `ESCALERAS`

**Dónde entra la escalera.** Comparando instrucción por instrucción (traza de sitio) la suma a 512 bits
con la escalera completa y sin el salto 512, las únicas instrucciones que cambian son las de **dos
funciones de desplazamiento**: `MAPLUE_desplazamiento_a_la_derecha_mul_copia` y la de la izquierda
(`archive/MAP/Ap/mapfap.c`). La escalera entra por dos lugares, y nada más:

1. **Los recorridos** (`MAP_recorrido_con_salto_*`, `mapext.c`): mover una distancia `d` cuesta `h_E(d) − 1`
   instrucciones además de la que lo pide, con `h_E(d)` la longitud de la descomposición greedy de §3.1.
2. **Los desplazamientos de varias celdas** (`MAPLUSE_desplazamiento_a_la_*_copia_cdym`). **No son
   greedy.** Prueban las potencias de dos de mayor a menor (`MAP_prueba_desplazamiento_multiple`) y usan la
   primera que está en la escalera **exacta**, repetida: `4·s/p + 4` instrucciones para `s` celdas. Si no
   hay ninguna potencia de dos de 4 en adelante, van bit por bit: `2·s + 2`.

**La demanda no depende de la escalera.** Con un parche sobre la copia de la librería que anota cada
recorrido y cada desplazamiento durante `c = a + b` (`recorridos_patch.sh`, `demanda.cpp`), contado de 8 a
8.192 bits con la escalera completa:

| qué pide la suma, a `n = 2^L` bits | cuántos |
|---|---|
| desplazamientos de `n` celdas | 3 (2 a la derecha, 1 a la izquierda) |
| recorridos de 2 celdas | `5L − 8` |
| recorridos de 4 celdas | `3L − 9` |
| recorridos de `2^i` celdas, `3 ≤ i ≤ L − 1` | `3(L − i) − 2` |

Exacto en los 11 anchos (`escalera.py --demanda`). Entonces, para `L ≥ 3` y cualquier escalera `E` que
tenga el 1:

```
ciclos(n, E) = ley(L) + Σ_{i=1}^{L−1} m_L(i)·(h_E(2^i) − 1) + 3·(D_E(n) − 8)

ley(L)  = 2,5·L² + 4,5·L + 53           (el costo con la escalera completa)
m_L(i)  = los recorridos de la tabla
h_E(d)  = saltos de la descomposición greedy de d en E
D_E(n)  = 4·n/p + 4, con p la mayor potencia de dos de E entre 4 y n;  2·n + 2 si no hay ninguna
```

Con la escalera de potencias de dos truncada en `2^J` se reduce **exactamente** al modelo de §5
(`escalera.py` lo comprueba para `J = 3…9`, `k = 0…5`): el `16·(2ᵏ − 1)` son los tres desplazamientos y los
recorridos de arriba del techo, y el `− 1,5k² − 2,5k` es que esos recorridos se pagan por la cantidad que
hay, no por nivel.

**Predicho antes de medir.** Doce escaleras, diez anchos de 8 a 4.096 bits: 120 predicciones escritas con
`escalera.py` y después medidas con el simulador rápido (`run_escaleras.sh`). **120 de 120, al ciclo**, y
todas las sumas correctas. Dos escaleras repetidas con el simulador original a 8, 64, 512 y 1.024 bits: lo
mismo. Con los 78 puntos de §4, la forma cerrada cubre **198 puntos sin desvío**.

| escalera | saltos | 8 bits | 64 | 512 | 1.024 | 4.096 |
|---|---:|---:|---:|---:|---:|---:|
| `{1, 2, 4, …, 4096}` (completa) | 13 | 89 | 170 | 296 | 348 | **467** |
| `{1, 2, 4, …, 512, 1000}` | 11 | 89 | 170 | 296 | 360 | 562 |
| `{1, 4, 16, 64, 256, 1024, 4096}` | 7 | 108 | 200 | 375 | 430 | **584** |
| `{1, 2, 8, 64, 512}` | 5 | 89 | 186 | 364 | 455 | 707 |
| `{1, 4, 16, 64, 256}` (§7.2) | 5 | 108 | 200 | 375 | 466 | 782 |
| `{1, 8, 64, 512}` | 4 | 96 | 226 | 437 | 539 | 813 |
| `{1, 2, 4, 16, 256}` | 5 | 101 | 214 | 383 | 496 | 856 |
| `{1, 16, 256, 4096}` | 4 | 126 | 305 | 570 | 715 | 959 |
| `{1, 2, 3, 4, 6, 8, 12, …, 48, 64}` | 12 | 89 | 170 | 387 | 554 | 1.406 |
| `{1, 3, 9, 27, 81, 243, 729}` | 7 | 126 | 603 | 3.566 | 6.765 | 25.531 |
| `{1, 5, 25, 125, 625}` | 5 | 126 | 621 | 3.622 | 6.833 | 25.641 |
| `{1, 7, 49, 343}` | 4 | 126 | 611 | 3.624 | 6.859 | 25.739 |

Tres cosas que la tabla dice y que el modelo de §5 no podía decir:

- **Con la librería de 2004, la escalera tiene que ser de potencias de dos.** Sin potencias de dos de 4 en
  adelante (potencias de 3, 5 o 7), los tres desplazamientos de ancho completo van bit por bit: 25.531
  ciclos a 4.096 bits contra 467, **55 veces más**. Es una propiedad del microcódigo, no de la máquina: el
  desplazamiento múltiple solo prueba potencias de dos.
- **Un salto de más puede empeorar.** Agregar 1.000 a la escalera hasta 512 cuesta **4 ciclos más** a 4.096
  bits (562 contra 558): la descomposición greedy de 1.024 pasa de `512 + 512` a `1000 + 16 + 8`. Greedy no
  es óptimo en una escalera arbitraria.
- **La mitad de los saltos cuesta un 25 %.** `{1, 4, 16, …, 4096}`, con 7 saltos en lugar de 13, llega a
  4.096 bits en 584 ciclos contra 467; cada salto ausente pide un recorrido de dos saltos donde hacía falta
  uno. Con 4 saltos (`{1, 16, 256, 4096}`), el doble. Es el dato de partida para el cableado
  (`COSTO-DEL-CABLEADO.md`).

**Lo que esto NO dice.** La forma cerrada es **la de la suma**: las otras operaciones tienen su propia
demanda (§5, advertencia). La forma de la cuenta —demanda que no depende de la escalera, más el costo de
servirla— sí es general; la demanda de la resta, la multiplicación y la división no está contada.

---

## 8. Las tres capas, separadas

| Capa | Qué corresponde |
|---|---|
| **Patente 2002** | *"entradas en cascada"*, *"cadena en los dos sentidos"*, *"tamaños potencia de dos"*. La estructura de prefijos está en la reivindicación |
| **Medido** | Las 7 series de 8 a 16384 bits (78 puntos). El residuo cero de la ley hasta el techo de cada escalera. El histograma de `(operación, salto)` y la población `16·2ᵏ−3k−4`. El exceso como suma acumulada. Las tres predicciones confirmadas. El salto máximo que usa la suma = el ancho en celdas, en 4 anchos |
| **Hipótesis** | **Ninguna.** No queda una sola pieza del resultado apoyada en hipótesis |
| **Proyección** | Todo lo que salga de acá sobre qué cableado conviene fabricar en silicio. Ya se puede enunciar en celdas de alcance (§7.1) |

---

## 9. Estado

| Ítem | Estado |
|---|---|
| Serie medida de 8 a 2048 bits, configuración real | ✅ **Cerrado** — reproducida en esta sesión, ciclo por ciclo |
| Serie extendida a 4096 / 8192 / 16384 bits | ✅ **Cerrado** — 558 / 740 / 1052 |
| Residuo cero de la ley hasta el techo | ✅ **Cerrado** — 28 puntos con `k=0` en 7 escaleras distintas |
| Que el techo configurado sean 6 niveles | ❌ **REFUTADO** — son **10** niveles, salto máximo **512** (`conf/cmap.h`) |
| Unidad del salto: bit o celda | ✅ **Cerrado — CELDA.** `map_g.p[i+ac]` en `f_MAP` (`map2_def.c:615`) |
| Relación alcance ↔ ancho del operando | ✅ **Cerrado — una celda por bit.** El salto máximo que usa la suma es `tamVar` celdas: 8→8, 64→64, 128→128, 512→512 |
| Que el techo se mueva con los bits por celda | ❌ **REFUTADO** — con 16 bits/celda la serie es byte-idéntica; los bits de la celda son variables distintas, no más bits del número |
| Que el simulador **serialice** al faltar el salto (§5.1 del borrador) | ✅ **Cerrado** — `mapext.c:36`, descomposición greedy; es el caso general del bucle, no una rama de excepción |
| Que el bloque serializado **se duplique** por nivel ausente | ✅ **Cerrado y CONTADO** — recorrido descendente = `8·2ᵏ−4`, exacto en 5 puntos |
| Modelo `exceso = c·(2ᵏ−1)` con `c = 12` ajustado | ❌ **REFUTADO** — falla por 7 ciclos a 4096 y 26 a 8192 |
| Modelo `ley(J) + 5Jk + k² + 2k + 16(2ᵏ−1)` | ✅ **Cerrado** — residuo **cero** en 78 puntos, `2ᵏ` contado no ajustado |
| Experimento de control: producir el quiebre en el ancho elegido (§5.2) | ✅ **Cerrado** — 7 escaleras, el quiebre cae en `2×salto_máximo` en todas |
| Predicción 4096 → 558, escrita sin correr | ✅ **CONFIRMADA** al ciclo |
| Predicciones 8192 → 740 y 16384 → 1052 | ✅ **CONFIRMADAS** al ciclo |
| La anomalía como bloqueante de publicación | ✅ **LEVANTADO** |
| Qué enumera la "dirección por patrón" (§7.1) | ✅ **CERRADO** — máscara sobre el índice de celda. **No hay factor 8**: el enunciado de hardware es "la escalera tiene que alcanzar `n` celdas para operandos de `n` bits" |
| Por qué con 4 bits por celda el resultado sale mal | ✅ **Cerrado** (9-nov-2026, `EXP-CELDA-DE-4-BITS.md`) — la librería rechaza celdas de menos de 8 bits a propósito; la máquina suma con 4 |
| Forma cerrada del costo para escaleras arbitrarias (§7.2) | ✅ **Cerrado** (9-nov-2026, §7.3) — demanda contada más el costo de servirla; 120 predicciones de 120 en 12 escaleras, 198 puntos sin desvío. Solo la suma |
| Predicción 32768 → 1622, asentada sin correr | ✅ **CONFIRMADA** — medido 1622 (8-nov-2026, simulador rápido) |
| Que las constantes `16` y `12` sean universales | ❌ **REFUTADO** — son de la suma; la resta paga +39 donde la suma +37 (`EXP-ESCALADO-ARITMETICO.md` §3.1) |
| Sección de modelo de costo en la nota técnica | ⬜ Se puede escribir ya: §5 y §7 son el texto |
| Plegar esto dentro de `A4-SCALING.md` | ✅ **Hecho así**: §4 de `A4-SCALING.md` dice RESOLVED y remite acá; sus tres candidatos quedan como estaban |

---

## 10. Cómo reproducirlo

```bash
# la serie de la configuración real
./repro/build.sh repro/bench/add_scaling.cpp add_scaling && ./add_scaling

# el experimento de control completo (~1 h; ANCHOS="8 16 … 1024" para una pasada rápida)
./tools/anomaly1024/run_sweep.sh > docs/history/anomalia-1024-datos.csv

# verificar el modelo contra todos los puntos: sale con código 1 si alguno se desvía
python3 tools/anomaly1024/modelo.py docs/history/anomalia-1024-datos.csv

# el histograma de (operación, salto) que cuenta la serialización.
# El índice de salto más alto que aparece en la salida es la tabla de §7.1:
#   tamVar 8 -> s3 (8 celdas), 64 -> s6, 128 -> s7, 512 -> s9 (512 celdas)
bash tools/anomaly1024/build_trace.sh tools/anomaly1024/trace_suma.cpp /tmp/tr
/tmp/tr 8 64 128 512 1024 2048 4096

# una escalera arbitraria
SALTOS="1 4 16 64 256" bash tools/anomaly1024/build_conf.sh \
    tools/anomaly1024/sweep_suma.cpp /tmp/pc4 && /tmp/pc4 8 16 32 64 128 256 512 1024

# §7.3: la forma cerrada contra los 198 puntos (sale con 1 si alguno se desvía), y una predicción
python3 tools/anomaly1024/escalera.py
python3 tools/anomaly1024/escalera.py 4096 1 4 16 64 256 1024 4096          # 584
# la demanda de la suma, contada (escalera completa)
PATCH=tools/anomaly1024/recorridos_patch.sh NSALTOS=16 bash tools/anomaly1024/build_conf.sh \
    tools/anomaly1024/demanda.cpp /tmp/de
for b in 8 64 512 4096; do /tmp/de $b 2> /tmp/de_$b.txt; done
python3 tools/anomaly1024/escalera.py --demanda /tmp/de_*.txt
# las 12 escaleras (3 min con el simulador rápido)
bash tools/anomaly1024/run_escaleras.sh < tools/anomaly1024/escaleras.txt > docs/history/escaleras-datos.csv
```

`tools/anomaly1024/` es **carril evolutivo**: `build_conf.sh` y `build_trace.sh` son copias de
`repro/build.sh` con el gancho de configuración y el histograma. Se duplicó a propósito para no
tocar el carril congelado. Si algún día entra un parche de portabilidad en `repro/build.sh`, hay que
replicarlo en las dos copias — **y ese es el precio elegido** por no abrirle una variable de entorno
al carril que la nota técnica cita. `archive/` no se modifica en ningún caso: todo se parchea en una
copia temporal.

### Una trampa de medición, para no volver a pisarla

`lee()` **cuesta ciclos**: leer el resultado mueve `clock_1`. Y el orden de evaluación de los
argumentos de una llamada no está especificado en C++ —gcc evalúa de derecha a izquierda—, así que
esto mide mal, por un factor de cien:

```cpp
printf("%d %d\n", map_g.clock_1 - t0, c.lee(0)==12.0 ? 1 : 0);   // MAL
```

El `lee()` corre antes que la resta y sus ciclos entran en la cuenta. Hay que **congelar `clock_1` en
una variable** antes de formatear nada, como hacen `repro/bench/add_scaling.cpp` y los benches de
`tools/anomaly1024/`:

```cpp
int t1 = map_g.clock_1;                      /* primero el reloj */
printf("%d %s\n", t1 - t0, c.lee(0)==12.0 ? "ok" : "MAL");
```

## 11. Si algo de esto se cae

No se borra nada. Se anota el número real al lado del predicho, con fecha. Pero el resultado ya no
depende de una predicción sola: son **78 puntos, 7 escaleras, un histograma que parte los ciclos al
uno, y el quiebre producido a demanda en 7 anchos distintos**. Lo que puede cambiar es la
**interpretación de hardware** de §7.1, no el modelo de costo del simulador.
