# Demanda y costo: los ciclos de π en cualquier perfil, sin volver a medirlos

**Capa de evidencia — experimento cerrado.** 9 de noviembre de 2026
**Perfiles:** `2004`, `prefijos`, `prefijos+csa` (`docs/history/es/PERFILES.md`)
**Código:** `tools/demanda/` (`ganchos.c`, `patch.py`, `costos.cpp`, `demanda.py`) · **Reproducción:** `cifras.py`,
grupos `DEMANDA` y `DEMANDA-GRANDE`
**Sigue a:** `PERFILES.md` §4 (los documentos vivos seguían dependiendo de la torre) y la separación entre demanda
y costo de la escalera (`EXP-ANOMALIA-1024.md` §7.3)

---

## Fe de erratas, 1-dic-2026: cascadas simétricas

**La columna `prefijos+csa` cambió** (`tools/simetrica/RESULTADO.md`; `EXP-MULTIPLICACION-CARRY-SAVE.md`, fe de
erratas). La multiplicación con carry-save corría la paridad con un `op3` sobre toda la palabra, y eso solo valía
porque en el simulador de 2004 las operaciones 2 y 3 no encadenan. Con cascadas simétricas, que es lo que dice el
autor, encadenan. Ahora el corrimiento va en dos mitades, y cuesta `5n` instrucciones más:

```
multiplicación con carry-save:  n·L + 31n + 22L + 123     (antes n·L + 26n + 22L + 123)
```

El modelo no cambia: la demanda es la misma, y con la referencia nueva (`n·L + 31n + 22L + 123 − 16`: 20.785 a 512
bits y 86.365 a 2.048) **sigue prediciendo exacto** todas las corridas que mide `cifras.py`. Las demás filas se
midieron una por una, y también coinciden. `2004` y `prefijos` no cambian. **Las tablas del cuerpo quedan como
estaban el 9-nov-2026; las vigentes son estas.**

| programa | saltos | `prefijos+csa`, antes | **`prefijos+csa`, ahora** |
|---|---:|---:|---:|
| Gauss–Legendre 10 | 13 | 196.984 | **201.464** |
| Gauss–Legendre 20 | 13 | 501.511 | **513.031** |
| Gauss–Legendre 40 | 13 | 1.245.472 | **1.273.632** |
| Gauss–Legendre 40 | 10 | 1.310.532 | **1.338.692** |
| Gauss–Legendre 80 | 13 | 2.645.089 | **2.701.409** |
| Gauss–Legendre 160 | 13 | 6.422.855 | **6.555.975** |
| Borwein 20 | 13 | 707.587 | **725.507** |
| Borwein 40 | 13 | 2.095.091 | **2.148.851** |
| Borwein 40 | 10 | 2.212.926 | **2.266.686** |
| Borwein 160 | 13 | 9.441.364 | **9.656.404** |
| Chudnovsky 20, 3 términos | 13 | 466.667 | **475.627** |
| Chudnovsky 40 | 13 | 1.218.302 | **1.243.902** |
| Chudnovsky 40, 6 términos | 13 | 1.683.868 | **1.724.828** |
| Chudnovsky 40 | 10 | 1.297.707 | **1.323.307** |
| Chudnovsky 160 | 13 | 13.754.206 | **14.102.366** |
| Chudnovsky 20, 3 términos, división corta | 13 | 329.528 | **338.488** |
| Chudnovsky 40, 6 términos, división corta | 13 | 1.012.024 | **1.052.984** |
| Chudnovsky 160, división corta | 13 | 6.902.260 | **7.250.420** |

**Dónde gasta π** (§4), con `prefijos+csa`:

| | raíces | multiplicaciones | divisiones | sumas y restas | el resto (`B`) | total |
|---|---:|---:|---:|---:|---:|---:|
| Gauss–Legendre 40 | 860.730 (68 %) | 228.635 (18 %) | 174.323 (14 %) | 2.748 | 7.196 (0,6 %) | 1.273.632 |
| Chudnovsky 160, corta | 659.559 (9 %) | 2.936.410 (40 %) | 3.588.281 (49 %) | 4.224 | 61.946 (0,9 %) | 7.250.420 |


---

## 0. El resultado, en cinco líneas

