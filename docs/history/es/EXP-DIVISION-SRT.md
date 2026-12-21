# La división y la raíz con el resto en carry-save: de 2,8× a 3,8× y de 3,8× a 4,8× sobre las de 2004

**Capa de evidencia — experimento cerrado (prototipo).** 9 de noviembre de 2026
**Perfiles:** `2004`, `prefijos`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/division/srt_div.cpp`, `tools/division/srt_raiz.cpp` · **Reproducción:** `cifras.py`, grupos `DIV-SRT`
y `RAIZ-SRT`
**Corregido el 9-nov-2026** (§7): la comparación de la división contaba la mitad de los bits del cociente.
**Continúa en:** `EXP-DIVISION-SRT-LIBRERIA.md` y `EXP-RAIZ-SRT-LIBRERIA.md` (la división y la raíz, integradas a
la librería: perfiles `prefijos+csa+srt` y `prefijos+csa+srt+raiz`)
**Sigue a:** `EXP-MULTIPLICACION-CARRY-SAVE.md` (la misma idea en la multiplicación) y `EXP-DEMANDA-Y-COSTO.md` (la
división es el 52 % de Chudnovsky con división corta, y la raíz, que se hace igual, el 69 % de Gauss–Legendre)

---

## Fe de erratas, 1-dic-2026: cascadas simétricas

**Las cifras de ciclos de este documento cambiaron** (`tools/simetrica/RESULTADO.md`). Según el autor, las
cascadas son simétricas: las operaciones 2 y 3 (leen de `i + s`) encadenan como la 6 y la 7. En el simulador de
2004 no encadenan, por el orden del recorrido. El carry-save del paso (mayoría dos celdas abajo, paridad una, con
`op3` sobre toda la mitad baja) y los prefijos `G`/`K` del final (`op2` sobre todo el bloque) solo valían con la
asimetría: con cascadas simétricas daban mal en todos los anchos. Ahora cada uno se parte en las dos mitades del
bit del salto, con la búsqueda repetida antes de cada mitad (la fuente de cada mitad está en la otra):

- el carry-save: 7 búsquedas más por paso (14 instrucciones);
- los prefijos `G`/`K`: la segunda mitad lee la primera ya actualizada, y da lo mismo porque el operador del acarreo
  es idempotente (solapar tramos no cambia el resultado). Son 3 instrucciones más por nivel.

Las dos dan exacto con las dos semánticas (el simulador de 2004 tal cual y con `SIMETRICA=1`), y también las 512
divisiones y raíces al azar por ancho. **Las tablas del cuerpo quedan como estaban el 9-nov-2026; las vigentes son
estas.**

```
división:  2nL + 78n + 25L + 59      (antes 2nL + 64n + 13L + 53)     por bit 78 + 2L,  final 25L + 59
raíz:      2nL + 96n + 13L + 37      (antes 2nL + 82n + 7L + 34)      por bit 96 + 2L,  final 13L + 37
```

| bits | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 | 2.048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| división, antes | 351 | 652 | 1.257 | 2.486 | 4.995 | 10.128 | 20.637 | 42.154 | 86.199 | 176.324 |
| **división, ahora** | **437** | **806** | **1.535** | **3.000** | **5.969** | **12.010** | **24.323** | **49.436** | **100.661** | **205.134** |
| raíz, antes | 392 | 759 | 1.502 | 3.013 | 6.092 | 12.371 | 25.178 | 51.297 | 104.552 | 213.103 |
| **raíz, ahora** | **463** | **892** | **1.753** | **3.494** | **7.027** | **14.208** | **28.813** | **58.522** | **118.951** | **241.844** |

La división, a igual cantidad de bits de cociente (§3):

| bits de cociente | operandos de la librería | 2004 | con prefijos | división corta (divisor de 14 bits) | **SRT** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 512 | 256 | 137.973 | 80.629 | 36.509 | **49.436** | 2,79× | 1,63× |
| 1.024 | 512 | 329.987 | 174.339 | 65.238 | **100.661** | 3,28× | 1,73× |
| 2.048 | 1.024 | 778.513 | 375.057 | 122.639 | **205.134** | 3,80× | 1,83× |

La raíz (§6):

| bits | 2004 | con prefijos | **SRT** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|
| 64 | 16.995 | 13.987 | **7.027** | 2,42× | 1,99× |
| 256 | 95.083 | 66.411 | **28.813** | 3,30× | 2,30× |
| 512 | 221.295 | 143.471 | **58.522** | 3,78× | 2,45× |
| 1.024 | 510.067 | 308.339 | **118.951** | 4,29× | 2,59× |
| 2.048 | 1.165.431 | 659.575 | **241.844** | 4,82× | 2,73× |

**Lo que cambia en las conclusiones:** con 1.024 bits de cociente la división pasa de 3,8× a 3,28× sobre 2004 y de
2,0× a 1,73× sobre prefijos; la raíz a 512 bits, de 4,3× a 3,78× y de 2,8× a 2,45×. La división corta sigue siendo más
barata con divisores de pocos bits, ahora por más.


---

## 0. El resultado, en cinco líneas

(Las cifras de esta sección y de las siguientes son las del 9-nov-2026, antes de la fe de erratas de arriba.)

1. **La división de 2004 hace una suma con propagación completa por cada bit del cociente**: el signo del resto
   decide el bit siguiente, y para saberlo hay que propagar el acarreo de punta a punta. Calcula `2·tam` bits de
   cociente; con prefijos, unas `13L + 40` instrucciones por bit.
2. **Con el resto en carry-save no hace falta.** División SRT de base 2: el dígito `q ∈ {−1, 0, 1}` se elige
   mirando 4 bits altos de cada mitad del resto, y el resto se actualiza con un sumador 3:2, sin propagar.
   Una sola suma con propagación al final, para el signo del resto.
3. **Escrita con las instrucciones de 2002**, cuesta **`2nL + 64n + 13L + 53`**, exacto de 4 a 2.048 bits, con
   profundidad de cadena 1. Más de 20.000 divisiones al azar, todas iguales a `⌊x·2ⁿ/d⌋` del anfitrión.
4. **Con 1.024 bits de cociente** (los que calcula la división de la librería con operandos de 512 bits):
   86.199 instrucciones, contra 329.987 de la de 2004 (**3,8×**) y 174.339 de la de prefijos (**2,0×**); con
   2.048, **4,4×** y **2,1×**. La división corta, con divisores de pocos bits, sigue siendo más barata (65.238).
5. **La raíz cuadrada sale con la misma recurrencia** (§6): `2nL + 82n + 7L + 34`, **51.297** a 512 bits contra
   143.471 de la de prefijos (**2,8×**) y 221.295 de la de 2004 (**4,3×**). Los dos son núcleos (fracciones sin
   signo, operandos normalizados); integrarlos a la librería es el paso siguiente.

---

## 1. Por qué la división de 2004 cuesta lo que cuesta

La división de la librería es la restauradora (o su variante sin restaurar): en cada paso resta el divisor del
resto y mira el signo del resultado. El signo es el bit más alto de una suma de doble longitud, y en esta máquina
saberlo cuesta lo que cuesta la suma entera: `log²` con la suma de 2004, `log` con prefijos. Una por cada bit del
cociente, y son `2·tam` bits (dos lazos de `tam` pasos): `5·n·L²` en 2004 (`EXP-ESCALADO-ARITMETICO.md` §1.3);
con prefijos, unas `13L + 40` instrucciones por bit de cociente, con `L` el logaritmo de los bits de cociente
(170 con 1.024, 183 con 2.048, 196 con 4.096: ajuste con tres anchos, no una ley contada).

En una máquina convencional esto se resuelve guardando el resto **en carry-save**: como dos vectores cuya suma
es el resto, y el dígito se elige con una estimación hecha con unos pocos bits altos (división SRT, 1958). El
dígito puede ser −1, 0 o 1, y ese margen de más absorbe el error de la estimación. Es la misma idea que hizo bajar la
multiplicación: no propagar acarreos en cada paso.

## 2. El algoritmo

Fracciones de `n` bits: `d ∈ [1/2, 1)`, `0 ≤ x < d`. Resto `w₀ = x`. En cada paso `j = 1 … n`:

```
ŷ   = estimación de 2w con un bit fraccionario (4 bits de cada mitad, sumados)
q_j = 1 si ŷ ≥ 0;   0 si ŷ = −1/2;   −1 si ŷ ≤ −1
w   ← 2w − q_j·d          (en carry-save)
```

Al final, si `w < 0` el cociente baja una unidad: `Q = Q⁺ − Q⁻ − [w < 0]`. Antes de escribir una instrucción se
verificó en un modelo bit a bit en el anfitrión, con el formato exacto que usa la celda: **0 errores**, exhaustivo
hasta 6 bits y al azar hasta 512.

**En la celda, la estimación se reduce a dos cosas** sobre las cuatro celdas altas: el signo de la suma de 4 bits
(propaga en la más alta xor acarreo de las otras tres) y si las cuatro propagan (la suma vale `1111`, es decir
`−1/2`). El acarreo de las tres es `g₁ ∨ p₁g₂ ∨ p₁p₂g₃`: tres cadenas de búsquedas con cascada, que la celda hace
como AND. No hace falta sumar.

### 2.1 La ubicación

Una palabra de `4n` celdas. La mitad baja es el resto, **de más a menos significativo**: la celda 0 pesa 2 (el
signo, módulo 4), la 1 pesa 1, la 2 pesa 1/2... Tres decisiones hacen que todo cierre:

- **Todo el bloque es un formato de punto fijo**, con bits fraccionarios de más debajo de `x` y `d`, en cero.
  Negar `d` con extensión (`~d + 1`) es exacto en ese formato y duplicar el resto no pierde nada, así que las
  celdas de más no necesitan un patrón que las excluya.
- **La estimación cae en las celdas 0 a 3**, y la decisión se difunde a toda la palabra desde la celda 0, con un
  `op7` por nivel (después de cada uno, `q` coincide con la marca: no hace falta volver a buscar).
- **Duplicar es desplazar hacia índices menores**: la paridad se escribe una celda abajo y la mayoría dos, siempre
  leyendo `i + 1` o `i + 2`, celdas que la instrucción todavía no procesó. Ninguna instrucción encadena.

`d` se guarda corrido una celda (`DP`), en la posición del `2w`: así los tres sumandos de cada celda están en la
celda. Ocho columnas en la mitad baja: el resto (`S`, `C` y sus versiones nuevas, alternadas), `DP`, `Y = −q·d`,
`POS` y `NEG`. La mitad alta guarda los dígitos del cociente.

### 2.2 Lo que cuesta un paso

| | instrucciones |
|---|---:|
| borrar | 3 |
| estimación y decisión (propaga, acarreo de tres celdas, signo, las cuatro propagan) | 26 |
| borrar las marcas de la estimación | 2 |
| difundir `q = 1` y `q = −1` a la palabra | `2(L + 3)` |
| `Y = −q·d`: `~DP` si `q = 1`, `DP` si `q = −1` | 4 |
| mayoría, dos celdas abajo | 6 |
| paridad, una celda abajo | 8 |
| las dos últimas celdas (leyeron fuera del bloque) y el `+1` del complemento | 5 |
| el dígito del cociente | 4 |
| **por bit** | **`64 + 2L`** |

Al final, `13L + 53`: el signo del resto (prefijo `G`/`K` sobre la mitad baja, leyendo `i + 2ᵏ`), su difusión, y
la resta `Q⁺ − Q⁻ − corrección` como un solo prefijo con acarreo de entrada.

## 3. Resultados

Escalera de 13 saltos, 8 bits por celda, 16 divisiones por ancho en un bloque, cada una contra el anfitrión. Los
casos: `d = 1/2`, `d = 1 − 2⁻ⁿ`, `x = d − 2⁻ⁿ`, `x = 0` y al azar.

| bits | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 | 2.048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| lazo, `n·(64 + 2L)` | 272 | 560 | 1.152 | 2.368 | 4.864 | 9.984 | 20.480 | 41.984 | 86.016 | 176.128 |
| final, `13L + 53` | 79 | 92 | 105 | 118 | 131 | 144 | 157 | 170 | 183 | 196 |
| **total** | 351 | 652 | 1.257 | 2.486 | **4.995** | 10.128 | 20.637 | **42.154** | 86.199 | **176.324** |
| resultado | ok | ok | ok | ok | ok | ok | ok | ok | ok | ok |

**Exacto en los 10 anchos.** Además, 512 divisiones al azar por ancho con siete semillas, de 4 a 128 bits: más de
20.000, todas correctas. Profundidad de cadena 1 en todas las instrucciones (traza de sitio a 64 y 512 bits, con el
total igual a `clock_1`).

La comparación tiene que ser **a igual cantidad de bits de cociente**. La división de la librería, con operandos
de `tam` bits, calcula `2·tam` bits (§1); el prototipo con `n` bits calcula `n`. Entonces el prototipo de `n` bits
se compara con la librería de `tam = n/2`:

| bits de cociente | operandos de la librería | 2004 | con prefijos | división corta (divisor de 14 bits) | **SRT** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 512 | 256 | 137.973 | 80.629 | 36.509 | **42.154** | 3,3× | 1,9× |
| 1.024 | 512 | 329.987 | 174.339 | 65.238 | **86.199** | **3,8×** | **2,0×** |
| 2.048 | 1.024 | 778.513 | 375.057 | 122.639 | **176.324** | **4,4×** | **2,1×** |

La ganancia sobre 2004 crece con el ancho porque se va el `n·L²`. Sobre la de prefijos crece despacio: por bit de
cociente, `2L + 64` contra unas `13L + 40`; la parte constante, `64`, todavía pesa. **La división corta sigue siendo
más barata** cuando el divisor es de pocos bits: su paso trabaja sobre una ventana de `W` celdas, no sobre todo el
resto.

## 4. Lo que esto NO dice

- **Que la librería divida así.** Es el núcleo: fracciones sin signo con `d ∈ [1/2, 1)` y `x < d`, cargadas
  directamente en sus celdas. La división de la librería es de punto fijo con signo y con cualquier divisor.
  Integrarla pide tres cosas: el signo (como en la multiplicación: a positivo antes, el signo después),
  **normalizar el divisor**, y el formato de la librería (dos carriles, auxiliares de distintas longitudes). La
  normalización depende del dato de cada palabra, y en una máquina SIMD no se puede elegir un desplazamiento por
  palabra; se puede hacer con `L` desplazamientos condicionales de `2ᵏ`, cada uno con su marca difundida, del
  orden de `L²` instrucciones: chico al lado de `n·L`, pero no está hecho.
- **Las columnas.** El lazo usa las ocho de la mitad baja. En la librería la división tiene sus propios
  auxiliares; si alcanzan se ve al integrar.
- **Base 4.** Con dígitos en `{−2 … 2}` serían la mitad de pasos, pero la estimación mira más bits y hay que
  difundir más marcas. No está evaluado.

## 5. Cómo reproducirlo

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_div.cpp /tmp/sd
/tmp/sd 4 8 16 32 64 128 256 512 1024 2048           # sale con 1 si alguna division falla
for s in 1 2 3; do SRT_SEMILLA=$s SRT_PALABRAS=512 /tmp/sd 4 8 16 32 64 128; done

# la raiz
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/division/srt_raiz.cpp /tmp/sr
/tmp/sr 4 8 16 32 64 128 256 512 1024 2048

# profundidad de cadena
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/division/srt_div.cpp /tmp/sdt
SITEOUT=/tmp/sdt /tmp/sdt 512 > /dev/null && awk '{if($5>m)m=$5} END{print m}' /tmp/sdt_512.txt
```

