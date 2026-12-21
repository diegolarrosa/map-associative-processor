# División corta: dividir por un entero de pocos bits, de 3,8 a 7,7 veces menos ciclos

**Capa de evidencia — experimento cerrado.** 23 de octubre de 2026
**Perfiles:** `2004`, `prefijos`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/short_division/div_corta.cpp` (prototipo suelto), `src/l1/mapk_division.c` (en la
librería) · **Bancos:** `bench/compara_division_corta.sh`, `bench/pi_otros.cpp ... corta`
**Sigue a:** `EXP-PI-BORWEIN-CHUDNOVSKY.md`, donde la división por `k³` era lo que más pesaba en Chudnovsky

---

## 0. El resultado, en cinco líneas

1. **La división por un entero corto cuesta `15·log₂ W + 51` instrucciones por bit**, con `W` la potencia de
   dos que contiene al divisor más dos bits: 111 por bit con un divisor de 14 bits, a cualquier ancho. Ley
   exacta, medida con `W` de 4 a 64, y profundidad de cadena 1.
2. **Dentro de la librería, contra la división de 2004: 3,78× a 256 bits, 5,06× a 512, 6,35× a 1024 y 7,65× a
   2048**; contra la de prefijos, de 2,2× a 3,4×. Resultados **idénticos dígito por dígito** a los de 2004, con
   signo, en todas las cotas y comas probadas.
3. **Con eso Chudnovsky le gana a Gauss–Legendre hasta ~83 decimales**: 0,68× a ~40, 0,93× a ~83 con 512
   bits y 0,88× con 1024. A ~170 todavía pierde (1,35×, antes 2,23×).
4. **No agrega hardware ni columnas**: usa las cinco columnas de doble longitud que ya usa la división de
   2004, y las instrucciones de 2002.
5. **El programa declara la cota del divisor** (`MAPK_divisor_corto_bits = d`), como un tipo. La máquina es
   SIMD y no puede elegir el camino mirando el dato de cada palabra.

---

## 1. Por qué una división corta

La división de 2004 hace `2·tam` pasos; en cada uno desplaza el divisor un bit y suma en doble longitud
(`2·tam` bits). Si el divisor es un entero chico, en cada paso **solo cambia una ventana de unos pocos
bits**: el resto nunca pasa del doble del divisor, y por encima de la ventana el resultado es todo ceros o
todo unos según un solo acarreo.

La ventana se mueve un bit por paso, y la máquina selecciona celdas por patrón: solo un bloque alineado de
tamaño potencia de dos es una instrucción. Por eso la división corta **desplaza el registro y no el
divisor** (la división con restauración clásica): la ventana queda fija arriba, alineada.

```
registro de doble longitud, una posición por bit
[ cociente que entra abajo | dividendo que sube | ventana de W: el resto ]

por cada bit:
  1. todo el registro sube una posición: el bit siguiente del dividendo entra en la ventana
  2. T = R - c, por prefijos, solo en la ventana                      12·log₂ W + 30
  3. el signo de T se difunde desde la celda de arriba a la ventana     3·log₂ W + 3
  4. donde T >= 0, R := T                                                4
  5. el bit del cociente baja hasta la celda que el desplazamiento dejó libre
