# π por Gauss–Legendre en la librería de 2004: de 12× a 40 decimales a ~144× a 320

**Capa de evidencia — experimento cerrado.** 22 de octubre de 2026
**Perfiles:** `2004`, `prefijos` (`docs/history/es/PERFILES.md`)
**Código:** `bench/pi_gl.cpp` · **Compara con:** `repro/bench/pi.cpp` (congelado)
**Sigue a:** `EXP-ARITMETICA-PREFIJOS.md`

> **Pregunta del autor:** *¿conviene un algoritmo de π de orden 2, 4 o 9, o el mejor que haya? Depende de
> las cifras. El problema es alejarse del código original; pero sirve para demostrar que el procesador se
> adapta a cualquier algoritmo y puede calcular π en forma muy eficiente.*

---

## 0. El resultado, en cinco líneas

1. **Gauss–Legendre (orden 2) sobre la misma librería de 2004, con las mismas variables y el mismo ancho, da
   π a 40 decimales en 2,29 M ciclos contra 28,56 M del programa de 2008: 12,5×.** Con la aritmética de
   prefijos de `src/l1/`, **1,51 M: 18,9×**.
2. **Y da más dígitos correctos:** 83 contra 74 a 40 decimales, 40 contra 37 a 20.
3. **No se toca el original.** `repro/bench/pi.cpp` sigue siendo el programa de 2008 (radicales anidados),
   congelado porque de él depende la cita. Gauss–Legendre es un programa nuevo en `bench/` que usa la misma
   librería (`MapsVar`): la máquina de 2002 corre otro algoritmo sin cambiar nada de ella.
4. **La raíz por Newton no conviene en esta máquina** (§2): la multiplicación no es mucho más barata que la
   raíz bit a bit. La palanca es hacer menos raíces, no raíces más rápidas.
5. **Orden 2, 4 o 9:** con estas precisiones, orden 2 y orden 4 empatan; los de orden alto rinden recién con
   miles de dígitos, y el de orden 9 necesita raíces cúbicas que la librería no tiene (§3).
6. **A 320 decimales** (§6): 344 decimales correctos en **18,8 M ciclos**. El programa de 2008 necesitaría,
   estimado, **2.700 M** para los mismos 320 decimales pedidos: **~144×**. A igual cantidad de dígitos
   correctos, **~32×**, y la brecha sigue creciendo con los dígitos.

---

## 1. Los números

`clock_1` del cálculo (sin crear variables ni imprimir), mismo ancho de variable que `pi.cpp`
(`tamVar` = 128 / 256 / 512 a 10 / 20 / 40 decimales).

**Escalera de 13 saltos:**

| decimales | radicales anidados, 2004 | radicales, prefijos | **Gauss–Legendre, 2004** | **Gauss–Legendre, prefijos** |
|---:|---:|---:|---:|---:|
| 10 | 1.338.434 | 1.013.105 | **303.540** (4,4×) | **233.202** (5,7×) |
| 20 | 6.187.140 | 4.323.345 | **849.050** (7,3×) | **602.689** (10,3×) |
| 40 | 28.557.877 | 18.518.427 | **2.293.710** (12,5×) | **1.511.210** (**18,9×**) |

**Escalera real de 10 saltos (la de la reproducción):**

| decimales | radicales anidados, 2004 | **Gauss–Legendre, 2004** | **Gauss–Legendre, prefijos** |
|---:|---:|---:|---:|
| 20 | 6.187.140 | **849.050** | **602.689** |
| 40 | 28.756.021 | **2.309.618** (12,5×) | **2.149.710** (13,4×) |

Con la escalera real, a 40 decimales las sumas internas de la multiplicación y la raíz son de 1024 bits y
la escalera llega a 512 celdas: con el código de entonces, los prefijos no aplicaban ahí
(`EXP-ANOMALIA-1024.md`). La fila de 20 decimales decía 6.268.894, tomado de `PI-VERIFICATION.md`, que no
se reproduce: medido con `repro/build.sh`, 6.187.140 (ver la fe de erratas de ese documento). **Corregido después** (`EXP-PREFIJOS-ESCALERA-REAL.md`): repitiendo el último
nivel, Gauss–Legendre con prefijos y la escalera real baja a **1.576.270** (18,2× contra el programa de
2008), y el programa de 2008 con prefijos, a 19.509.147.

**Decimales correctos** (contados contra π):

| decimales pedidos | radicales anidados | Gauss–Legendre |
|---:|---:|---:|
| 10 | 18 | 18 |
| 20 | 37 | **40** |
| 40 | 74 | **83** |