---

## 6. La raíz cuadrada (9-nov-2026)

`tools/division/srt_raiz.cpp`. `x ∈ [1/4, 1)` con `n` bits fraccionarios; el resultado, `⌊√x·2ⁿ⌋`, exacto.

**La recurrencia.** Con el resto a la mitad, `v = w/2`, la raíz es una división cuyo divisor es la raíz parcial `S`:

```
v₀ = (x − 1)/2,   S₀ = 1,   v ← 2v − S·s − s²·2^−(j+2)
```

y el dígito `s ∈ {−1, 0, 1}` se elige **con la misma regla de la división**. Hace falta el resto a la mitad: con
`w` el divisor es `2S ∈ [1, 2]`, fuera del rango para el que vale la regla. El modelo bit a bit lo mostró antes de
escribir instrucciones: con `w`, 47 de 6.264 raíces mal, todas a 64 y 256 bits, por un resto que salía de rango
cerca de `x = 1`; con `v`, **0 de 17.852**, exhaustivo hasta 10 bits.

**Sin restas.** `S` y `SM = S − 2^−j` se llevan al día a la vez (conversión al vuelo): el sumando es
`~(S | 2^−(j+2)) + 1` si `s = 1` y `SM | 2^−(j+1) | 2^−(j+2)` si `s = −1`, y cada paso actualiza `S` y `SM` con
copias condicionales y un bit en la posición `j + 1`. Al final, si el resto es negativo, el resultado es `SM`.