```

El paso 1 cuesta 10 instrucciones; el 5, 2 más un salto por cada bit en uno de la distancia (`MAPK_lleva`:
el `q` viaja de celda en celda por saltos potencia de dos, sin columna extra).

## 2. Medido

### 2.1 El prototipo suelto

`tools/short_division/div_corta.cpp`: una celda por bit, 48 palabras por bloque, verificado contra la
división larga del anfitrión (cociente y resto), escalera de 13 saltos.

| dividendo | divisor | W | instrucciones por bit | resultado |
|---:|---:|---:|---:|---|
| 64 a 2048 bits | 14 bits | 16 | **111** | ok |
| 512 | 2 | 4 | 81 | ok |
| 512 | 6 | 8 | 96 | ok |
| 512 | 30 | 32 | 126 | ok |
| 512 | 62 | 64 | 141 | ok |

**`15·log₂ W + 51` por bit, exacto**, y no depende del ancho del dividendo: el ancho solo da la cantidad de
pasos. Profundidad de cadena 1 en las 14.208 instrucciones de una división de 128 bits trazada
(`tools/site_trace/`).

### 2.2 En la librería

`MAP_S_division_n` arma el dividendo `a` y el divisor `b` en las celdas impares del registro de doble
longitud (mitad baja y alta) y llama a `MAPOLUES_division_c2`, que deja `s = a·2^tam / b`. `src/l1/patch.py`
desvía esa llamada (solo la de punto fijo) a `MAPK_division_c2`, con el mismo contrato. Si el divisor es
`b = c·2^t` (`t`, la coma del divisor) con `|c| < 2^d`:

```
s = a·2^tam / b = a·2^(tam - t) / c        una división corta de 2·tam - t pasos
```

Con signo: `|a|` y `|c|` al entrar, y el cociente negado si `sA xor sB`, truncado hacia cero como el de 2004.
Las tres negaciones son `x := (x xor F) + f` (`F`, el signo difundido; `f`, el mismo en la posición de abajo):
una suma por prefijos sin necesitar una columna de ceros, porque las cinco columnas están ocupadas.

`bench/compara_division_corta.sh`, divisor de 14 bits, coma a 64 bits de arriba (el formato de Chudnovsky):

| ancho | 2004 | prefijos | **corta** | contra 2004 | contra prefijos |
|---:|---:|---:|---:|---:|---:|
| 256 | 137.973 | 80.629 | **36.509** | 3,78× | 2,21× |
| 512 | 329.987 | 174.339 | **65.238** | 5,06× | 2,67× |

Con 1024 bits: 778.513 de 2004, 375.057 de prefijos, **122.639** de la corta (6,35× y 3,06×); 48 divisiones
idénticas.

**Otras cotas y otras comas** (10 casos por ancho, 256 y 512 bits, con signo): **0 diferencias con 2004** en
todas.

| divisor | coma, bits desde arriba | 256 bits | 512 bits |
|---:|---:|---:|---:|
| 6 bits | 64 | 31.730 (4,35×) | 56.619 (5,83×) |
| 14 bits | 32 | 32.919 (4,19×) | 61.648 (5,35×) |
| 14 bits | 64 | 36.509 (3,78×) | 65.238 (5,06×) |
| 14 bits | 128 | 43.691 (3,16×) | 72.420 (4,56×) |
| 14 bits | 240 | 57.723 (2,39×) | 87.220 (3,78×) |
| 20 bits | 64 | 41.296 (3,34×) | 73.865 (4,47×) |

El costo crece con la cantidad de pasos, `2·tam − t`: cuanto más abajo la coma del divisor, más bits de
cociente hay que calcular. Con la coma a 240 bits de arriba (16 de fracción), siete cocientes quedan lejos de
`a / b` en el anfitrión, **igual que los de 2004**: es la precisión del formato, no de la división.

Con 2048 bits (4 casos): 1.814.815 de 2004, 803.103 de prefijos, **237.384** de la corta (**7,65×** y 3,38×),
idénticas. La ventaja crece con el ancho: la división de 2004 suma en doble longitud en cada paso, y la corta
siempre en `W` celdas.

**Una corrección que hizo falta**, y que vale para cualquier uso futuro de `MAPK_prefijos` en una
sub-región: la suma lee el acarreo del bit 0 de la celda de abajo. Cuando las instancias cubren todo el
registro, esa celda es el tope de la instancia anterior, buscada en la misma instrucción; en una ventana, es
una celda de afuera con un `q` de otra instrucción. La resta ya reescribía el bit 0 al final; la suma no. La
negación condicional lo reescribe (`x₀ = u₀ xor v₀`). No se tocó `MAPK_prefijos`, para no cambiar los ciclos
de la suma que ya están medidos.

### 2.3 Chudnovsky

`bench/pi_otros.cpp chudnovsky DEC ITER corta`: la división de cada término por `k³` y la inicial por
`640320³` (58 bits) van por la división corta; la final, que no es por un entero, por la de prefijos. Mismo
ancho y mismos decimales correctos que en `EXP-PI-BORWEIN-CHUDNOVSKY.md` §2.2:

| objetivo | ancho | Gauss–Legendre | Chudnovsky | **Chudnovsky, división corta** |
|---|---:|---:|---:|---:|
| ~40 correctos | 256 | 602.689 | 545.361 (0,90×) | **408.222 (0,68×)** |
| ~83 correctos | 512 | 1.511.210 | 2.070.396 (1,37×) | **1.398.552 (0,93×)** |
| ~83 correctos | 1024 | 3.212.007 | 4.385.898 (1,37×) | **2.838.792 (0,88×)** |
| ~170 correctos | 2048 | 7.844.821 | 17.473.194 (2,23×) | 10.621.248 (1,35×) |

Con 40 decimales pedidos (4 términos): 1.459.882 → 1.006.240. **Los dígitos son los mismos** con y sin
división corta en todos los casos.

## 3. Lo que esto NO dice

- **Que la división corta sirva para cualquier divisor.** Solo para enteros de pocos bits, y solo si el
  programa lo declara. Sin la declaración, o si el formato no deja lugar para la ventana (la coma del
  divisor por debajo de `W`), se usa la división de 2004.
- **Que Chudnovsky gane a cualquier precisión.** Sigue haciendo un término cada ~14 decimales; a ~170
  pierde. Lo que la haría ganar más arriba (división binaria con multiplicación rápida) no está.
- **Tiempo real.** Ciclos contados.

## 4. Cómo reproducirlo

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/short_division/div_corta.cpp /tmp/dc
/tmp/dc 512 14 512 6 512 62 2048 14          # n y d por pares; sale con 1 si algo falla
bash bench/compara_division_corta.sh 14 64 24 256 512
NSALTOS=13 bash src/l1/build.sh bench/pi_otros.cpp /tmp/pio
/tmp/pio chudnovsky 40 6 corta > d.txt && python3 bench/verifica_pi.py d.txt
```
