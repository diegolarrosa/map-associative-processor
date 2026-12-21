# Cascadas simétricas: qué depende de la asimetría del simulador de 2004

1-dic-2026. Capa: **medido**.
**Código:** `parche.py`, `parche.sh`, `parche_l1.sh` (sobre la copia de `archive/MAP`; `archive/` no se toca).

## 1. El punto

En `f_MAP` de 2004 las operaciones en cascada recorren las celdas en orden creciente:
- **6 y 7** (leen de `i − s`) **encadenan:** leen el `q` ya actualizado si la fuente está en el patrón;
- **2 y 3** (leen de `i + s`) **no encadenan:** leen el `q` de antes.

El autor (1-dic-2026): las cascadas son **simétricas**, dependen de la posición de cada celda, y no hay ciclo
cerrado (las últimas no se encadenan con las primeras). La asimetría sale del orden del recorrido.

El parche hace que 2 y 3 recorran en orden decreciente y encadenen igual que 6 y 7. Cambia los 6 recorridos
en cascada de `map2_def.c`.

## 2. Medido con cascadas simétricas

`bench/aritmetica_ks.cpp`, 20 casos por ancho, de 8 a 128 bits (64 bits la librería de 2004), contra el
anfitrión:

| | suma | resta | mult | div | raíz |
|---|---|---|---|---|---|
| librería de 2004 | bien | bien | bien | bien | bien |
| `src/l1`, perfil `prefijos` | bien | bien | bien | bien | bien |
| `src/l1`, perfil vigente `prefijos+csa+srt+raiz` | bien | bien | **36 % mal** | **60 % mal** | **68 % mal** |


## 3. Lo que esto dice

1. **La librería de 2004 es correcta con cascadas simétricas.** Parte los corrimientos en dos mitades en las
   dos direcciones (operaciones 2 y 6 por igual): ya suponía la simetría.
2. **Lo escrito en el laboratorio que usa 2 o 3 sobre un patrón que contiene la fuente depende de la
   asimetría:**
   - la multiplicación con acarreo guardado (`mapk_mult.c`: `Sn(i) = q(i+1)` sobre la palabra entera);
   - la división SRT y la raíz SRT.

   Los ciclos medidos de esas piezas no valían para un hardware simétrico.
3. **Cómo se arregla:** partiendo cada corrimiento en dos mitades, como 2004, o con el patrón explícito de los
   destinos, para que la fuente quede fuera del patrón. Son unas pocas instrucciones más por corrimiento, y
   cambian las cifras del perfil vigente (§5).
4. **El simulador rápido** reproduce la asimetría de 2004 (está verificado contra `f_MAP`). Hace falta la
   misma variante ahí para medir en grande.

## 4. El simulador rápido simétrico

`SIMETRICA=1` en `tools/anomaly1024/build_conf.sh`, `tools/fastsim/build.sh` y `src/l1/build.sh` aplica el
parche, y el parche enciende `FS_SIMETRICA` en `tools/fastsim/fastsim.c`. Ahí la cadena hacia arriba se calcula
con saltos de puntero, como la de hacia abajo.

**Conformidad** (`tools/conformance/fuzz.cpp`, compilado con `SIMETRICA=1`): el rápido simétrico contra el
`f_MAP` simétrico da **0 diferencias** en 900.000 instrucciones al azar (4 semillas) y en 30.000 con bloques
grandes. Sin `SIMETRICA`, el rápido sigue igual al de 2004 (0 diferencias en 300.000).

## 5. Los núcleos del perfil vigente

