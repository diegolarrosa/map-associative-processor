# Prefijos con la escalera real y en punto flotante

**Capa de evidencia — experimento cerrado.** 22 de octubre de 2026
**Perfiles:** `2004`, `prefijos` (`docs/history/es/PERFILES.md`)
**Código:** `src/l1/mapk_suma.c`, `src/l1/patch.py` · **Bancos:** `bench/compara_ks.sh`,
`bench/compara_flot.sh` (nuevo), `bench/flotante_ks.cpp` (nuevo)
**Sigue a:** `EXP-ARITMETICA-PREFIJOS.md`

---

## 0. El resultado, en cinco líneas

1. **La aritmética de prefijos ya funciona con la escalera real de 10 saltos.** Antes no aplicaba cuando el
   ancho pasaba el salto máximo (1024 bits o más). Ahora, en ese caso, repite el último nivel disponible.
2. **Con la escalera real, a 1024 bits:** suma 1,64×, resta 1,82×, multiplicación 1,37×, división 1,64×,
   raíz 1,41×. Resultados idénticos a los de 2004 en todos los casos.
3. **π con la escalera real:** el programa de 2008 baja de 28,76 M a **19,51 M** ciclos (1,47×), con los
   mismos dígitos. Gauss–Legendre baja de 2,15 M a **1,58 M**: **18,2×** contra el programa de 2008.
4. **Punto flotante:** la suma de mantisas va por prefijos. Suma y resta ganan poco (≤ 6 % a mantisa
   256), porque su costo está en alinear y normalizar, que ya son logarítmicos. La multiplicación gana hasta
   1,13× y la división hasta **1,58×**, porque usan por dentro las de punto fijo.
5. **Trampa de formato de 2004:** el exponente tiene que alcanzar para el valor **más el ancho de la
   mantisa**. Con mantisa 128 y exponente 8, `0,1 × 1` da `1,2·10⁷⁶`, sin aviso. Con exponente 12 o más, bien.

---

## 1. Pasado el salto máximo: repetir el último nivel

El nivel `k` de la suma por prefijos lee a la celda que está `2^k` bits más abajo, con un solo salto de la
escalera. Con la escalera real (saltos de 1 a 512 celdas, variables a paso 2), el nivel más alto disponible
es el de 256 bits. Una suma de 1024 bits necesita además el de 512, que la escalera no tiene. Hasta ahora,
en ese caso se usaba la suma de 2004.

**La solución no necesita columnas ni instrucciones nuevas.** Después del último nivel disponible,
`m − 1`, cada bit tiene G y K de un rango de `2^m` bits. Repetir el nivel `m − 1` combina ese rango con el
de la celda `2^(m−1)` más abajo, que se solapa con él. Los rangos solapados dan G y K correctos, por el
mismo argumento que permite leer a la vecina ya actualizada (el bit decisivo más cercano es el mismo). Cada
repetición extiende el rango `2^(m−1)` bits. Para cubrir `2^L` bits hacen falta
`2^(L−m+1) − 2` repeticiones de 12 instrucciones, en lugar de `L − m` niveles.

Es la misma serialización que hace la suma de 2004 pasado el salto máximo (`EXP-ANOMALIA-1024.md`): la
cantidad de pasos se duplica por cada nivel ausente. Por eso la ventaja se achica con el ancho (§2).

## 2. Punto fijo con la escalera real

`bench/compara_ks.sh` con `NSALTOS=10`, ciclos por operación (no dependen del dato):

