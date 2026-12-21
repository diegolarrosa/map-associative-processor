# La raíz SRT en la librería: 3,6× sobre 2004 a 512 bits, y Gauss–Legendre 1,8× más rápido

**Capa de evidencia — experimento cerrado.** 9 de noviembre de 2026
**Perfiles:** `2004`, `prefijos`, `prefijos+csa`, `prefijos+csa+srt`, `prefijos+csa+srt+raiz`
(`docs/history/es/PERFILES.md`)
**Código:** `src/l1/mapk_raiz_srt.c` · `bench/raiz_bits.cpp`, `bench/compara_raiz.sh` · **Reproducción:**
`cifras.py`, grupos `RAIZ-SRT-LIB`, `RAIZ-SRT-BITS`, `PI-RAIZ`, `PI-RAIZ-GRANDE` y `DEMANDA-RAIZ`
**Sigue a:** `EXP-DIVISION-SRT.md` §6 (el núcleo, como prototipo suelto) y `EXP-DIVISION-SRT-LIBRERIA.md` (la
división, integrada de la misma manera)

---

## Fe de erratas, 1-dic-2026: cascadas simétricas

**Las cifras de ciclos de este documento cambiaron** (`tools/simetrica/RESULTADO.md`). Según el autor, las
cascadas son simétricas: las operaciones 2 y 3 (leen de `i + s`) encadenan como la 6 y la 7. En el simulador de
2004 no encadenan, por el orden del recorrido. `mapk_raiz_srt.c` tenía las mismas tres partes que la división
(`EXP-DIVISION-SRT-LIBRERIA.md`, fe de erratas): el carry-save del paso, los prefijos `G`/`K` del signo del resto y
el O de la normalización. Con cascadas simétricas daba mal en el 68 % de las raíces. El arreglo es el mismo:

- **el carry-save del paso:** la mayoría y la paridad se calculan sin correr, en `Cn` y `Sn`, con escrituras
  comunes. Después `S` y `C`, que ya no hacen falta, se borran y reciben los dos corrimientos, partidos en las dos
  mitades del bit del salto, con la búsqueda repetida antes de cada mitad. Usa las mismas cinco columnas que antes
  y cuesta 10 instrucciones más por paso (24 contra 14);
- **los prefijos `G`/`K`:** partidos igual, 3 instrucciones más por nivel. La segunda mitad lee la primera ya
  actualizada: el operador del acarreo es idempotente, así que solapar tramos no cambia el resultado;
- **el O:** en árbol, con el patrón explícito de los destinos; cuesta lo mismo.

Da exacto con las dos semánticas (el simulador de 2004 tal cual y con `SIMETRICA=1`): las mismas raíces bit a bit y
los mismos dígitos de π. Cambian solo los ciclos, también por la división y la multiplicación del perfil. **Las
tablas del cuerpo quedan como estaban el 9-nov-2026; las vigentes son estas.**

```
raiz = tam·(2L + 100) + E        (antes 2L + 90 por paso)
```

| bits | 2004 | prefijos | **SRT** | sobre 2004 | sobre prefijos | `E` | antes |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 16 | 2.923 | 2.923 | **2.281** | 1,28× | 1,28× | 553 | 2.094 |
| 32 | 7.071 | 6.367 | **4.207** | 1,68× | 1,51× | 687 | 3.854 |
| 64 | 16.995 | 13.987 | **7.997** | 2,13× | 1,75× | 829 | 7.318 |
| 128 | 40.423 | 30.567 | **15.571** | 2,60× | 1,96× | 979 | 14.246 |
| 256 | 95.083 | 66.411 | **30.833** | 3,08× | 2,15× | 1.137 | 28.222 |
| 512 | 221.295 | 143.471 | **61.719** | 3,59× | 2,32× | 1.303 | 56.542 |
| 1.024 | 510.067 | 308.339 | **124.357** | 4,10× | 2,48× | 1.477 | 114.054 |
| 2.048 | 1.165.431 | 659.575 | **251.515** | 4,63× | 2,62× | 1.659 | 230.966 |

Contra el núcleo suelto a 512 bits: 61.719 contra 58.522.

**π** (simulador rápido; la misma salida, dígito por dígito):