| núcleo | lo que encadenaba | el arreglo | costo |
|---|---|---|---|
| `src/l1/mapk_mult.c` (carry-save) | `Sn(i) = q(i+1)` con `op3` sobre la palabra doble | la paridad pasa a `S` alta, que ya no hace falta, y el corrimiento va en pares e impares, con `q` refrescado desde `S` entre las dos mitades | `31 + L` por bit (antes `26 + L`) |
| `src/l1/mapk_div_srt.c`, `src/l1/mapk_raiz_srt.c` | el carry-save del paso (`op3` de 1 y 2 posiciones sobre todo el registro), los prefijos `G`/`K` del signo del resto (`op2`) y el O de la normalización | la mayoría y la paridad sin correr en `Cn` y `Sn`, y después dos corrimientos partidos hacia `S` y `C`, que ya no hacen falta (`MAPK_srt_csa`; las mismas cinco columnas); los prefijos, partidos en mitades con la búsqueda repetida (`MAPK_srt_nivel`); el O, en árbol con el patrón explícito de los destinos | +10 por paso, +3 por nivel de los prefijos, el O igual |
| `tools/multiplicacion/csa_mult.cpp` (prototipo) | la paridad escrita desplazada con `op3` sobre la palabra | la paridad en el lugar, en la columna libre `X6`, y un corrimiento en dos mitades | `24 + L` por bit (antes `20 + L`) |
| `tools/division/srt_div.cpp`, `srt_raiz.cpp` (prototipos) | lo mismo que en la librería | cada término del carry-save corrido por separado, en mitades (`corre`) | +14 por paso, más los prefijos |

En los prefijos `G`/`K`, la segunda mitad lee la primera ya actualizada. Da lo mismo porque el operador del
acarreo es idempotente: solapar tramos no cambia el resultado.

**Verificación.** Las dos semánticas (el simulador de 2004 tal cual y `SIMETRICA=1`) dan los mismos resultados en
todo:

- `bench/aritmetica_ks.cpp`, perfil vigente: 1.440 operaciones (mult, div y raíz, 60 casos por ancho de 8 a 1.024
  bits), **0 mal** con las dos (antes: 36 %, 60 % y 68 % mal con la simétrica);
- los prototipos: exactos de 4 a 2.048 bits, y las 512 divisiones y raíces al azar por ancho;
- `cifras.py` con los valores nuevos: **811 de 811** en el nivel rápido con el simulador de 2004 tal cual, **811 de 811**
  con `SIMETRICA=1` (las mismas cifras, π incluido), y **371 de 371** en el nivel completo de los grupos afectados
  (π a 80, 160 y 320 decimales).

**Cifras nuevas** (13 saltos):

| | antes | ahora | sobre 2004, antes → ahora |
|---|---:|---:|---:|
| mult, 512 bits | 18.241 | 20.801 | 3,11× → 2,73× |
| mult, 2.048 bits | 76.141 | 86.381 | 3,76× → 3,32× |
| div, 512 bits | 90.931 | 101.214 | 3,63× → 3,26× |
| div, 2.048 bits | 374.979 | 415.994 | 4,84× → 4,36× |
| raíz, 512 bits | 56.542 | 61.719 | 3,91× → 3,59× |
| raíz, 2.048 bits | 230.966 | 251.515 | 5,05× → 4,63× |
| π Gauss–Legendre 40, perfil vigente | 640.490 | 709.995 | |
| π Gauss–Legendre 40, escalera real | 1.310.532 | 1.338.692 | (21,9× → 21,5× sobre el programa de 2008) |
| π Gauss–Legendre 320 (14 saltos) | 6.869.838 | 7.587.299 | |

`cifras.py` tiene los valores nuevos: 116 cifras del nivel rápido y las del completo. Las fes de erratas están en
`EXP-MULTIPLICACION-CARRY-SAVE.md`, `EXP-DIVISION-SRT.md`, `EXP-DIVISION-SRT-LIBRERIA.md`,
`EXP-RAIZ-SRT-LIBRERIA.md` y `EXP-DEMANDA-Y-COSTO.md`. Las cifras del cuerpo de cada uno quedan las del 9-nov-2026.
`REPORT.md` y `es/INFORME.md` se actualizaron en el texto, y `PERFILES.md` anota la corrección. El modelo de demanda
predice exacto los ciclos nuevos.

**Las cifras exportadas el 9-nov-2026 (490f772) del perfil vigente ya no valen.** La export nueva queda para cuando
el autor la pida.

**La mejora de la división y la raíz (hecha el mismo día).** La primera versión corría cada uno de los siete
términos del carry-save por separado: 28 instrucciones por paso. La actual calcula la mayoría y la paridad sin
correr y hace solo dos corrimientos: 24, con las mismas cinco columnas. Son 4 instrucciones menos por paso, un 4 %
de la división (512 bits: 105.310 → 101.214) y un 3 % de la raíz (63.767 → 61.719). Exacta con las dos semánticas
en las mismas pruebas. Los prototipos de `tools/division/` siguen con la primera forma.