**Las columnas.** `S` y `SM` no entran en la mitad baja, que ya usa siete. Van en la mitad alta, alineadas con la
mitad baja a distancia `2n` (el bit de peso `2⁻ᵖ` en la celda `2n + p + 2`), y el sumando se arma con una búsqueda
con cascada de salto `2n`, que lee celdas no seleccionadas: no encadena.

| por paso | instrucciones |
|---|---:|
| lo mismo que la división: borrar, estimación, difusión, carry-save, las dos últimas celdas | `56 + 2L` |
| el sumando, desde `S` o `SM` y uno o dos bits en `j + 1`, `j + 2` | 12 |
| la conversión al vuelo (`S`, `SM` y el bit nuevo) | 14 |
| **por bit** | **`82 + 2L`** |

Al final, el signo del resto y la elección de `SM`: `7L + 34`. **Total `2nL + 82n + 7L + 34`.**

| bits | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 | 2.048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| **total** | 392 | 759 | 1.502 | 3.013 | **6.092** | 12.371 | 25.178 | **51.297** | 104.552 | **213.103** |
| resultado | ok | ok | ok | ok | ok | ok | ok | ok | ok | ok |

Exacto en los diez anchos; además, 512 raíces al azar por ancho con cinco semillas, de 4 a 128 bits (más de
15.000), todas iguales a la raíz entera del anfitrión. Casos fijos: `x = 1/4`, `x = 1 − 2⁻ⁿ` y cerca de 1.
Profundidad de cadena 1 (traza de sitio a 64 y 512 bits).

