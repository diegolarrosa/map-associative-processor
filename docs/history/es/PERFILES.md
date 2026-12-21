# Perfiles: con qué aritmética está medida cada cifra

**Capa de método.** 9 de noviembre de 2026
**Código:** `src/l1/perfil.sh` · **Reproducción:** `tools/reproduce/cifras.py` (cada constructor compila un perfil)

---

## 0. Por qué

La aritmética es una torre: π está hecho de multiplicaciones, divisiones y raíces; esas, de sumas; las sumas, de
instrucciones de la celda. Una mejora abajo cambia los ciclos de todo lo de arriba. Si cada documento cita
"la librería", una mejora en la multiplicación obliga a reescribir nueve documentos aunque ninguno de sus
resultados cambie (medido el 9-nov-2026: 38 de 841 cifras, en 9 documentos; `EXP-MULTIPLICACION-CARRY-SAVE.md`).

Un **perfil** es una configuración de la aritmética con nombre y **congelada**. Cada cifra está medida con un
perfil, y sigue siendo cierta mientras ese perfil exista, haya o no uno mejor.

## 1. Los perfiles

| perfil | qué es | cómo se compila | estado |
|---|---|---|---|
| **`2004`** | la librería del archivo, sin desvíos | `repro/build.sh`, `tools/anomaly1024/build_conf.sh`, `tools/site_trace/build_sitio.sh`, `tools/fastsim/build.sh` | fijo: es `archive/` |
| **`prefijos`** | `src/l1/`: suma y resta por prefijos (`G`/`K`, `12·L + 24`), las sumas de ancho completo de la multiplicación, la división y la raíz, la mantisa flotante, la escalera real más allá del salto máximo, y la división corta si el programa la declara | `src/l1/build.sh`, o `L1=1` en `tools/fastsim/build.sh` (`PERFIL=prefijos`, el de omisión) | **congelado** el 9-nov-2026 |
| **`prefijos+csa`** | `prefijos` y la multiplicación con carry-save (`src/l1/mapk_mult.c`) | `PERFIL=prefijos+csa` en los mismos scripts | **congelado** el 9-nov-2026 |
| **`prefijos+csa+srt`** | `prefijos+csa` y la división general SRT con el resto en carry-save (`src/l1/mapk_div_srt.c`), en el formato de todas las operaciones | `PERFIL=prefijos+csa+srt` en los mismos scripts | **congelado** el 9-nov-2026 |
| **`prefijos+csa+srt+raiz`** | `prefijos+csa+srt` y la raíz cuadrada SRT con el resto en carry-save (`src/l1/mapk_raiz_srt.c`) | `PERFIL=prefijos+csa+srt+raiz` en los mismos scripts | **congelado** el 9-nov-2026 |
| **`suelto`** | programas que no usan la aritmética de la librería: escriben su propio microcódigo con las instrucciones de 2002 (`tools/kogge_stone/`, `tools/multiplicacion/`, `tools/cuatro_bits/`, `tools/short_division/div_corta.cpp`, `tools/asociativa/libre.cpp`) | cualquiera de los de `2004` | no depende de la librería |
| `prefijos-v0` | la primera suma por prefijos en la librería (`G`/`P`, `14·L + 26`, 21-oct-2026) | ya no existe: la reemplazó `G`/`K` el 22-oct | **histórico**: sus cifras no se reproducen |

En `cifras.py`: `repro`, `conf`, `sitio` y `fs` son `2004`; `l1` y `fs_l1`, `prefijos`; `l1csa` y `fs_l1csa`,
`prefijos+csa`; `l1srt` y `fs_l1srt`, `prefijos+csa+srt`; `l1raiz` y `fs_l1raiz`, `prefijos+csa+srt+raiz`.
`cifras.py --l1 prefijos+csa` (o cualquiera de los otros) compila con ese perfil todo lo que pide `prefijos`, y las cifras que dejan de coincidir son exactamente las que
dependen de la diferencia.

**Corrección del 1-dic-2026: cascadas simétricas** (regla 1: una corrección, no una mejora). Según el autor, las
cascadas de la celda son simétricas. Con esa semántica, `prefijos+csa`, `prefijos+csa+srt` y
`prefijos+csa+srt+raiz` daban mal en el 36 %, el 60 % y el 68 % de las multiplicaciones, divisiones y raíces de
ancho completo: tenían corrimientos con `op3`/`op2` sobre patrones que contienen la fuente, y solo valían porque el
simulador de 2004 recorre en un solo sentido. Se corrigieron en el perfil, y sus ciclos cambiaron:
`tools/simetrica/RESULTADO.md` y la fe de erratas de `EXP-MULTIPLICACION-CARRY-SAVE.md`, `EXP-DIVISION-SRT.md`,
`EXP-DIVISION-SRT-LIBRERIA.md`, `EXP-RAIZ-SRT-LIBRERIA.md` y `EXP-DEMANDA-Y-COSTO.md`. `2004` y `prefijos` no
cambian: ya eran correctos con las dos semánticas.

## 2. Las reglas

1. **Un perfil congelado no cambia sus ciclos.** Una mejora que los cambie va en un perfil nuevo, detrás de una
   definición que el viejo no enciende (como `MAPK_MULT_CSA` en `mapk_mult.c`). `cifras.py` es el control: si
   una cifra de un perfil viejo cambia, deja de coincidir con su documento. Una corrección de un *resultado*
   mal calculado no es una mejora: se corrige en el perfil y se anota en la fe de erratas del documento.
