# La división SRT en la librería: 3,3× sobre 2004 a 512 bits, y Chudnovsky 1,55× más rápido

**Capa de evidencia — experimento cerrado.** 9 de noviembre de 2026
**Perfiles:** `2004`, `prefijos+csa`, `prefijos+csa+srt` (`docs/history/es/PERFILES.md`)
**Código:** `src/l1/mapk_div_srt.c` · `bench/div_bits.cpp`, `bench/compara_div.sh` · **Reproducción:** `cifras.py`,
grupos `DIV-SRT-LIB`, `DIV-SRT-BITS`, `PI-SRT`, `PI-SRT-GRANDE` y `DEMANDA-SRT`
**Sigue a:** `EXP-DIVISION-SRT.md` (el núcleo, como prototipo suelto) · **Continúa en:** `EXP-RAIZ-SRT-LIBRERIA.md`
(la raíz, integrada igual)

---

## Fe de erratas, 1-dic-2026: cascadas simétricas

**Las cifras de ciclos de este documento cambiaron** (`tools/simetrica/RESULTADO.md`). Según el autor, las
cascadas son simétricas: las operaciones 2 y 3 (leen de `i + s`) encadenan como la 6 y la 7. En el simulador de
2004 no encadenan, por el orden del recorrido. Tres partes de `mapk_div_srt.c` solo valían con la asimetría:

- el carry-save del paso (`op3` de una y dos posiciones sobre todo el registro);
- los prefijos `G`/`K` del signo del resto (`op2` sobre todo el registro);
- el O de la normalización (`op2` sobre el rango).

Con cascadas simétricas daba mal en el 60 % de los cocientes. Ahora:

- **el carry-save del paso:** la mayoría y la paridad se calculan sin correr, en `Cn` y `Sn`, con escrituras
  comunes. Después `S` y `C`, que ya no hacen falta, se borran y reciben los dos corrimientos, partidos en las dos
  mitades del bit del salto, con la búsqueda repetida antes de cada mitad. Usa las mismas cinco columnas que antes
  y cuesta 10 instrucciones más por paso (24 contra 14);
- **los prefijos `G`/`K`:** partidos igual, 3 instrucciones más por nivel. La segunda mitad lee la primera ya
  actualizada: el operador del acarreo es idempotente, así que solapar tramos no cambia el resultado;
- **el O:** en árbol, con el patrón explícito de los destinos; cuesta lo mismo.

Da exacto con las dos semánticas (el simulador de 2004 tal cual y con `SIMETRICA=1`): los mismos cocientes bit a
bit en 1.440 operaciones de 8 a 1.024 bits y en los grupos `DIV-SRT-BITS` de `cifras.py`. Cambian solo los ciclos.
La multiplicación del perfil también cambió (`EXP-MULTIPLICACION-CARRY-SAVE.md`, fe de erratas). **Las tablas del
cuerpo quedan como estaban el 9-nov-2026; las vigentes son estas.**

```
div = (2·tam − 1)·(2L + 79) + E        (antes 2L + 69 por paso)
```

| bits | 2004 | prefijos | **SRT** | sobre 2004 | sobre prefijos | `E` | antes |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 32 | 9.163 | 7.755 | **6.830** | 1,34× | 1,14× | 1.223 | 6.171 |
| 64 | 23.001 | 16.985 | **12.957** | 1,78× | 1,31× | 1.400 | 11.652 |
| 128 | 56.807 | 37.095 | **25.306** | 2,24× | 1,47× | 1.591 | 22.715 |
| 256 | 137.973 | 80.629 | **50.325** | 2,74× | 1,60× | 1.780 | 45.168 |
| 512 | 329.987 | 174.339 | **101.214** | 3,26× | 1,72× | 1.983 | 90.931 |
| 1.024 | 778.513 | 375.057 | **204.837** | 3,80× | 1,83× | 2.184 | 184.308 |
| 2.048 | 1.814.815 | 803.103 | **415.994** | 4,36× | 1,93× | 2.399 | 374.979 |

Con la escalera real entra hasta 256 bits (50.325, igual que con 13 saltos); a 512 y 1.024 queda la de prefijos,
como antes (187.654 y 481.606). Contra el núcleo suelto con 1.024 bits de cociente: 101.214 contra 100.661 (el
núcleo suelto corre cada término por separado; `EXP-DIVISION-SRT.md`, fe de erratas).

