# π por Borwein y por Chudnovsky: medidos, Gauss–Legendre sigue ganando

**Capa de evidencia — experimento cerrado.** 23 de octubre de 2026
**Perfiles:** `2004`, `prefijos` (`docs/history/es/PERFILES.md`)
**Código:** `bench/pi_otros.cpp` · **Compara con:** `bench/pi_gl.cpp`
**Sigue a:** `EXP-PI-GAUSS-LEGENDRE.md` §3, que estimaba estos dos algoritmos

---

## 0. El resultado, en cinco líneas

1. **Con el mismo ancho y los mismos decimales correctos, Gauss–Legendre gana desde ~80 decimales**:
   Borwein de orden 4 cuesta **1,44×** a ~40 decimales y **1,50×** a ~170; Chudnovsky, **1,37×** a ~83 y
   **2,23×** a ~170.
2. **Chudnovsky gana solo a ~40 decimales**: 545.361 ciclos contra 602.689 (0,90×), porque con tres términos
   ya alcanza. Después hace un término cada ~14 decimales, cada uno con una división completa, y la cantidad
   de términos crece lineal con los dígitos; la de iteraciones de Gauss–Legendre, logarítmica.
3. **La estimación de `EXP-PI-GAUSS-LEGENDRE.md` §3 erró con Borwein**: decía que empataba; medido, cuesta
   ~1,5 veces. Con Chudnovsky acertó el orden (estimado ~1,6 M a 40 decimales; medido 1,46 M).
4. **Los dos dan los dígitos esperados** (calculados antes con precisión arbitraria) y **los mismos con la
   aritmética de 2004 y con la de prefijos**, en los 8 casos comparados.
5. **Lo que hace ganar a Chudnovsky en máquinas convencionales no está en esta librería**: división binaria
   y multiplicación rápida (§3).

> **Después** (`EXP-DIVISION-CORTA.md`, 23-oct-2026): con una división corta para el divisor `k³`, Chudnovsky
> pasa a 0,68× de Gauss–Legendre a ~40 decimales, 0,93× a ~83 (512 bits) y 0,88× (1024 bits); a ~170, 1,35×.

---

## 1. Los algoritmos

**Borwein de orden 4** (1985). Cada iteración cuadruplica los dígitos correctos:

```
y0 = sqrt(2) - 1      a0 = 6 - 4 sqrt(2)
r  = (1 - y^4)^(1/4)  y' = (1 - r) / (1 + r)
a' = a (1 + y')^4 - 2^(2k+3) y' (1 + y' + y'^2)        π = 1 / a
```

Por iteración: dos raíces (la raíz cuarta es dos raíces), una división y siete multiplicaciones. Al final,
una división. Variables con 8 bits de parte entera: con 4, la constante 6 desborda.

**Chudnovsky** (1988), la serie con que se calculan los récords, ~14,18 decimales por término:

```
M_k = M_(k-1) · (-24 (6k-5)(2k-1)(6k-1)) / (k^3 · 640320^3)
π   = 426880 sqrt(10005) / Σ M_k (13591409 + 545140134 k)
```

Versión directa: por término, tres multiplicaciones y una división (por `k³`); `1/640320³` se calcula una
vez. El término lineal se actualiza sumando `545140134`, porque **asignar una constante cuesta tanto como
varias sumas** (1.379 ciclos a 256 bits). Variables con 64 bits de parte entera, para que entren
`640320³ ≈ 2,6·10¹⁷` y `545140134 k`.

**Iteraciones y términos**, con la regla de `pi_gl.cpp` (la menor cantidad que da por lo menos
`decimales + 2` correctos), según tablas calculadas con `mpmath` a 3000 dígitos:

| | después de 1, 2, 3… |
|---|---|
| Gauss–Legendre | 2, 8, 18, 40, 83, 170, 344, 693 |
| Borwein de orden 4 | 8, 40, 170, 693, 2789 |
| Chudnovsky (términos) | 13, 27, 41, 55, 70, 84, 98, 112, 127, 141, 155, 169, … |

## 2. Medido

`clock_1` del cálculo, aritmética de prefijos, escalera de 13 saltos. El ancho es el de `pi.cpp` y
`pi_gl.cpp` para los decimales pedidos.

### 2.1 A igual cantidad de decimales pedidos

| decimales pedidos | ancho | Gauss–Legendre | Borwein de orden 4 | Chudnovsky |
|---:|---:|---:|---:|---:|
| 10 | 128 | 233.202 (18) | 406.182 (33) | **121.477** (13) |
| 20 | 256 | 602.689 (40) | 864.975 (40) | **400.770** (27) |
| 40 | 512 | 1.511.210 (83) | 2.602.409 (148) | **1.459.882** (55) |
| 80 | 1024 | **3.212.007** (83) | 5.533.892 (170) | 4.385.898 (84) |
| 160 | 2048 | **7.844.821** (170) | 11.738.386 (170) | 17.473.194 (169) |

Entre paréntesis, los decimales correctos. **Esta tabla engaña**: cada algoritmo avanza a saltos distintos, y
la regla `decimales + 2` le hace dar a cada uno una cantidad distinta de dígitos. Borwein, por ejemplo, pasa
de 40 a 170 en una iteración. La comparación justa es la siguiente.