2. **Cada documento de experimento declara sus perfiles** en la cabecera. Sus números son de esos perfiles. Los
   experimentos cerrados **no se reescriben** cuando aparece un perfil mejor; a lo sumo, una nota "superado
   por" que remite al documento nuevo.
3. **Solo los documentos vivos citan el perfil vigente**: `REPORT.md`, `es/INFORME.md` y el estado del
   laboratorio. Cuando el perfil vigente cambia, se actualizan esos, y nada más.
4. **El perfil vigente es `prefijos+csa+srt+raiz`** desde el 9-nov-2026 (antes, el mismo día, `prefijos+csa`, y
   antes `prefijos`). Las cifras de los informes
   que lo usan las controlan los grupos `VIGENTE` y `VIGENTE-GRANDE` de `cifras.py`. Sin `PERFIL`, los scripts
   compilan `prefijos`: el perfil de omisión de las herramientas no es el vigente, para que los comandos de los
   documentos cerrados sigan reproduciendo sus cifras.
5. **Al cambiar el vigente se revisan también las conclusiones de los documentos vivos, no solo los números.**
   Con `prefijos+csa` cambió una: la raíz por Newton, que perdía, pasó a ganar en la estimación (una raíz bit a
   bit pasó de 3,4 a 7,9 multiplicaciones). Con `prefijos+csa+srt+raiz` cambiaron tres:
   - Newton vuelve a perder: la raíz SRT cuesta 3,0 multiplicaciones a 512 bits (3,1 hasta el 1-dic), y Newton unas 6.
   - Chudnovsky con división corta le gana a Gauss–Legendre solo a ~40 decimales; antes, hasta ~83.
   - Con la misma aritmética de los dos lados, Gauss–Legendre le saca menos al programa de 2008 (22 veces a 80
     decimales desde el 1-dic, 23 el 9-nov; antes 30): el programa de 2008 es casi todo raíces, y la raíz es lo que más bajó.
6. **Una rutina de un perfil nuevo solo usa los auxiliares que reserva el formato de operación.** Las demás
   columnas de esas celdas son del programa: el asignador pone ahí sus variables. La primera división SRT usó
   las filas 7 y 8 (columnas 64 y 128), vacías en el dibujo del formato, y pisaba variables vivas
   (`EXP-DIVISION-SRT-LIBRERIA.md` §1.1). Esas filas valen solo como demostración o como aplicación final de
   8 bits. Con la regla de la celda de 16 bits se simulan dejando un espacio de patrón vacío, a costa de
   eficiencia.

## 3. Qué documento usa qué perfil

| documento | perfiles |
|---|---|
| `PI-VERIFICATION.md`, `A4-SCALING.md` | `2004` |
| `EXP-ANOMALIA-1024.md`, `EXP-ESCALADO-ARITMETICO.md`, `EXP-PRECISION-2008.md` | `2004` |
| `COSTO-DEL-CABLEADO.md`, `MARGEN-ALGORITMICO.md` (diseño) | `2004` |
| `EXP-CELDA-DE-4-BITS.md`, `EXP-BUSQUEDA-ASOCIATIVA.md` | `2004`, `suelto` |
| `EXP-SUMA-SIN-OR.md` | `2004`, `suelto`; §3.3, `prefijos-v0` |
| `EXP-16-BITS-POR-CELDA.md` | `2004`; la suma de `src/l1/`, `prefijos-v0` |
| `EXP-ARITMETICA-PREFIJOS.md`, `EXP-DIVISION-CORTA.md` | `2004`, `prefijos`, `suelto` |
| `EXP-PREFIJOS-ESCALERA-REAL.md`, `EXP-PI-GAUSS-LEGENDRE.md`, `EXP-PI-BORWEIN-CHUDNOVSKY.md` | `2004`, `prefijos` |
| `EXP-SIMULADOR-RAPIDO.md` | `2004`, `prefijos`, `suelto` |
| `EXP-MULTIPLICACION-CARRY-SAVE.md` | `2004`, `prefijos`, `prefijos+csa`, `suelto` |
| `EXP-DEMANDA-Y-COSTO.md` | `2004`, `prefijos`, `prefijos+csa` |
| `EXP-DIVISION-SRT.md` | `2004`, `prefijos`, `suelto` |
| `EXP-DIVISION-SRT-LIBRERIA.md` | `2004`, `prefijos`, `prefijos+csa`, `prefijos+csa+srt` |
| `EXP-RAIZ-SRT-LIBRERIA.md` | `2004`, `prefijos`, `prefijos+csa`, `prefijos+csa+srt`, `prefijos+csa+srt+raiz` |

## 4. Lo que esto NO resuelve

- ~~**Los documentos vivos siguen dependiendo de la torre.**~~ *Resuelto para π el 9-nov-2026
  (`EXP-DEMANDA-Y-COSTO.md`): la demanda de cada programa no depende del perfil, y sus ciclos en cualquier
  perfil se predicen desde la tabla de costos de referencia, exactos en 51 de 51. Un perfil nuevo se evalúa con
  sus leyes, sin volver a correr π.*
- **`prefijos-v0` no se puede reconstruir** con el código actual. Sus cifras quedan como registro, marcadas.
