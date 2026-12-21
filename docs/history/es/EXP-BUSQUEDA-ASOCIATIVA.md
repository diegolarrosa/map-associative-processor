# La búsqueda asociativa: k coincidencias en 2k − 1 salidas, entre 16 o 4.096 palabras

**Capa de evidencia — experimento cerrado.** 9 de noviembre de 2026
**Perfiles:** `2004`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/asociativa/` (`busqueda.cpp`, `libre.cpp`, `busqueda_libre.h`, `divisores.cpp`)
· **Reproducción:** `cifras.py`, grupo `ASOCIATIVA`
**Sigue a:** una pregunta abierta del laboratorio — la salida asociativa nunca se había medido: `clock_2 = 0` en toda la aritmética

---

## 0. El resultado, en cinco líneas

1. **La librería tiene búsqueda asociativa completa desde 2007** (`archive/MAP/Ap/mapsaso.c`, clase
   `MapsAsociativo`), y funciona sobre la organización multidimensional (`dim[D]`). **Con palabras sueltas
   no encuentra nada, sin avisar**: la máscara que identifica los elementos vale 0 si la dimensión no está
   subdividida.
2. **Una búsqueda libre**, que no se ata a esa organización, encuentra **k coincidencias con exactamente
   `2k − 1` salidas asociativas** (1 si `k ≤ 1`), **con 16, 256 o 4.096 palabras**, sin ninguna instrucción
   de celda. Predicho antes de correr, medido exacto.
3. **Atada a la organización, cuesta más**: 49 salidas para 16 coincidencias entre 512 elementos, contra 31.
   Lo que dijo el autor: atada sirve como organización; libre puede ser más eficiente.
4. **Búsqueda más aritmética: división de prueba en paralelo.** `N mod d` en todos los candidatos al mismo tiempo
   (28.180 instrucciones a 64 bits, igual con 16 o con 4.096 candidatos) y la búsqueda libre de los restos
   cero: los 3 divisores de 600.851.475.143 entre 2 y 4.097 en **5 salidas**; un primo, en **1**.
5. **Lo que la búsqueda no puede**: elegir un subconjunto de palabras por patrón dentro de un bloque. La
   configuración normaliza el patrón; la restricción entre palabras es por sub-bloques alineados.

---

## 1. La salida asociativa

Una búsqueda (`MAP_salida`, `archive/MAP/map2_def.c`) compara las celdas que el patrón selecciona y devuelve
dos palabras: `sa`, el OR de las direcciones de las celdas que coinciden, y `sb`, el OR de sus complementos.
Cuenta en `clock_2`, no en `clock_1`. Con eso (`MAP_S_calcula_el_caso_de_sa`, comentado en `mapsaso.c`):

| `sa`, `sb` | qué dice |
|---|---|
| `sa = sb = 0` | ninguna coincidencia |
| `sa = ~sb` | una sola, en la dirección `sa` |
| `sa & sb` con un bit | dos, determinadas |
| `sa & sb` con más bits | dos o más: los bits de `sa & sb` son los bits de dirección en que difieren |

## 2. La búsqueda de la librería (2007)

`MapsAsociativo` (`asoc = b > c;` en `archive/sis_con_obj/Pruebas/Prueba Metodos1/main_prueba_m.cpp`) evalúa
el predicado en todos los elementos a la vez y busca dónde vale 1. Con una dimensión subdividida
(`MapsDimension`: `dim[D]`, como en esa prueba) funciona: en `tools/asociativa/busqueda.cpp`, con `W` palabras
por `D` elementos y `k` coincidencias al azar, **todos los resultados son correctos** (verificados uno por uno).
Salidas asociativas:

| `W × D` | k = 1 | 2 | 4 | 8 | 16 |
|---|---:|---:|---:|---:|---:|
| 16 × 2 | 1 | 3 | 7 | 11 | 17 |
| 64 × 8 | 1 | 3 | 13 | 19 | 35 |
| 256 × 2 | 1 | 7 | 13 | 27 | 49 |
| 256 × 8 | 1 | 5 | 9 | 21 | 37 |

Entre los elementos de la subdivisión parte por los bits en que difieren; entre palabras, divide el bloque a la
mitad (`MAP_S_calcula_map_medio`), y eso agrega del orden de `log₂ W` por rama.

**Con una dimensión básica no encuentra nada.** La máscara de bits que identifica a cada elemento
(`ep->m`, que usa `MAP_S_calcula_mascara_max`) solo se calcula para los sub-elementos de una dimensión
subdividida; en la principal vale 0, y con máscara 0 toda salida se lee como "ninguna coincidencia". Medido:
`sa` y `sb` son los correctos (por ejemplo `0x701` y `0xfffffbfe` para las palabras 5, 6 y 7), y el caso
calculado es 1. No hay mensaje de error.

## 3. La búsqueda libre

`tools/asociativa/busqueda_libre.h`: sobre un rango alineado de palabras, una salida asociativa.

- Ninguna coincidencia: termina. Una: su dirección es `sa`.
- Varias: los bits en que difieren son `sa & sb`. Se parte por el **más alto** de ellos; en los bits de arriba
  todas concuerdan y `sa` dice cuáles son, así que el rango se achica **sin gastar salidas**. Las dos mitades
  tienen alguna coincidencia.

Es un árbol binario lleno con k hojas: **`2k − 1` salidas**, y 1 si `k ≤ 1`. Predicción escrita antes de
correr. Medido, con `k` coincidencias al azar entre `W` palabras (`tools/asociativa/libre.cpp`):

| W | k = 0 | 1 | 2 | 3 | 4 | 8 | 16 | 64 |
|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| 16 | 1 | 1 | 3 | 5 | 7 | 15 | 31 | — |
| 256 | 1 | 1 | 3 | 5 | 7 | 15 | 31 | 127 |
| 4.096 | 1 | 1 | 3 | 5 | 7 | 15 | 31 | 127 |

**Exacto, y no depende de W.** Ninguna instrucción de celda (`clock_1` no cambia). Funciona con palabras
sueltas, donde la de la librería no encuentra nada.

**Por qué sub-bloques y no patrón.** Dentro de un bloque el patrón no puede elegir un subconjunto de
palabras: la configuración de 2004 normaliza el patrón (`NORMALIZA_PATRON_MAP`) y deja libres todos los bits
de dirección por encima del tamaño de palabra. Restringir la búsqueda a una parte de las palabras es
restringir el bloque, como hace la librería. Medido: fijar un bit de palabra en el patrón no cambia la salida.

## 4. Búsqueda más aritmética: división de prueba en paralelo

`tools/asociativa/divisores.cpp`: `W` palabras con los candidatos `d = 2 … W + 1`, el mismo `N` en todas, a 64
bits. `r = N mod d` en todas a la vez, `q = (r == 0)`, búsqueda libre de `q`:

| N | W | `N mod d` | `r == 0` | salidas | divisores encontrados |
|---|---:|---:|---:|---:|---|
| 1.001 | 4.096 | 28.180 | 38 | 13 | 7, 11, 13, 77, 91, 143, 1.001 |
| 360 | 4.096 | 28.120 | 38 | 45 | los 23 entre 2 y 360 |
| 1.000.003 (primo) | 4.096 | 28.180 | 38 | **1** | ninguno |
| 600.851.475.143 | 4.096 | 28.180 | 38 | **5** | 71, 839, 1.471 |
| 600.851.475.143 | 16 | 28.180 | 38 | 1 | ninguno |

Todos verificados contra el anfitrión. **La aritmética cuesta lo mismo con 16 que con 4.096 candidatos**; la
búsqueda cuesta según cuántos divisores hay, no cuántos candidatos. Un anfitrión secuencial hace `W`
divisiones.

**Una observación abierta.** `N mod d` cuesta 28.180 instrucciones, y 28.120 **cada tercera llamada**, con el
mismo `N` repetido (período 3). No depende de los datos: depende del orden de las llamadas, probablemente de
cómo la capa C++ ubica sus variables temporales. No investigado.

## 5. Lo que esto NO dice

- **Que la búsqueda sea gratis.** Cada salida asociativa es un ciclo de la máquina con una reducción OR sobre
  todo el bloque; su duración en silicio depende del árbol de reducción, que no está medido.
- **Que esto factorice números grandes.** La división de prueba en paralelo prueba `W` candidatos por
  operación; para números de cientos de bits los candidatos útiles son muchos más que las palabras.
- **Leer los valores encontrados.** La búsqueda da las direcciones; leer el valor de cada una es entrada y
  salida del anfitrión, que no se cuenta en `clock_1` ni en `clock_2`.

## 6. Cómo reproducirlo

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/busqueda.cpp /tmp/bu && /tmp/bu 256 8 0 1 2 4 8 16
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/libre.cpp /tmp/li && /tmp/li 4096 0 1 2 3 4 8 16 64
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/asociativa/divisores.cpp /tmp/dv && /tmp/dv 4096 600851475143
```