| bits | suma 2004 | suma prefijos | | resta | | mult | | div | | raíz | |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 256 | | | | | | 25.173 → 20.245 | 1,24× | 137.973 → 80.629 | 1,71× | 95.083 → 66.411 | 1,43× |
| 512 | 296 | 184 | 1,61× | | | 57.250 → 42.914 | 1,33× | 331.014 → 187.654 | 1,76× | 222.831 → 151.151 | 1,47× |
| 1.024 | 360 | 220 | **1,64×** | 412 → 226 | **1,82×** | 131.774 → 95.934 | **1,37×** | 788.806 → 481.606 | **1,64×** | 525.441 → 371.841 | **1,41×** |
| 2.048 | 442 | 292 | 1,51× | 500 → 298 | 1,68× | | | | | | |
| 4.096 | 558 | 436 | 1,28× | | | | | | | | |

**Resultados:** 0 diferencias con la librería de 2004 y 0 diferencias con el anfitrión (60 sumas, 24
restas, 18 de cada una de las otras). Con la escalera de 13 saltos los ciclos no cambian (2048 bits: 405
→ 208, como antes): ahí no hay niveles ausentes. **Con celdas de 16 bits** (`NBITS=16`), mismos ciclos y
mismos resultados (suma a 1024 y 4096, división a 512 y 1024, raíz a 1024).

## 3. π con la escalera real

| | 2004 | prefijos | |
|---|---:|---:|---:|
| radicales anidados (2008), 40 decimales | 28.756.021 | **19.509.147** | 1,47× |
| Gauss–Legendre, 40 decimales | 2.309.618 | **1.576.270** | 1,47× |
| Gauss–Legendre contra el programa de 2008 | 12,5× | **18,2×** | |

Los dígitos son **idénticos carácter por carácter** a los de la librería de 2004 en los dos programas.
(`pi.cpp` da 74 decimales correctos. El verificador de la reproducción dice 75 porque cuenta dígitos
con el 3. `EXP-PI-GAUSS-LEGENDRE.md` §1 tenía 75 en la columna de decimales; quedó corregido ahí.)

Esto corrige `EXP-PI-GAUSS-LEGENDRE.md` §1, que decía que con la escalera real los prefijos no aplicaban a
40 decimales: era cierto con el código de entonces.

## 4. Punto flotante

### 4.1 Dónde se van los ciclos

Traza de una suma flotante, mantisa 32, exponente 8 (`tools/site_trace/`, 948 ciclos):

| parte | ciclos | |
|---|---:|---:|
| normalización (`MAPLUSE_normaliza_2bs` y lo que llama) | ~240 | 25 % |
| las tres sumas de punto fijo (dos de exponente, una de mantisa) y los complementos | ~200 | 21 % |
| alineación (`MAPLUSE_flot_ordena_la_coma` y lo que llama) | ~160 | 17 % |
| el resto: datos inversos, corrección de cero, redondeo, copias, envoltorio | ~350 | 37 % |

La normalización y la alineación ya son logarítmicas: desplazan en potencias de 2 condicionadas por los
bits de la cantidad. Los prefijos no tienen nada que agregar ahí. Las sumas de exponente son de 8 a 16 bits,
debajo del umbral. Queda la suma de mantisas, que `src/l1/patch.py` ahora desvía a `MAPK_suma_c2`.

### 4.2 Medido

`bench/compara_flot.sh`, exponente 16, 12 casos por operación y por ancho: signos cruzados, exponentes muy
distintos, cancelación casi total y pseudoaleatorios entre 2⁻²⁰ y 2²⁰.

| mantisa | suma | resta | mult | div |
|---:|---:|---:|---:|---:|
| 32 | 1.020 → 1.020 | 1.052 → 1.052 | 4.960 → 4.960 | 11.908 → 10.500 (1,13×) |
| 64 | 1.152 → 1.130 | 1.188 → 1.166 | 9.893 → 9.541 (1,04×) | 27.945 → 21.929 (1,27×) |
| 128 | 1.296 → 1.249 | 1.336 → 1.289 | 20.621 → 19.117 (1,08×) | 66.289 → 46.577 (1,42×) |
| 256 | 1.449 → 1.372 (1,06×) | 1.493 → 1.416 (1,05×) | 44.024 → 39.096 (1,13×) | 156.860 → 99.516 (**1,58×**) |