Contados como decimales, sin el 3 (`bench/verifica_pi.py`). **Fe de erratas:** la primera versión de esta
tabla decía 75 a 40 decimales, tomado de la reproducción, cuyo verificador cuenta dígitos *con* el 3 (75
dígitos = 74 decimales). A 10 y 20 decimales las cifras ya eran decimales.

Gauss–Legendre da **los mismos dígitos** con las dos aritméticas, 2004 y prefijos, en los tres tamaños.

**Por qué gana tanto:** los radicales anidados hacen **una raíz por cada 4 bits** del ancho (128 raíces a
40 decimales). Gauss–Legendre duplica los dígitos en cada iteración: **6 raíces**, 11 multiplicaciones y
una división a 40 decimales. La brecha crece con los dígitos: las raíces del método de 2008 crecen como el
ancho; las iteraciones de Gauss–Legendre, como su logaritmo.

## 2. Por qué no la raíz por Newton

Costos medidos a 512 bits con la aritmética de prefijos (`EXP-ARITMETICA-PREFIJOS.md`): multiplicación
42.399, división 174.339, raíz bit a bit 143.471.

| raíz | qué cuesta | a 512 bits |
|---|---|---:|
| bit a bit (2004 + prefijos) | una suma de doble longitud por bit | **143.471** |
| Newton clásico, `x ← (x + a/x)/2` | una división por iteración | > 174.339 por iteración |
| Newton de la raíz inversa, solo multiplicaciones | ~3 multiplicaciones por iteración; con precisión creciente, ~6 en total | **~250.000** |

En una máquina convencional la multiplicación es mucho más barata que una raíz bit a bit, y Newton gana. En
MAP las dos crecen como `n·log n` y la raíz bit a bit equivale a ~3,4 multiplicaciones: **Newton pierde**.
Es una estimación sobre costos medidos, no una implementación.

## 3. Orden 2, 4 o 9

Estimación con los mismos costos, π a 40 decimales:

| algoritmo | por iteración | iteraciones | total estimado |
|---|---|---:|---:|
| radicales anidados (2008) | 1 raíz | 128 | 18,5 M (medido) |
| **Gauss–Legendre (orden 2)** | 1 raíz + 2 multiplicaciones | 5 + 1 división | ~1,6 M → **1,51 M medido** |
| Borwein orden 4 | 2 raíces + 1 división + ~6 multiplicaciones | ~3 | ~1,5-2 M |
| Borwein orden 9 | raíces cúbicas (no hay en la librería: Newton) | ~2 | peor |
| Chudnovsky | ~2 divisiones + 2 multiplicaciones por término | ~3 términos + 1 raíz + 1 división | ~1,6 M |
| Machin (arcotangentes) | 2 divisiones por término | ~30 | ~10 M |

**Con estas precisiones, orden 2 y orden 4 empatan:** el de orden 4 hace la mitad de iteraciones, pero cada
una cuesta ~2,7 veces más. Los de orden alto y Chudnovsky con división binaria rinden con miles de dígitos,
que el simulador no alcanza a correr en tiempo razonable (cada instrucción recorre todo el bloque). **Machin
pierde** en MAP porque la división es la operación más cara.

> **Medido después** (`EXP-PI-BORWEIN-CHUDNOVSKY.md`, 23-oct-2026). **Borwein no empata: cuesta 1,44× a ~40
> decimales correctos y 1,50× a ~170**; la iteración lleva 7 multiplicaciones y una división, y sale 3,3
> veces más cara que la de Gauss–Legendre, no 2,7. **Chudnovsky** (versión directa, una división por término)
> gana solo a ~40 decimales (0,90×) y pierde después: 1,37× a ~83, 2,23× a ~170. A 40 decimales pedidos,
> 1.459.882 ciclos medidos contra ~1,6 M estimados.

## 4. Lo que esto NO dice

- **Que π sea el punto fuerte de MAP.** Es una prueba de aceptación: obliga a que todas las operaciones
  funcionen encadenadas. Que Gauss–Legendre corra muestra que la librería sirve para otros algoritmos.
- **Más de 83 dígitos con este ancho.** El ancho es el de `pi.cpp` (dos veces los bits necesarios). Con una
  iteración más y el mismo ancho, Gauss–Legendre podría dar más; no se probó.
- **Orden 4 y Chudnovsky medidos.** Son estimaciones con los costos medidos de cada operación.
- **Tiempo real.** Ciclos contados, como todo el proyecto.