| programa | `prefijos+csa` | `prefijos+csa+srt` | `prefijos+csa+srt+raiz` | sobre `+srt` | sobre `+csa` | decimales correctos | antes |
|---|---:|---:|---:|---:|---:|---:|---:|
| Gauss–Legendre, 20 | 513.031 | 482.727 | **304.837** | 1,58× | 1,68× | 40 | 275.105 |
| Gauss–Legendre, 40 | 1.273.632 | 1.200.507 | **709.995** | 1,69× | 1,79× | 83 | 640.490 |
| Gauss–Legendre, 80 | 2.701.409 | 2.531.189 | **1.427.297** | 1,77× | 1,89× | 83 | 1.288.630 |
| Gauss–Legendre, 160 | 6.555.975 | 6.168.866 | **3.312.446** | 1,86× | 1,98× | 170 | 2.994.468 |
| Gauss–Legendre, 320 (14 saltos) | 15.615.827 | 14.749.683 | **7.587.299** | 1,94× | 2,06× | 344 | 6.869.838 |
| Borwein, 20 | 725.507 | 634.595 | **456.705** | 1,39× | 1,59× | 40 | 410.259 |
| Borwein, 40 | 2.148.851 | 1.856.351 | **1.284.087** | 1,45× | 1,67× | 148 | 1.152.956 |
| Borwein, 160 | 9.656.404 | 8.107.968 | **5.251.548** | 1,54× | 1,84× | 170 | 4.728.605 |
| Chudnovsky, 40 | 1.243.902 | 878.277 | **796.525** | 1,10× | 1,56× | 55 | 714.333 |
| Chudnovsky, 160 | 14.102.366 | 9.069.949 | **8.661.889** | 1,05× | 1,63× | 169 | 7.759.985 |
| Chudnovsky, división corta, 40 (6 it.) | 1.052.984 | 979.859 | **898.107** | 1,09× | 1,17× | 84 | 841.687 |
| Chudnovsky, división corta, 160 | 7.250.420 | 6.863.311 | **6.455.251** | 1,06× | 1,12× | 169 | 6.045.527 |
| Gauss–Legendre, 40, escalera real | 1.338.692 | 1.338.692 | 1.338.692 | — | — | 83 | 1.310.532 |
| radicales anidados (2008), 40, escalera real | 19.509.147 | 19.509.147 | 19.509.147 | — | — | 74 | 19.509.147 |

**El modelo de demanda** (§5) sigue prediciendo exacto:

| programa | 2004 | `prefijos+csa` | `prefijos+csa+srt` | `prefijos+csa+srt+raiz`: predicho | medido |
|---|---:|---:|---:|---:|---:|
| Gauss–Legendre, 40 | 2.293.710 | 1.273.632 | 1.200.507 | 709.995 | 709.995 |
| Borwein, 20 | 1.250.895 | 725.507 | 634.595 | 456.705 | 456.705 |
| Chudnovsky, 20 (3 it.) | 838.213 | 475.627 | 354.411 | 318.833 | 318.833 |

**Lo que cambia en las conclusiones:** a 512 bits la raíz pasa de 3,91× a 3,59× sobre 2004 y de 2,54× a 2,32× sobre
prefijos; a 2.048, de 5,05× a 4,63× y de 2,86× a 2,62×. Gauss–Legendre a 40 decimales queda en 1,69× sobre
`prefijos+csa+srt` (antes 1,81×) y en 1,79× sobre `prefijos+csa` (antes 1,94×); a 320, en 2,06× sobre `prefijos+csa`
(antes 2,23×).

---

## 0. El resultado, en cinco líneas

(Las cifras de esta sección y de las siguientes son las del 9-nov-2026, antes de la fe de erratas de arriba.)

1. **La raíz cuadrada SRT de base 2 con el resto en carry-save está en la librería**, detrás de
   `MAPK_RAIZ_SRT`, en un perfil nuevo: `prefijos+csa+srt+raiz`. Los perfiles que ya existían no cambian un ciclo.
2. **Da lo mismo que la de 2004, bit a bit**: 324 raíces de ancho completo de 32 a 2.048 bits, con 13 saltos,
   con la escalera real y con 16 bits por celda, todas iguales a las de 2004 y a `⌊√(A·2^coma)⌋` del anfitrión.