### 2.2 A igual cantidad de decimales correctos, mismo ancho

Cada algoritmo con las iteraciones justas para llegar al objetivo (`bench/pi_otros.cpp ALG DEC ITER`):

| objetivo | ancho | Gauss–Legendre | Borwein de orden 4 | Chudnovsky |
|---|---:|---:|---:|---:|
| ~40 correctos | 256 | 602.689 (40; 4 it.) | 864.975 (40; 2 it.) — **1,44×** | **545.361** (41; 3 t.) — **0,90×** |
| ~83 correctos | 512 | **1.511.210** (83; 5 it.) | sin paso intermedio: 2 it. dan 40, 3 dan 148 (2.602.409) | 2.070.396 (84; 6 t.) — **1,37×** |
| ~83 correctos | 1024 | **3.212.007** (83; 5 it.) | ídem | 4.385.898 (84; 6 t.) — **1,37×** |
| ~170 correctos | 2048 | **7.844.821** (170; 6 it.) | 11.738.386 (170; 3 it.) — **1,50×** | 17.473.194 (169; 12 t.) — **2,23×** |

### 2.3 Con la aritmética de 2004 y con la escalera real

| 40 decimales pedidos | 2004, 13 saltos | prefijos, 13 saltos | 2004, escalera real | prefijos, escalera real |
|---|---:|---:|---:|---:|
| Gauss–Legendre | 2.293.710 | 1.511.210 | 2.309.618 | 1.576.270 |
| Borwein de orden 4 | 4.073.863 | 2.602.409 | 4.099.538 | 2.720.244 |
| Chudnovsky | 2.459.978 | 1.459.882 | 2.471.799 | 1.539.287 |

Con 10 y 20 decimales y la aritmética de 2004: Borwein 536.678 y 1.250.895, Chudnovsky 172.261 y 621.340.

**Los dígitos son idénticos** entre la aritmética de 2004 y la de prefijos en los 8 casos comparados
(Borwein y Chudnovsky a 10, 20 y 40 decimales con 13 saltos, y a 40 con la escalera real). En todos los
casos, los decimales correctos son los que predice la tabla de §1, salvo donde los limita el ancho (Borwein a
10 y 40 decimales pedidos: 33 y 148 en lugar de 40 y 170).

## 3. Por qué

**Borwein contra Gauss–Legendre.** Borwein hace la mitad de iteraciones, pero cada una lleva dos raíces, una
división y siete multiplicaciones, contra una raíz y dos multiplicaciones de Gauss–Legendre. Con los costos
medidos a 512 bits (raíz 3,38 multiplicaciones, división 4,11), una iteración de Borwein vale 17,9
multiplicaciones y una de Gauss–Legendre 5,4: **3,3 veces**. Con la mitad de iteraciones, y sumando lo que va
fuera del lazo (la raíz inicial; al final, una división en Borwein y una multiplicación y una división en
Gauss–Legendre), la cuenta da **1,44× a ~40 decimales y 1,50× a ~170: lo medido**. La estimación de
`EXP-PI-GAUSS-LEGENDRE.md` §3 ("empatan") contaba unas 6 multiplicaciones y una iteración de Borwein 2,7 veces
más cara; con las 7 multiplicaciones y la división reales, la relación es 3,3.

**Chudnovsky contra Gauss–Legendre.** El costo de Chudnovsky es lineal en los dígitos (un término cada ~14
decimales, y una división completa por término); el de Gauss–Legendre crece con el logaritmo de los dígitos
(una iteración más cada vez que se duplican). Con pocos dígitos gana la serie, porque arranca con 13
decimales en el primer término; desde ~80, gana la iteración, y la brecha crece. En un procesador
convencional Chudnovsky gana por otro lado: **división binaria** (evita las divisiones por término) y
**multiplicación rápida** (FFT), con la que los productos de enteros grandes de la división binaria son
baratos. Acá no hay ninguna de las dos.

## 4. Lo que esto NO dice

- **Que Chudnovsky pierda a miles de dígitos.** El simulador no alcanza esos anchos en tiempo razonable
  (`EXP-PI-GAUSS-LEGENDRE.md` §6). Con división binaria y una multiplicación de costo menor que `n·log n` la
  cuenta cambia; acá no se midió.
- **Que esta versión de Borwein o de Chudnovsky sea la mejor posible.** Son implementaciones directas de las
  fórmulas, sobre la librería tal cual.
- **Tiempo real.** Ciclos contados, como todo el proyecto.

## 5. Cómo reproducirlo

```bash
NSALTOS=13 bash src/l1/build.sh                  bench/pi_otros.cpp /tmp/pio       # prefijos
NSALTOS=13 bash tools/anomaly1024/build_conf.sh bench/pi_otros.cpp /tmp/pio04     # 2004
/tmp/pio borwein 20 > d.txt           # stderr: ciclos, iteraciones, decimales correctos
/tmp/pio chudnovsky 20 3 > d.txt      # tercer argumento: términos fijos (aquí, 3: ~40 correctos)
python3 bench/verifica_pi.py d.txt
python3 tools/reproduce/cifras.py --solo PI-OTROS
```