**π** (simulador rápido; la misma salida, dígito por dígito):

| programa | `prefijos+csa` | `prefijos+csa+srt` | | decimales correctos | antes |
|---|---:|---:|---:|---:|---:|
| Chudnovsky, 40 | 1.243.902 | 878.277 | 1,42× | 55 | 801.262 |
| Chudnovsky, 40 (6 it.) | 1.724.828 | 1.212.953 | 1,42× | 84 | 1.100.012 |
| Chudnovsky, 160 | 14.102.366 | 9.069.949 | 1,55× | 169 | 8.188.594 |
| Chudnovsky, división corta, 40 (6 it.) | 1.052.984 | 979.859 | 1,07× | 84 | 928.616 |
| Chudnovsky, división corta, 160 | 7.250.420 | 6.863.311 | 1,06× | 169 | 6.474.136 |
| Borwein, 40 | 2.148.851 | 1.856.351 | 1,16× | 148 | 1.761.459 |
| Borwein, 160 | 9.656.404 | 8.107.968 | 1,19× | 170 | 7.728.868 |
| Gauss–Legendre, 40 | 1.273.632 | 1.200.507 | 1,06× | 83 | 1.162.064 |
| Gauss–Legendre, 80 | 2.701.409 | 2.531.189 | 1,07× | 83 | 2.454.340 |
| Gauss–Legendre, 160 | 6.555.975 | 6.168.866 | 1,06× | 170 | 5.994.731 |
| Gauss–Legendre, 320 (14 saltos) | 15.615.827 | 14.749.683 | 1,06× | 344 | 14.360.502 |
| Gauss–Legendre, 40, escalera real | 1.338.692 | 1.338.692 | — | 83 | 1.310.532 |
| radicales anidados (2008), 40, escalera real | 19.509.147 | 19.509.147 | — | 74 | 19.509.147 |

**El modelo de demanda** (§5) sigue prediciendo exacto, con las tablas de costos nuevas:

| programa | 2004 | `prefijos+csa` | `prefijos+csa+srt`: predicho | medido |
|---|---:|---:|---:|---:|
| Gauss–Legendre, 40 | 2.293.710 | 1.273.632 | 1.200.507 | 1.200.507 |
| Borwein, 20 | 1.250.895 | 725.507 | 634.595 | 634.595 |
| Chudnovsky, 20 (3 it.) | 838.213 | 475.627 | 354.411 | 354.411 |

**Lo que cambia en las conclusiones:** a 512 bits la división pasa de 3,63× a 3,26× sobre 2004 y de 1,92× a 1,72× sobre
prefijos; a 2.048, de 4,84× a 4,36× y de 2,14× a 1,93×. Chudnovsky sin división corta a 160 decimales pasa de 1,68× a
1,55× sobre `prefijos+csa`, y de 4,2× a 3,81× sobre la librería de 2004 (34.565.016).

---

## 0. El resultado, en cinco líneas

(Las cifras de esta sección y de las siguientes son las del 9-nov-2026, antes de la fe de erratas de arriba.)

1. **La división SRT de base 2 con el resto en carry-save está en la librería**, detrás de `MAPK_DIV_SRT`, en un
   perfil nuevo: `prefijos+csa+srt`. Los perfiles que ya existían no cambian un ciclo.
2. **Da lo mismo que la de 2004, bit a bit**: 324 cocientes de ancho completo de 32 a 2.048 bits, con 13 saltos,
   con la escalera real y con 16 bits por celda, todos iguales a los de 2004 y a los del anfitrión.
3. **Cuesta `(2·tam − 1)·(2L + 69)` más lo de antes y después del lazo** (1,2 k a 2,3 k): 90.931 instrucciones a
   512 bits, contra 329.987 de la de 2004 (**3,6×**) y 174.339 de la de prefijos (**1,9×**); a 2.048, **4,8×** y
   **2,1×**. El núcleo suelto hacía 86.199 con los mismos bits: la integración cuesta un 5,5 %.