3. **Cuesta `tam·(2L + 90)` más lo de antes y después del lazo** (0,5 k a 1,6 k): 56.542 instrucciones a
   512 bits, contra 221.295 de la de 2004 (**3,9×**) y 143.471 de la de prefijos (**2,5×**); a 2.048, **5,0×** y
   **2,9×**. El núcleo suelto hacía 51.297: la integración cuesta un 10 %.
4. **π, la misma salida dígito por dígito**: Gauss–Legendre a 40 decimales pasa de 1,16 M a 0,64 M
   instrucciones (**1,81×** sobre `prefijos+csa+srt`, **1,94×** sobre `prefijos+csa`), y a 320 decimales,
   **2,23×** sobre `prefijos+csa`. Borwein, 1,5× a 1,6×.
5. **El modelo de demanda predice el perfil nuevo exacto** (§5), desde la demanda medida con 2004.

---

## 1. Cómo entra

**El contrato.** `MAP_S_raiz_cuadrada_n` copia el radicando en `a` (la mitad alta del carril par, en una
columna que el formato reserva para eso), y `MAPOLUES_raiz_cuadrada` deja en `s` el valor `⌊√(A·2^tam)⌋`.
Después se ordena la coma: el resultado es `⌊√(A·2^coma)⌋`. `src/l1/patch.py` pone delante
`if(!MAPK_raiz_srt(...))`. Si la rutina nueva no se aplica, sigue la de 2004, con las sumas por prefijos. La
raíz de punto flotante no pasa por acá.

**Los pasos** (el detalle, en la cabecera de `src/l1/mapk_raiz_srt.c`):

1. `A` a las posiciones `0 … tam−1` de `x1`.
2. Normalizar **de a dos bits**: para `k = L−2 … 0`, si los `2^(k+1)` bits altos son cero, `A` sube `2^(k+1)`.
   La bandera de cada ronda queda guardada. Queda `x = A'/2^tam` en `[1/4, 1)` con `A' = A·4^z`. Si `A = 0`, se
   guarda una bandera aparte.
3. `v₀ = (x − 1)/2` en el formato del núcleo (de más a menos significativo); `S = 1`, `SM = 0`.
4. `tam` pasos SRT. El dígito se elige como en la división. `S` y `SM = S − 2^−j` se llevan al día a la vez
   (conversión al vuelo), así que no hay ninguna resta.
5. Si el resto final es negativo, el resultado es `SM`.
6. El resultado `R = ⌊√x·2^tam⌋` vuelve al orden de la librería. Como `√(A·2^tam) = √x·2^(tam−z)`,
   `s = ⌊R / 2^z⌋`: un desplazamiento condicional por cada bandera guardada. Si `A = 0`, `s = 0`.

**No cubre `A < 0`.** La de 2004 tampoco da una raíz ahí.

### 1.1 Las columnas

Solo los auxiliares que reserva el formato (`PERFILES.md`, regla 6). La raíz de 2004 ya recibe `x6` y `x7`, así
que no hace falta pasar nada aparte, como en la división:

| | carril par | carril impar |
|---|---|---|
| columnas del formato | `x1`, `s`, `x3`, `x4`, `x5` | `x2`, `x6`, `x7` |
| lo que guardan | `S`, `C`, `Sn`, `Cn`, `Y`: el resto en carry-save, el siguiente, el sumando | las banderas de la normalización y la del cero; `S`; `SM` |

El prototipo ponía el resto en la mitad baja de la palabra y `S` y `SM` en la alta, alineados. Acá van en los
dos carriles, en las mismas posiciones. La celda par lee `S` y `SM` de la impar de arriba, una celda, y la impar
lee de la par de abajo las banderas `s = +1` y `s = −1`. Las dos lecturas tienen profundidad de cadena 1.

Las banderas de la normalización ocupan una posición cada una (la ronda `k`, la posición `2^k`; la del cero,
la 0). Al final cada una vuelve a la posición 0 del carril par con dos búsquedas en cascada, y se difunde. Con
12 variables alrededor, ninguna cambia.

## 2. Verificación