| bits | 2004 | con prefijos | **SRT** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|
| 64 | 16.995 | 13.987 | **6.092** | 2,8× | 2,3× |
| 256 | 95.083 | 66.411 | **25.178** | 3,8× | 2,6× |
| 512 | 221.295 | 143.471 | **51.297** | **4,3×** | **2,8×** |
| 1.024 | 510.067 | 308.339 | **104.552** | 4,9× | 3,0× |
| 2.048 | 1.165.431 | 659.575 | **213.103** | **5,5×** | **3,1×** |

**La raíz por Newton queda superada.** La estimación de `REPORT.md` §7.3 le daba ~1,3× sobre la raíz bit a bit, con
precisión creciente que la librería no tiene; esta da 2,8× medido.

**Lo que esto dice de π, como estimación.** Con la tabla de demanda (`EXP-DEMANDA-Y-COSTO.md` §4), Gauss–Legendre
a 40 decimales pide 6 raíces y una división de 512 bits (1.024 bits de cociente). Con estos dos núcleos en lugar de
las rutinas del perfil vigente bajaría de 1,25 M a unas 0,60 M instrucciones (~2,1×), **si** la integración a la
librería no agrega mucho.
No está medido: los núcleos no están en la librería.

---

## 7. Fe de erratas (9-nov-2026)

La primera versión de este documento comparaba el prototipo de `n` bits con la división de la librería de `n`
bits: **7,8× sobre 2004 y 4,1× sobre prefijos a 512 bits**, y decía que le ganaba a la división corta. Estaba mal.
La división de la librería, con operandos de `tam` bits, calcula `2·tam` bits de cociente (dos lazos de `tam` pasos,
`MAPOLUES_division_c2`), y el prototipo de `n` bits calcula `n`. A igual cantidad de bits de cociente la ganancia es
la mitad: **3,8× y 2,0×** con 1.024 bits de cociente, y la división corta sigue siendo más barata. Lo encontró la
lectura del contrato de la división para integrarla a la librería. La raíz no cambia: la de la librería calcula
`tam` bits, como el prototipo. La estimación de π de §6 pasa de ~2,2× a ~2,1×. Corregido también en `REPORT.md` e
`INFORME.md` §8.4.