**Resultados:** 0 diferencias con la librería de 2004 en 192 operaciones, con celdas de 8 y de 16 bits (la
división, a 64 y 256). El error relativo contra el anfitrión es ≤ 2,5·10⁻¹⁶ desde mantisa 64. El límite es el
`double` del anfitrión, no la librería. En suma y resta se mide contra el mayor operando, porque la
cancelación amplifica el redondeo de las entradas.

La división flotante gana aun a mantisa 32 porque divide mantisas de doble longitud (64 bits), que ya pasan
el umbral.

### 4.3 La trampa del exponente

Con exponente de 8 bits, mantisa 128 y 256 dan resultados absurdos sin ningún aviso:

| mantisa, exponente | `a = 0,1; c = a × 1` | `1,5 + (−0,25)` |
|---|---|---|
| 64, 8 | 0,1 | 1,25 |
| 128, 8 | **1,2·10⁷⁶** | 1,25 |
| 256, 8 | — | **1,4·10⁷⁷** |
| 128, 12 | 0,1 | 1,25 |

La asignación y la lectura andan bien (`lee` devuelve 0,1). Lo que se rompe es la operación. La explicación
compatible con los datos: internamente el exponente lleva el valor más el ancho de la mantisa, y con 8 bits
se desborda en cuanto `|exponente| + mantisa` pasa de 127. Las cifras de `EXP-16-BITS-POR-CELDA.md` §3
(mantisa 32, exponente 8) no están afectadas. **No se tocó la librería.** El banco usa exponente 16 por
omisión.

Es otra trampa del mismo tipo que la que motivó la capa L1 (`src/README.md`): una configuración inválida
que devuelve un número en lugar de un error. Una capa L2 debería rechazarla.

## 5. Lo que esto NO dice

- **Que la suma por prefijos gane a cualquier ancho con la escalera real.** Pasado el salto máximo, la
  cantidad de pasos se duplica por nivel ausente, igual que en 2004. Con la escalera real gana hasta 4096
  bits; más allá, ver §6.
- **Punto flotante más rápido en general.** Suma y resta casi no cambian; para eso habría que rehacer la
  normalización y la alineación, que ya son logarítmicas.
- **La causa exacta de la trampa del exponente.** Está descrita por sus efectos, no leída en el código.

## 6. Más allá de 4096 bits

Suma con la escalera real, 4 casos por ancho:

| bits | niveles ausentes | 2004 | repitiendo el último nivel | |
|---:|---:|---:|---:|---:|
| 4.096 | 3 | 558 | 436 | 1,28× |
| 8.192 | 4 | 740 | 724 | 1,02× |
| 16.384 | 5 | 1.052 | 1.300 | **0,81×** |

Las dos se serializan pasado el salto máximo, pero la de prefijos paga 12 instrucciones por paso y la de
2004 menos. Con 5 niveles ausentes la de 2004 gana. `MAPK_AUSENTES_MAX` = 4: con más niveles ausentes, la
librería usa la suma de 2004. Medido con el límite: 16384 bits, 1.052 contra 1.052. Desde ahí la suma no
mejora, pero tampoco empeora.

## 7. Cómo reproducirlo

```bash
NSALTOS=10 bash bench/compara_ks.sh suma 12 64 512 1024 2048 4096
NSALTOS=10 bash bench/compara_ks.sh div 6 256 512 1024
bash bench/compara_flot.sh div 12 16 32 64 128 256
NBITS=16 bash bench/compara_flot.sh div 12 16 64 256
NSALTOS=10 bash src/l1/build.sh repro/bench/pi.cpp /tmp/pi_ks && /tmp/pi_ks 40      # 19.509.147
NSALTOS=10 bash src/l1/build.sh bench/pi_gl.cpp  /tmp/pigl  && /tmp/pigl 40        #  1.576.270
```