(Las cifras de esta sección y de las siguientes son las del 9-nov-2026, antes de la fe de erratas de arriba.)

1. **Un programa de π pide a la librería una cantidad fija de operaciones**, y esa demanda es la misma con
   cualquier perfil: mismas llamadas, mismas formas, mismas cantidades (medido en 18 programas, tres perfiles,
   dos escaleras).
2. **El costo de una llamada es el costo de referencia de la operación más un δ por la ubicación de sus
   operandos y su coma**, y ese δ tampoco depende del perfil.
3. **Entonces** `ciclos = B + Σ llamadas × referencia(operación, ancho, perfil)`, con `B` fijo por programa.
   Desde la demanda medida con `2004` se predicen los ciclos con `prefijos` y con `prefijos+csa`: **51 de 51
   predicciones exactas, al ciclo**, entre ellas todas las cifras de π que citan los documentos.
4. **La referencia de cada operación es su ley menos 16** (la copia del resultado que hace la capa C++): un
   perfil nuevo no necesita volver a correr π, alcanza con sus leyes.
5. **Dónde gasta π** queda medido. Gauss–Legendre a 40 decimales, perfil vigente: 69 % en las raíces, 16 % en
   las multiplicaciones, 14 % en la división, **0,6 %** en todo lo demás.

---

## 1. La idea

La aritmética es una torre (`PERFILES.md` §0): una mejora abajo cambia los ciclos de todo lo de arriba. Los
perfiles evitan reescribir los experimentos cerrados, pero los documentos vivos tenían que volver a medir π
con cada perfil. Con la escalera pasó lo mismo, y se resolvió separando lo que pide la suma de lo que cuesta
servirlo (`EXP-ANOMALIA-1024.md` §7.3). Acá se hace lo mismo un piso más arriba: lo que pide un programa de π
de lo que cuesta cada operación.

## 2. Cómo se mide

**El reparto.** La librería se compila con `-finstrument-functions` (`tools/demanda/ganchos.c`). Cada
instrucción se atribuye a la llamada de la capa C++ a la librería que la contiene (la función de primer nivel).
La suma de las llamadas es `clock_1` al ciclo. Los programas de π del banco (`bench/pi_gl.cpp`,
`bench/pi_otros.cpp`) imprimen los límites del tramo que miden cuando se pide la demanda (`DEMANDA_OUT`), y
solo se cuenta ese tramo. Su salida normal no cambia.

**La forma.** Las 45 funciones de entrada (`MAP_S_*_n`) se envuelven sobre la copia de las fuentes
(`tools/demanda/patch.py`). Cada llamada de primer nivel anota su nombre y la forma de sus operandos (ancho y
coma, o mantisa y exponente) y los enteros que recibe, como los bits de un desplazamiento. Los datos no se
anotan. En la división se anota además el divisor corto declarado y la coma: el costo de la división corta
depende de cuántos bits del cociente calcula.

**Lo que se encontró al medir.** Una misma operación con la misma forma no siempre cuesta lo mismo: la
multiplicación de 512 bits de Gauss–Legendre cuesta 42.496 en unas llamadas y 42.508 en otras, según dónde
quedaron sus operandos en el bloque (la rutina de 2004 tiene ramas por ubicación). **Esa diferencia no depende
del perfil**:

| Gauss–Legendre, 40 decimales | `2004` | `prefijos` | `prefijos+csa` |
|---|---:|---:|---:|
| multiplicación, dos ubicaciones | 56.832 / 56.844 | 42.496 / 42.508 | 18.338 / 18.350 |
| resta, dos ubicaciones | 316 / 328 | 162 / 174 | 162 / 174 |
| sobre la referencia | +113 / +125, −12 / 0 | +113 / +125, −12 / 0 | +113 / +125, −12 / 0 |

**La referencia.** `tools/demanda/costos.cpp` hace una llamada de cada operación en una dimensión recién
creada, a coma 0 (la división corta, a la coma del programa), con los mismos ganchos. Las cinco operaciones
que cambian entre estos perfiles son la suma, la resta, la multiplicación, la división y la raíz cuadrada;
todo lo demás (copias, desplazamientos, conversiones) cuesta lo mismo en los tres.