4. **π, la misma salida dígito por dígito**: Chudnovsky sin división corta a 160 decimales pasa de 13,75 M a
   8,19 M (**1,68×**), Borwein 1,22×, Gauss–Legendre 1,07× (gasta en raíces, que siguen como estaban).
5. **El modelo de demanda predice el perfil nuevo exacto** (§5), sin volver a medir π: la demanda de 2004 por la
   tabla de costos del perfil nuevo.

---

## 1. Cómo entra

**El contrato.** `MAP_S_division_n` llama a `MAPOLUES_division_c2`, que deja en `s` el cociente
`trunc(A·2^tam / B)` en doble longitud y complemento a dos; después saca los bits según la coma. `src/l1/` ya
desvía esa llamada a `MAPK_division_c2` (la división corta, si el programa la declara). Ahora, si no hay
división corta, prueba `MAPK_div_srt`; si no se aplica, sigue la de prefijos.

**Los pasos** (el detalle, en la cabecera de `src/l1/mapk_div_srt.c`):

1. `|A|` y `|B|` en el carril par; el signo del cociente, `sA xor sB`, a la posición de arriba de `x2`.
2. Normalizar: `L` rondas; en cada una, si los `2^k` bits altos de `|B|` son cero, `|B|` y `|A|` suben `2^k`.
   Queda `D = |B|·2^z` con el bit alto en uno, y el cociente en magnitud es `⌊x'·2^m / d⌋` con `m = 2·tam − 1`.
3. Dar vuelta las posiciones: el núcleo va de más a menos significativo, la librería al revés.
4. `m` pasos SRT. El dígito se estima con 4 bits altos de cada mitad del resto, y el resto se actualiza con un
   sumador 3:2, sin propagar. Los dígitos `+1` y `−1` van a dos columnas del carril impar, ya en la posición del
   cociente.
5. El signo del resto, con una suma por prefijos. Si es negativo, el cociente baja uno.
6. `Q = Q⁺ − Q⁻ − corr` (dos sumas por prefijos) y el signo.

**No cubre** `B = 0`, `B = −2^(tam−1)` (no hay bit libre para normalizar) ni `A = −2^(tam−1)` con `|B| = 1` (el
cociente no entra en la magnitud). En esos tres casos el resultado no es el de 2004. La máquina es SIMD: no puede
elegir otra rutina mirando el dato.

### 1.1 Las columnas: las filas 7 y 8 no estaban libres

El núcleo necesita siete columnas de doble longitud en el carril par y dos en el impar. El formato de la
división de 2004 reserva cinco en el par (`x1`, `s`, `x3`, `x4`, `x5`) y, en el impar, `x2` y la de `a` y `b`.
En el dibujo del formato, las filas 7 y 8 (columnas 64 y 128) están vacías.

**La primera versión las usó.** Daba bien en `bench/compara_div.sh`, que no tiene otras variables, y π daba
**0 decimales** con Borwein y Chudnovsky sin división corta. El asignador de variables pone variables del
programa en esas columnas de las mismas celdas. Una prueba con 12 variables y una división encontró 4
variables pisadas. Las filas 7 y 8 sirven solo como demostración, o como aplicación final para 8 bits. Con la
regla de la celda de 16 bits se puede simular dejando un espacio de patrón vacío, a costa de eficiencia.

**La versión final usa solo auxiliares reservados**:

| | carril par | carril impar |
|---|---|---|
| columnas del formato | `x1`, `s`, `x3`, `x4`, `x5` | `x2`, `a`/`b` (`x6`), `x7` |
| lo que guardan | `S`, `C`, `Sn`, `Cn`, `Y` (el resto en carry-save, el siguiente, el sumando) | `Q⁺` (con el signo del cociente arriba), `D`, `Q⁻` |

Tres cambios lo hicieron entrar:

- **El divisor pasa al carril impar**, a la columna de `a` y `b`, que ya se leyeron. Cada paso lo lee desde la
  celda par vecina, con una búsqueda en cascada de una celda: profundidad 1, porque la celda impar no está en el
  patrón par.
- **Las banderas `q = +1` y `q = −1`** se difunden en `Sn` y `Cn`, que están libres entre la estimación y el
  sumador 3:2. Antes usaban una columna propia.