## 6. Muchos más decimales: 80, 160 y 320

Gauss–Legendre corre en minutos de simulación donde el programa de 2008 tardaría horas o días. **Medido:**

| decimales pedidos | ancho | iteraciones | ciclos, aritmética 2004 | ciclos, prefijos | decimales correctos |
|---:|---:|---:|---:|---:|---:|
| 80 | 1.024 | 5 | 5.256.755 | **3.212.007** | 83 |
| 160 | 2.048 | 6 | 13.713.100 | **7.844.821** | 170 |
| 320 | 4.096 | 7 | 34.947.047 | **18.777.017** | **344** |

Escalera de 13 saltos a 80 y 160; de 14 a 320 (la multiplicación interna de 4.096 bits salta 8.192 celdas).
**Las dos aritméticas dan los mismos dígitos** en los tres tamaños. Contados con `bench/verifica_pi.py`
(Machin en enteros de Python, sin dependencias).

**El programa de 2008, estimado.** Hace una raíz cada 4 bits del ancho más unas sumas. El modelo
`raíces × costo medido de una raíz` da 1,29 M / 6,09 M / 28,3 M contra 1,34 M / 6,19 M / 28,56 M medidos a
10 / 20 / 40 decimales (subestima de 1 a 4 %). Con el costo de la raíz medido a cada ancho
(`EXP-ARITMETICA-PREFIJOS.md` §5.3, y 4.096 bits medido para esto: 2.642.043 con 2004, 1.405.051 con
prefijos, mismo resultado):

| decimales pedidos | raíces | **2008, estimado** | 2008 con prefijos, estimado | Gauss–Legendre (2004) | **Gauss–Legendre (prefijos)** |
|---:|---:|---:|---:|---:|---:|
| 80 | 256 | 131 M | 79 M | 25× | **41×** |
| 160 | 512 | 597 M | 338 M | 44× | **76×** |
| 320 | 1.024 | 2.706 M | 1.439 M | 77× | **144×** |

**A igual cantidad de dígitos correctos** la comparación es más justa, porque el método de 2008 da más
decimales correctos que los pedidos (18 / 37 / 74 a 10 / 20 / 40; ~1,85 por decimal pedido, extrapolado):

| | dígitos correctos | ciclos | contra Gauss–Legendre (prefijos) |
|---|---:|---:|---:|
| 2008 a 80 decimales (estimado) | ~150 | 131 M | — |
| Gauss–Legendre a 160 | 170 | 7,8 M | **17×** menos |
| 2008 a 160 decimales (estimado) | ~300 | 597 M | — |
| Gauss–Legendre a 320 | 344 | 18,8 M | **32×** menos |

**La brecha se duplica cada vez que se duplican los dígitos.** El método de 2008 hace el doble de raíces y
cada raíz cuesta ~2,2 veces más (~4,5× por duplicación). Gauss–Legendre hace una iteración más y cada
operación cuesta ~2,2 veces más (~2,4× por duplicación).

**Tiempo de simulación** (para tener idea de qué se puede correr): 320 decimales llevan ~15-17 minutos en
este contenedor. El programa de 2008 a 320 decimales, a la misma velocidad de simulación, llevaría varios
días; por eso se estima.

> **Medido después** (23 de octubre de 2026, `EXP-SIMULADOR-RAPIDO.md` §3), con el simulador rápido, que da
> los mismos ciclos que el de 2004: el programa de 2008 a 80 / 160 / 320 decimales hace **131,1 M / 597,9 M /
> 2.708 M** ciclos con la aritmética de 2004 y **79,3 M / 338,4 M / 1.440 M** con prefijos, con **151 / 305 /
> 614** decimales correctos. Las estimaciones de arriba se confirman, todas dentro del 0,4 %.

## 7. Cómo reproducirlo

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh bench/pi_gl.cpp /tmp/pigl      # aritmetica de 2004
NSALTOS=13 bash src/l1/build.sh                  bench/pi_gl.cpp /tmp/pigl_ks   # prefijos
/tmp/pigl 40 > digitos.txt        # stderr: ciclos, iteraciones y decimales correctos
NSALTOS=13 bash tools/anomaly1024/build_conf.sh repro/bench/pi.cpp /tmp/pi && /tmp/pi 40   # el de 2008
NSALTOS=14 bash src/l1/build.sh bench/pi_gl.cpp /tmp/pigl14 && /tmp/pigl14 320 > d.txt   # ~17 min
python3 bench/verifica_pi.py d.txt                                                      # 344 correctos
```