**El modelo.** Para un programa, `B` es su total menos `Σ llamadas × referencia` en el perfil con que se midió.
Con otro perfil: `ciclos = B + Σ llamadas × referencia del otro perfil`.

## 3. Verificación

Demanda medida con `2004`; con división corta, con `prefijos` (en `2004` no existe). Cada predicción se compara
con una corrida de ese perfil. En cada celda, el valor predicho, **igual al medido** en todos los casos:

| programa | saltos | `B` | `2004` | `prefijos` | `prefijos+csa` |
|---|---:|---:|---:|---:|---:|
| Gauss–Legendre 10 | 13 | 4.830 | 303.540 | 233.202 | 196.984 |
| Gauss–Legendre 20 | 13 | 5.964 | 849.050 | 602.689 | 501.511 |
| Gauss–Legendre 40 | 13 | 7.196 | 2.293.710 | 1.511.210 | 1.245.472 |
| Gauss–Legendre 40 | 10 | 7.196 | 2.309.618 | 1.576.270 | 1.310.532 |
| Gauss–Legendre 80 | 13 | 8.069 | 5.256.755 | 3.212.007 | 2.645.089 |
| Gauss–Legendre 160 | 13 | 9.510 | 13.713.100 | 7.844.821 | 6.422.855 |
| Borwein 20 | 13 | 5.411 | 1.250.895 | 864.975 | 707.587 |
| Borwein 40 | 13 | 6.959 | 4.073.863 | 2.602.409 | 2.095.091 |
| Borwein 40 | 10 | 6.959 | 4.099.538 | 2.720.244 | 2.212.926 |
| Borwein 160 | 13 | 8.996 | 21.449.451 | 11.738.386 | 9.441.364 |
| Chudnovsky 20, 3 términos | 13 | 14.287 | 838.213 | 545.361 | 466.667 |
| Chudnovsky 40 | 13 | 19.974 | 2.459.978 | 1.459.882 | 1.218.302 |
| Chudnovsky 40, 6 términos | 13 | 26.872 | 3.468.252 | 2.070.396 | 1.683.868 |
| Chudnovsky 40 | 10 | 19.974 | 2.471.799 | 1.539.287 | 1.297.707 |
| Chudnovsky 160 | 13 | 62.042 | 34.565.016 | 17.473.194 | 13.754.206 |
| Chudnovsky 20, 3 términos, división corta | 13 | 14.263 | — | 408.222 | 329.528 |
| Chudnovsky 40, 6 términos, división corta | 13 | 26.824 | — | 1.398.552 | 1.012.024 |
| Chudnovsky 160, división corta | 13 | 61.946 | — | 10.621.248 | 6.902.260 |

**51 de 51 exactas**, y en las 51 la demanda medida con el perfil predicho es idéntica a la usada para
predecir. Todas son cifras que los documentos ya citaban (`EXP-PI-GAUSS-LEGENDRE.md`,
`EXP-PI-BORWEIN-CHUDNOVSKY.md`, `EXP-DIVISION-CORTA.md`, `REPORT.md` / `INFORME.md`). `B` es el mismo con 13
saltos que con la escalera real: tampoco depende de la escalera. Y con división corta `B` es casi el de la misma
serie sin ella (14.263 contra 14.287): lo que no es aritmética es lo mismo.

## 4. La demanda, y dónde gasta π

Llamadas por operación y ancho, en el tramo que mide cada programa:

| programa | suma | resta | multiplicación | división | raíz | `B` |
|---|---|---|---|---|---|---:|
| Gauss–Legendre 40 (512 bits) | 6 | 10 | 11 | 1 | 6 | 7.196 |
| Gauss–Legendre 160 (2048 bits) | 7 | 12 | 13 | 1 | 7 | 9.510 |
| Borwein 40 (512 bits) | 12 | 11 | 21 | 4 | 7 | 6.959 |
| Borwein 160 (2048 bits) | 12 | 11 | 21 | 4 | 7 | 8.996 |
| Chudnovsky 40, 6 términos (512 bits) | 10 | — | 16 | 7 | 1 | 26.872 |
| Chudnovsky 160 (2048 bits) | 22 | — | 34 | 13 | 1 | 62.042 |
| Chudnovsky 160, división corta | 22 | — | 34 | 1 + 12 cortas | 1 | 61.946 |