- **`x7`** es un auxiliar del carril impar que el formato de todas las operaciones (`MAP_SC_TODO`) reserva y la
  división de 2004 no usa. `src/l1/patch.py` hace que `MAP_S_division_n` lo pase en `MAPK_div_x7`. En el formato
  solo de división no existe, y queda la división de prefijos.

Cuesta lo mismo por paso que la primera versión, y 15 instrucciones más por división. Con 12 variables
alrededor, ninguna cambia. Al no depender de columnas fijas, sirve igual con 16 bits por celda.

## 2. Verificación

`bench/div_bits.cpp` escribe los operandos directamente en sus celdas, a ancho completo, y lee los bits del
cociente. `bench/compara_div.sh` lo compila con la división de 2004 y con la de `PERFIL` (por omisión,
`prefijos+csa+srt`), y compara bit a bit entre las dos y contra el anfitrión. El anfitrión calcula
`⌊trunc(A·2ⁿ/B) / 2^(n−coma)⌋` en `n` bits, complemento a dos. Por ancho hay tres posiciones de la coma (0,
`n/2`, `n − 2`) y casos −1/−1, máximo/1, máximo/máximo, al azar/−8…7, 0/algo, divisor corto y al azar.

| | cocientes | distintos de 2004 | distintos del anfitrión |
|---|---:|---:|---:|
| 64 a 1.024 bits, 13 saltos | 180 | **0** | **0** |
| 32 y 2.048 bits, 13 saltos | 36 | **0** | **0** |
| 64 a 512 bits, escalera real | 72 | **0** | **0** |
| 64, 256 y 512 bits, 16 bits por celda | 36 | **0** | **0** |

Los ciclos no dependen del dato. La profundidad de cadena es 1 en todas las instrucciones.

## 3. Lo que cuesta

Medido con `tools/cost/sweep_ops.cpp` (13 saltos):

| bits | 2004 | prefijos | **SRT** | sobre 2004 | sobre prefijos | `E` |
|---:|---:|---:|---:|---:|---:|---:|
| 32 | 9.163 | 7.755 | **6.171** | 1,48× | 1,26× | 1.194 |
| 64 | 23.001 | 16.985 | **11.652** | 1,97× | 1,46× | 1.365 |
| 128 | 56.807 | 37.095 | **22.715** | 2,50× | 1,63× | 1.550 |
| 256 | 137.973 | 80.629 | **45.168** | 3,05× | 1,79× | 1.733 |
| 512 | 329.987 | 174.339 | **90.931** | **3,63×** | **1,92×** | 1.930 |
| 1.024 | 778.513 | 375.057 | **184.308** | 4,22× | 2,03× | 2.125 |
| 2.048 | 1.814.815 | 803.103 | **374.979** | **4,84×** | **2,14×** | 2.334 |

```
div = (2·tam − 1)·(2L + 69) + E        L = log2 tam
```

Son `2L + 69` por paso, con `2·tam − 1` pasos. `E` es lo de antes y después del lazo: los valores absolutos, la
normalización (que crece como `L²`), dar vuelta las posiciones, el signo del resto y las dos sumas finales. `E`
no tiene una forma cerrada limpia: alterna con la paridad de las columnas.

**Contra el núcleo suelto**, con 1.024 bits de cociente: 90.931 contra 86.199. Son 87 instrucciones por paso
contra 84, porque los dígitos y el divisor cruzan de carril, y `E`.

**Con la escalera real** (salto máximo 512 celdas) entra hasta 256 bits, con los mismos ciclos que con 13 saltos.
A 512 y 1.024 bits le faltan saltos para la difusión, y queda la división de prefijos: 187.654 y 481.606, igual
que en `prefijos+csa`.

## 4. π, de punta a punta

Simulador rápido, contra el perfil vigente (`prefijos+csa`). **La misma salida**, dígito por dígito:

| programa | `prefijos+csa` | `prefijos+csa+srt` | | decimales correctos |
|---|---:|---:|---:|---:|
| Chudnovsky, 40 | 1.218.302 | 801.262 | 1,52× | 55 |
| Chudnovsky, 40 (6 it.) | 1.683.868 | 1.100.012 | 1,53× | 84 |
| Chudnovsky, 160 | 13.754.206 | **8.188.594** | **1,68×** | 169 |
| Chudnovsky, división corta, 40 (6 it.) | 1.012.024 | 928.616 | 1,09× | 84 |
| Chudnovsky, división corta, 160 | 6.902.260 | **6.474.136** | 1,07× | 169 |
| Borwein, 40 | 2.095.091 | 1.761.459 | 1,19× | 148 |
| Borwein, 160 | 9.441.364 | 7.728.868 | 1,22× | 170 |
| Gauss–Legendre, 40 | 1.245.472 | 1.162.064 | 1,07× | 83 |
| Gauss–Legendre, 80 | 2.645.089 | 2.454.340 | 1,08× | 83 |
| Gauss–Legendre, 160 | 6.422.855 | 5.994.731 | 1,07× | 170 |
| Gauss–Legendre, 320 (14 saltos) | 15.308.627 | 14.360.502 | 1,07× | 344 |
| Gauss–Legendre, 40, escalera real | 1.310.532 | 1.310.532 | — | 83 |
| radicales anidados (2008), 40, escalera real | 19.509.147 | 19.509.147 | — | 74 |

- **Chudnovsky sin división corta** hace casi todas sus divisiones a ancho completo. Contra la librería de 2004
  (34.565.016 a 160 decimales) son **4,2×**. En el mismo perfil, la versión con división corta le saca 1,26×;
  en `prefijos+csa` le sacaba 2,0×.
- **Con división corta** también baja: las divisiones que no son cortas pasan por la SRT.
- **Gauss–Legendre** gasta el 69 % en raíces (`EXP-DEMANDA-Y-COSTO.md` §4), y la raíz no está integrada.
  La estimación de `EXP-DIVISION-SRT.md` §6 (~2,1×) contaba las dos.
- **Con la escalera real** no cambia: la división es de 512 bits y queda la de prefijos (§3).

## 5. El modelo de demanda, con un perfil que no existía

`EXP-DEMANDA-Y-COSTO.md` separa lo que un programa pide (cuántas operaciones, de qué ancho) de lo que cuesta
cada una en cada perfil: `ciclos = B + Σ llamadas × ref(op, ancho, perfil)`. La demanda se midió con 2004. Para
el perfil nuevo solo hace falta su tabla de costos (`tools/demanda/costos.cpp`):

| programa | 2004 | `prefijos+csa` | `prefijos+csa+srt`: predicho | medido |
|---|---:|---:|---:|---:|
| Gauss–Legendre, 40 | 2.293.710 | 1.245.472 | 1.162.064 | 1.162.064 |
| Borwein, 20 | 1.250.895 | 707.587 | 601.204 | 601.204 |
| Chudnovsky, 20 (3 it.) | 838.213 | 466.667 | 324.823 | 324.823 |

Exactos, y la demanda es la misma en los tres perfiles.

## 6. Lo que esto NO dice

- **La raíz cuadrada no está integrada.** El núcleo existe (`EXP-DIVISION-SRT.md` §6). Integrarlo es lo que
  falta para Gauss–Legendre.
- **No cubre tres casos de borde** (§1): `B = 0`, `B = −2^(tam−1)` y `A = −2^(tam−1)` con `|B| = 1`.
- **Depende del formato de todas las operaciones**, por `x7`. En el formato solo de división queda la de
  prefijos. Los programas medidos usan el de todas las operaciones.
- **No es el perfil vigente.** Cambiarlo es una decisión: se actualizan los documentos vivos (`PERFILES.md`
  §2, regla 3).
- La división de punto flotante no pasa por acá: sigue con la de 2004, como en los demás perfiles.

## 7. Cómo reproducirlo

```
PERFIL=prefijos+csa+srt bash bench/compara_div.sh 12 64 128 256 512 1024
NSALTOS=10 bash bench/compara_div.sh 6 64 128 256 512
NBITS=16 bash bench/compara_div.sh 4 64 256 512
python3 tools/reproduce/cifras.py --solo 'SRT-LIB|SRT-BITS|PI-SRT|DEMANDA-SRT'
python3 tools/reproduce/cifras.py --l1 prefijos+csa+srt     # todo src/l1/ con este perfil
```