`bench/raiz_bits.cpp` escribe el radicando directamente en sus celdas, a ancho completo, y lee los bits del
resultado (como `bench/div_bits.cpp`, con el simulador de 2004). `bench/compara_raiz.sh` lo compila con la raíz
de 2004 y con la de `PERFIL` (por omisión, `prefijos+csa+srt+raiz`), y compara bit a bit entre las dos y contra
el anfitrión. El anfitrión calcula `⌊√(A·2^coma)⌋` en `n` bits. Por ancho hay tres comas (0, `n/2`, `n − 2`) y
estos casos: el máximo, 1, 0, la potencia de 2 más alta, radicandos cortos y muy cortos, y al azar.

| | raíces | distintas de 2004 | distintas del anfitrión |
|---|---:|---:|---:|
| 64 a 1.024 bits, 13 saltos | 180 | **0** | **0** |
| 32 y 2.048 bits, 13 saltos | 36 | **0** | **0** |
| 64 a 512 bits, escalera real | 72 | **0** | **0** |
| 64, 256 y 512 bits, 16 bits por celda | 36 | **0** | **0** |

También coinciden a 16 bits de ancho. Los ciclos no dependen del dato. La profundidad de cadena es 1 en todas
las instrucciones.

## 3. Lo que cuesta

La llamada entera, con coma 0 (13 saltos):

| bits | 2004 | prefijos | **SRT** | sobre 2004 | sobre prefijos | `E` |
|---:|---:|---:|---:|---:|---:|---:|
| 16 | 2.923 | 2.923 | **2.094** | 1,40× | 1,40× | 526 |
| 32 | 7.071 | 6.367 | **3.854** | 1,83× | 1,65× | 654 |
| 64 | 16.995 | 13.987 | **7.318** | 2,32× | 1,91× | 790 |
| 128 | 40.423 | 30.567 | **14.246** | 2,84× | 2,15× | 934 |
| 256 | 95.083 | 66.411 | **28.222** | 3,37× | 2,35× | 1.086 |
| 512 | 221.295 | 143.471 | **56.542** | **3,91×** | **2,54×** | 1.246 |
| 1.024 | 510.067 | 308.339 | **114.054** | 4,47× | 2,70× | 1.414 |
| 2.048 | 1.165.431 | 659.575 | **230.966** | **5,05×** | **2,86×** | 1.590 |

```
raiz = tam·(2L + 90) + E        L = log2 tam
```

Son `2L + 90` por paso, con `tam` pasos. `E` incluye todo lo de afuera del lazo: lo que hace
`MAP_S_raiz_cuadrada_n` antes y después (igual en las dos), la normalización, dar vuelta las posiciones, el
signo del resto y deshacer la normalización. Crece de 128 a 176 instrucciones cada vez que se duplica el ancho.

**Contra el núcleo suelto** (`2nL + 82n + 7L + 34`): 8 instrucciones más por paso. La conversión al vuelo lee
las banderas del otro carril (7 líneas de 3 instrucciones en lugar de 2) y la bandera `s = +1` se limpia
aparte. A 512 bits, 56.542 contra 51.297.

**Con la escalera real** (salto máximo 512 celdas) entra hasta 256 bits, con los mismos ciclos que con 13
saltos. A 512 bits le falta el salto de 1.024 celdas para la difusión, y queda la raíz de prefijos: 151.151.

## 4. π, de punta a punta

Simulador rápido, contra el perfil anterior (`prefijos+csa+srt`, con la división SRT). **La misma salida**,
dígito por dígito:

| programa | `prefijos+csa` | `prefijos+csa+srt` | `prefijos+csa+srt+raiz` | sobre `+srt` | sobre `+csa` | decimales correctos |
|---|---:|---:|---:|---:|---:|---:|
| Gauss–Legendre, 20 | 501.511 | 466.050 | **275.105** | 1,69× | 1,82× | 40 |
| Gauss–Legendre, 40 | 1.245.472 | 1.162.064 | **640.490** | **1,81×** | **1,94×** | 83 |
| Gauss–Legendre, 80 | 2.645.089 | 2.454.340 | **1.288.630** | 1,90× | 2,05× | 83 |
| Gauss–Legendre, 160 | 6.422.855 | 5.994.731 | **2.994.468** | 2,00× | 2,14× | 170 |
| Gauss–Legendre, 320 (14 saltos) | 15.308.627 | 14.360.502 | **6.869.838** | 2,09× | **2,23×** | 344 |
| Borwein, 20 | 707.587 | 601.204 | 410.259 | 1,47× | 1,72× | 40 |
| Borwein, 40 | 2.095.091 | 1.761.459 | 1.152.956 | 1,53× | 1,82× | 148 |
| Borwein, 160 | 9.441.364 | 7.728.868 | 4.728.605 | 1,63× | 2,00× | 170 |
| Chudnovsky, 40 | 1.218.302 | 801.262 | 714.333 | 1,12× | 1,71× | 55 |
| Chudnovsky, 160 | 13.754.206 | 8.188.594 | 7.759.985 | 1,06× | 1,77× | 169 |
| Chudnovsky, división corta, 40 (6 it.) | 1.012.024 | 928.616 | 841.687 | 1,10× | 1,20× | 84 |
| Chudnovsky, división corta, 160 | 6.902.260 | 6.474.136 | 6.045.527 | 1,07× | 1,14× | 169 |
| Gauss–Legendre, 40, escalera real | 1.310.532 | 1.310.532 | 1.310.532 | — | — | 83 |
| radicales anidados (2008), 40, escalera real | 19.509.147 | 19.509.147 | 19.509.147 | — | — | 74 |

- **Gauss–Legendre** gastaba el 69 % en raíces. La estimación de `EXP-DIVISION-SRT.md` §6 daba ~2,1× sobre
  el perfil vigente para la división y la raíz juntas, si la integración no agregaba mucho. Medido: 1,94× a
  40 decimales. La integración agregó un 10 % a la raíz.
- **Cambia qué algoritmo conviene** (la tabla de `INFORME.md` §7.3). A ~40 decimales, Gauss–Legendre (275.105)
  ya le gana a Chudnovsky (286.634, 3 iteraciones), que antes ganaba. Chudnovsky con división corta (255.878)
  sigue ganando ahí. A ~83 y a ~170 decimales gana Gauss–Legendre, incluso contra la división corta: 640.490
  contra 841.687, y 2.994.468 contra 6.045.527.
- **Con la escalera real** no cambia nada: las raíces de 512 bits vuelven a la de prefijos (§3).

## 5. El modelo de demanda, otra vez

`ciclos = B + Σ llamadas × ref(op, ancho, perfil)`, con la demanda medida con 2004 y la tabla de costos del
perfil nuevo (`tools/demanda/costos.cpp`, que ya medía la raíz):

| programa | 2004 | `prefijos+csa` | `prefijos+csa+srt` | `prefijos+csa+srt+raiz`: predicho | medido |
|---|---:|---:|---:|---:|---:|
| Gauss–Legendre, 40 | 2.293.710 | 1.245.472 | 1.162.064 | 640.490 | 640.490 |
| Borwein, 20 | 1.250.895 | 707.587 | 601.204 | 410.259 | 410.259 |
| Chudnovsky, 20 (3 it.) | 838.213 | 466.667 | 324.823 | 286.634 | 286.634 |

Exactos, y la demanda es la misma en los cuatro perfiles.

## 6. Lo que esto NO dice

- **No cubre `A < 0`.**
- **Con la escalera real** entra solo hasta 256 bits, como la división: los anchos que usa π (512 bits a 40
  decimales) quedan con la raíz de prefijos.
- **La raíz de punto flotante** sigue con la de 2004, como en los demás perfiles.
- El programa de 2008 hace una raíz por cada 4 bits del ancho. Con 13 saltos baja mucho: ver `INFORME.md` §7.2
  con el perfil vigente.

## 7. Cómo reproducirlo

```
bash bench/compara_raiz.sh 12 64 128 256 512 1024
NSALTOS=10 bash bench/compara_raiz.sh 6 64 128 256 512
NBITS=16 bash bench/compara_raiz.sh 4 64 256 512
python3 tools/reproduce/cifras.py --solo 'RAIZ-SRT-LIB|RAIZ-SRT-BITS|PI-RAIZ$|DEMANDA-RAIZ'
python3 tools/reproduce/cifras.py --l1 prefijos+csa+srt+raiz     # todo src/l1/ con este perfil
```