Referencias (13 saltos), en instrucciones por llamada:

| operación | ancho | `2004` | `prefijos` | `prefijos+csa` |
|---|---:|---:|---:|---:|
| suma | 512 / 2048 | 280 / 389 | 168 / 192 | 168 / 192 |
| resta | 512 / 2048 | 328 / 445 | 174 / 198 | 174 / 198 |
| multiplicación | 512 / 2048 | 56.719 / 286.371 | 42.383 / 185.507 | **18.225 / 76.125** |
| división | 512 / 2048 | 329.971 / 1.814.799 | 174.323 / 803.087 | 174.323 / 803.087 |
| raíz cuadrada | 512 / 2048 | 221.279 / 1.165.415 | 143.455 / 659.559 | 143.455 / 659.559 |

**Cada referencia es el costo de la operación que citan los documentos menos 16**: la medición de `c = a OP b`
incluye una copia del resultado (16 instrucciones a cualquier ancho) que la llamada de la librería no
incluye. Para las operaciones con ley exacta la tabla sale de la ley: la suma de 2004 a 128 bits,
`2,5·49 + 4,5·7 + 53 − 16 = 191`; la multiplicación con carry-save a 512, `n·L + 26n + 22L + 123 − 16 = 18.225`.

**Dónde gasta π**, con el perfil vigente (`prefijos+csa`):

| | raíces | multiplicaciones | divisiones | sumas y restas | el resto (`B`) | total |
|---|---:|---:|---:|---:|---:|---:|
| Gauss–Legendre 40 | 860.730 (69 %) | 200.475 (16 %) | 174.323 (14 %) | 2.748 | 7.196 (0,6 %) | 1.245.472 |
| Chudnovsky 160, corta | 659.559 (10 %) | 2.588.250 (37 %) | 3.588.281 (52 %) | 4.224 | 61.946 (0,9 %) | 6.902.260 |

En Gauss–Legendre, con la multiplicación con carry-save, la raíz bit a bit pasa a ser lo que domina. Es lo que
hace que la raíz por Newton valga la pena (`REPORT.md` §7.3, estimación).

## 5. Qué cambia

- **Un perfil nuevo se evalúa sin correr π.** Con su tabla de referencias —o sus leyes exactas menos 16— y la
  demanda ya medida, `demanda.py` da los ciclos de los 18 programas. Correrlos queda como verificación.
- **Las cifras de π de los documentos vivos son derivadas.** Dependen de una tabla de demanda (que no cambia
  con la aritmética) y de una de referencias por perfil. `cifras.py` controla que la predicción siga dando lo
  que dicen los documentos (grupos `DEMANDA`, `DEMANDA-GRANDE`).
- **Qué operación conviene mejorar se lee de la tabla.** No hace falta medir el programa entero para saber qué
  pesa.

## 6. Lo que esto NO dice

- **Que valga para cualquier perfil.** Vale para perfiles que cambian solo estas cinco operaciones. Uno que
  cambie las copias o los desplazamientos tendría que agregarlas a la lista (`ARIT` en `demanda.py`). Que el δ
  por ubicación no dependa del perfil está medido en estos tres, no demostrado: un perfil que reescriba la
  ubicación de los operandos (como lo hace la rutina de 2004 por ramas) podría cambiarlo. La verificación lo
  detecta, porque la predicción deja de ser exacta.
- **El programa de 2008.** `repro/bench/pi.cpp` está congelado y no marca su tramo; queda afuera. Hace una raíz
  cada 4 bits del ancho y casi nada más (`REPORT.md` §7.1).
- **Que la demanda sea la del algoritmo.** Es la de estos programas sobre la capa C++ de 2008, con sus
  temporales y copias. Otra capa (la `L2` planeada en `src/README.md`) tendría otra demanda.

## 7. Cómo reproducirlo

```bash
# un programa: la demanda, B, y la prediccion contra la medicion en los tres perfiles
python3 tools/demanda/demanda.py predice --saltos 13 --desde 2004 bench/pi_gl.cpp 40
# las 18 filas de §3 (sale con 1 si alguna no da exacto; ~25 min con el simulador rapido)
python3 tools/demanda/demanda.py verifica --desde 2004
# las tablas de §4
python3 tools/demanda/demanda.py tablas
```
