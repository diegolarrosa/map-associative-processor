# MAP: un procesador asociativo de 2002, reproducido y medido

**Informe técnico** · Diego Gerardo Larrosa · octubre de 2026 · Versión en castellano de `../REPORT.md`

MAP (*Procesador Masivo Asociativo Paralelo*) es un procesador asociativo en el que los bits de cada número
están repartidos entre muchas celdas de memoria pequeñas, y cada operación es una búsqueda con máscara
seguida de una escritura con máscara, aplicadas a todas las celdas a la vez. Se presentó como solicitud de
patente en Argentina en 2002 (publicada como AR037398 A1 en 2004, después abandonada) y se implementó entre
2004 y 2008 como simulador, librería de microcódigo y programas de aplicación. Ese material se recuperó en
2026, se llevó a los compiladores actuales sin modificarlo, y se midió.

Este informe es para quien quiera evaluar la máquina técnicamente. Dice qué es la máquina, qué se midió
sobre el código original, qué se aprendió después sobre lo que el mismo hardware puede hacer, y qué no
muestra nada de esto. Cada cifra medida que aparece acá se vuelve a medir con un solo comando (§9); las
estimaciones están marcadas como tales.

**Actualizado el 1-dic-2026: cascadas simétricas.** Según el autor, las cascadas de la celda son simétricas; el
simulador de 2004 las recorre en un solo sentido, y en él las operaciones que leen de la celda de arriba no
encadenan. La multiplicación con carry-save y la división y la raíz SRT del perfil vigente dependían de esa
asimetría, y se corrigieron: dan los mismos resultados bit a bit con las dos semánticas, con un 7 % a 14 % más
instrucciones. Las cifras de este informe son las nuevas. Algunas comparaciones entre paréntesis con perfiles
anteriores son todavía las del 9-nov-2026 (`tools/simetrica/RESULTADO.md` y la fe de erratas de cada experimento).

---

## Contenido

1. [Resumen](#1-resumen)
2. [La máquina](#2-la-máquina)
3. [El registro: qué se recuperó y cómo se fecha](#3-el-registro)
4. [Reproducir el sistema de 2004–2008](#4-reproducir-el-sistema-de-20042008)
5. [Cuánto cuesta la aritmética original](#5-cuánto-cuesta-la-aritmética-original)
6. [Aritmética de prefijos sobre el hardware de 2002](#6-aritmética-de-prefijos-sobre-el-hardware-de-2002)
7. [π como prueba de punta a punta](#7-π-como-prueba-de-punta-a-punta)
8. [Celdas más anchas, punto flotante, cableado, división corta](#8-celdas-más-anchas-punto-flotante-cableado-división-corta)
9. [Reproducir todas las cifras](#9-reproducir-todas-las-cifras)
10. [Lo que esto no muestra](#10-lo-que-esto-no-muestra)
11. [Estado del arte y qué se afirma](#11-estado-del-arte-y-qué-se-afirma)
12. [Dónde están los detalles](#12-dónde-están-los-detalles)

---

## 1. Resumen

- **El código original corre sin modificaciones en los compiladores actuales.** El port no cambia nada del
  archivo: copia, parchea la copia y la compila. gcc y clang dan salidas idénticas, incluido cada conteo de
  ciclos.
- **Los ciclos se cuentan, no se cronometran.** El simulador incrementa un contador por cada instrucción
  ejecutada. Ningún compilador, opción ni máquina puede cambiarlos.
- **La suma cuesta `2,5·L² + 4,5·L + 53` instrucciones**, con `L = log₂(ancho)`, con residuo cero de 8 a
  512 bits: 296 instrucciones para una suma de 512 bits. Donde la ley se quiebra, desde 1024 bits, el
  quiebre lo produce la escalera de cableado configurada, y se predice al ciclo (§5.2).
- **El costo no depende de los datos.** `0×0`, `7×5` y `65535×65535` llevan exactamente la misma cantidad de
  instrucciones. La máquina es de tiempo constante por construcción.
- **El mismo juego de instrucciones de 2002 admite la suma por prefijos de Kogge–Stone**, en `12·L + 24`
  instrucciones dentro de la librería. Todas las operaciones construidas sobre la suma se aceleran, y los
  resultados son idénticos bit a bit a los de la librería de 2004 en todos los casos probados. La
  multiplicación va más lejos, con acumulación en carry-save y una sola suma por prefijos al final; la división y
  la raíz cuadrada, con el resto en carry-save (SRT), sin ninguna suma con propagación por bit. A 2048 bits:
  suma 1,95×, resta 2,15×, multiplicación 3,32×, división 4,36×, raíz cuadrada 4,63×. No se agregó hardware.
- **π, como prueba de aceptación:** el programa de 2008 (radicales anidados) da 74 decimales correctos en
  28,76 M instrucciones. La misma librería corriendo Gauss–Legendre da 83 en 1,34 M, **21,5 veces menos**. Con
  320 decimales pedidos da 344 correctos en 7,59 M instrucciones.
- **Las celdas de 16 bits cuestan los mismos ciclos y guardan 2,5 veces más variables por bloque.**
- **Dividir por un entero corto cuesta de 3,8 a 7,7 veces menos instrucciones** que la división de 2004, con
  resultados idénticos (§8.4); con eso, la serie de Chudnovsky le gana a Gauss–Legendre a ~40 decimales.
- **Un segundo simulador, sobre vectores de bits, da exactamente las mismas cuentas** que el de 2004 y corre
  de 8 a 37 veces más rápido (§9.1). Con él se midió por primera vez el programa de 2008 a 320 decimales:
  2.708 M instrucciones y 614 decimales correctos, donde antes solo había una estimación.

## 2. La máquina

### 2.1 Celdas, palabras, bloques

El arreglo es una cadena de celdas idénticas. En la solicitud de 2002 una celda guarda 4 bits; la
implementación de 2004–2008 usa 8 bits por celda, y 16 también funciona (§8.1). Cada celda tiene además un
registro de resultado, `q`. La librería de 2004 rechaza la aritmética con celdas de menos de 8 bits, con un
control explícito; con las instrucciones de 2002 y dos celdas por bit, una suma de `n` bits con celdas de 4
bits funciona y cuesta `12·L + 22` instrucciones (`docs/history/es/EXP-CELDA-DE-4-BITS.md`).

**Un número no vive en una celda.** El bit `i` de una variable ocupa una columna (una posición de bit) de la
celda asignada al bit `i`. Una variable de 512 bits ocupa entonces una columna a lo largo de 512 celdas
(1024, con el espaciado de dos celdas por bit que usa la librería), y una celda de 8 bits puede guardar ocho
variables así, una al lado de la otra. Cada operación aritmética trabaja sobre todas las posiciones de bit de
todas las palabras a la vez.

Las celdas se agrupan en **palabras** de tamaño potencia de dos, y las palabras en **bloques**. El bloque es
la unidad que recibe un proceso; las operaciones nunca cruzan su borde.

### 2.2 Tres operaciones

Cada instrucción aplica una de tres operaciones a todas las celdas seleccionadas por un patrón:

| operación | efecto |
|---|---|
| **búsqueda** | compara columnas elegidas de la celda con un patrón de bits dado; guarda el resultado en `q` |
| **escritura** | escribe un patrón de bits dado en columnas elegidas de cada celda **donde `q = 1`** |
| **búsqueda en cascada** | como la búsqueda, pero el resultado exige además que `q` valiera 1 en la celda a distancia `s` (hacia abajo o hacia arriba de la cadena) |

**Las celdas se seleccionan por patrón, no se decodifican por dirección.** Una celda participa si su índice
coincide con un patrón con máscara. El mismo mecanismo selecciona "el bit `k` de cada palabra" o "todas las
celdas de este bloque" en una sola instrucción.

**La distancia de cascada `s` sale de una escalera de potencias de dos**, `1, 2, 4, … , 2^(J−1)` celdas.
Esa escalera es cableado físico: el nivel `j` conecta cada celda con la que está `2^j` celdas más allá. La
configuración recuperada del archivo tiene 10 niveles, hasta 512 celdas.

Esa es toda la máquina: no hay sumador, ni ALU, ni cadena de acarreo. La aritmética es una secuencia de
estas instrucciones, escrita como microcódigo en una librería en C.

### 2.3 Una instrucción es un paso

En principio, una instrucción contada podría esconder una cadena larga dentro de un ciclo: una cascada que lee
a una vecina que la misma instrucción acaba de cambiar. Eso se controló. Se instrumentó el simulador para
medir la **profundidad de cadena** de cada instrucción ejecutada. En la suma de 2004 y en la suma
Kogge–Stone suelta de §6.1 es **1 en todas las instrucciones**, en todos los anchos trazados. Cada
instrucción lee solo valores que existían antes de empezar, así que contar instrucciones es una medida
razonable de pasos de hardware. La multiplicación y la división no se trazaron así; están construidas con
sumas, desplazamientos y comparaciones.

### 2.4 Dos consecuencias que atraviesan todo

- **El costo de una operación depende del ancho de los números, no de cuántos haya.** Un bloque de cualquier
  tamaño hace una suma en la misma cantidad de instrucciones.
- **La escritura es condicional, y eso es un OR.** Escribir un 1 solo donde `q = 1` deja intactas todas las
  demás celdas: calcula `x := x OR q` en una instrucción. Resultó ser lo que necesita la aritmética de
  prefijos (§6).

## 3. El registro

### 3.1 Qué se recuperó

En 2026 se recuperaron de un disco externo tres árboles de directorios, tal como estaban en sus carpetas de
trabajo. Se conservan en `archive/` y **nunca se modifican**:

| árbol | contenido | archivos |
|---|---|---:|
| `MAP/` | el simulador y la librería aritmética, C/C++, ~74.000 líneas | 77 |
| `PFSV/` | la librería en C, 247 programas de microcódigo, 39 documentos de diseño, ~182.000 líneas | 608 |
| `sis_con_obj/` | programas de aplicación (entre ellos π), especificaciones del prototipo de hardware | 49 |

Antes de archivar se borraron los productos de compilación (13 se pasaron por alto y se conservan tal como
se encontraron). No se borró, renombró, recodificó ni corrigió nada más. `archive/PROCEDENCIA.md` declara
con exactitud qué se hizo.

### 3.2 Cómo se fecha

Git guarda contenido, no fechas de archivo. Por eso las fechas se guardan como datos: un manifiesto por
archivo, tomado de los ZIP en que se comprimieron los árboles por primera vez, atado al contenido por
SHA-256. Los 734 archivos están, con contenido idéntico. Las fechas de última modificación van de 2004 a 2009.

Tres registros independientes concuerdan:

1. **Las fechas del sistema de archivos**, tal como las guardan los ZIP (marcas NTFS, en UTC).
2. **Las fechas guardadas dentro de los documentos.** 39 de los 41 documentos de Office llevan su propia
   fecha de creación y de último guardado, 37 de ellos de 2004. Coinciden con las del sistema de archivos
   dentro de 0 a 6 horas, lo que es compatible con el huso horario y la hora del equipo.
3. **Las fechas escritas a mano en las cabeceras del código.** 41 archivos tienen una línea
   `Fecha: dd-mm-aaaa`. Ninguna es posterior a la última modificación de su archivo; la mediana de la
   diferencia es de 211 días.

La fecha de un archivo se puede editar; que tres registros independientes concuerden es mucho más difícil de
fabricar. **La fecha del diseño es la de la solicitud de patente: presentada el 15 de noviembre de 2002,
publicada como AR037398 A1 el 10 de noviembre de 2004**, con número oficial en un boletín público.

## 4. Reproducir el sistema de 2004–2008

### 4.1 El port

El port necesitó ocho arreglos mecánicos: codificación de caracteres, rutas de inclusión sin distinguir
mayúsculas, un `DLLIMPORT` que solo existe en Windows, un `typedef` inválido en C++, una guarda de inclusión
que faltaba, una definición tentativa que gcc ≥ 10 rechaza, dos archivos que el build unificado tenía que
incluir, y bytes sueltos en comentarios. Todos se aplican a una copia temporal al compilar.

Hubo además **un hallazgo de fondo: la configuración del hardware.** El archivo que se presenta como
configuración por defecto declara un solo nivel de cascada. Compilado contra él, el sistema compila, corre,
guarda y lee valores y cuenta ciclos verosímiles, y **todas las operaciones aritméticas devuelven cero**,
porque un acarreo no puede viajar sin la escalera. La configuración para la que se escribió el microcódigo,
nombrada en la cabecera de cada programa, tiene 8 bits por celda y la escalera de potencias de dos. Los dos
archivos de configuración usan la misma guarda de inclusión, así que gana el que se lee primero. El build
deriva la configuración real con una guarda propia. Nada se cae y nada avisa: o la configuración es la
correcta o las respuestas son cero, en silencio.

### 4.2 La suma: una ley exacta

Suma de punto fijo, con el resultado controlado en cada ancho:

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 |
|---|---:|---:|---:|---:|---:|---:|---:|
| instrucciones | 89 | 111 | 138 | 170 | 207 | 249 | 296 |

Cada duplicación del ancho cuesta exactamente 5 instrucciones más que la anterior: 22, 27, 32, 37, 42, 47.
Integrado, da **`2,5·L² + 4,5·L + 53`**, una identidad en los siete puntos, no un ajuste. De los 53, 52 son
el envoltorio C++ de 2008; el núcleo de microcódigo es `2,5·L² + 4,5·L + 1`.

El algoritmo es una **suma condicional por duplicación**. Cada nivel de la duplicación recalcula un
prefijo-AND sobre su mitad alta y difunde el acarreo; trazado instrucción por instrucción, esas dos cosas
explican todo el término cuadrático (4/5 y 1/5). El `log²` es entonces una propiedad de este algoritmo, no de
la máquina (§6).

La resta tiene su propia ley exacta, `2,5·L² + 8,5·L + 65`, con residuo cero en nueve puntos. Los documentos
de diseño del autor de 2004 ya tabulan un incremento en cascada de `4·log₂(n) + 6` instrucciones, hasta
65.536 celdas.

### 4.3 π: la prueba de aceptación

π por radicales anidados es el programa de aplicación de 2008. Es una prueba exigente porque encadena suma,
resta, multiplicación, división, raíz cuadrada, punto fijo y conversión de binario a decimal, y un solo error
en cualquier parte arruina los dígitos.

| decimales pedidos | instrucciones | decimales correctos |
|---:|---:|---:|
| 10 | 1.338.434 | 18 |
| 20 | 6.187.140 | 37 |
| 40 | 28.756.021 | 74 |

El programa imprime dos o tres dígitos más de los que son correctos. En 2008 el autor anotó que algunas
operaciones pierden cifras (`archive/sis_con_obj/Pruebas/Precision/`), señalando la multiplicación y la raíz
cuadrada. Medido en 2026 (§8.5), la multiplicación, la división y la raíz son correctas hasta el último bit;
las pérdidas que la nota anticipa están en la potencia y el logaritmo.

## 5. Cuánto cuesta la aritmética original

### 5.1 Las cuatro operaciones

Medido con la librería de 2004 sobre una escalera lo bastante larga para no limitar nada (13 niveles):

| bits | 8 | 64 | 512 | 2048 |
|---|---:|---:|---:|---:|
| suma | 89 | 170 | 296 | 405 |
| resta | 113 | 206 | 344 | 461 |
| multiplicación | 521 | 4.993 | 56.735 | 286.387 |
| división | 1.439 | 23.001 | 329.987 | 1.814.815 |
| raíz cuadrada | 1.215 | 16.995 | 221.295 | 1.165.431 |

**La multiplicación es `Θ(n·log² n)`**: el ancho entra lineal. A 64 bits una multiplicación cuesta 29 sumas;
a 2048 bits, 707. Como la suma, la multiplicación y la división tienen leyes exactas, contadas línea por línea
en el microcódigo, con residuo cero en nueve anchos:

```
multiplicación = 5/8·n·L² + 17/8·n·L + 163/4·n + 10·L + 69
división       = 5·n·L²   + 21·n·L   + 50·n    + 14·L + 133          n = bits, L = log₂ n
```

Escritas antes de correr, predijeron 640.189 y 4.186.413 instrucciones a 4096 bits y 1.425.607 y 9.568.571 a
8192; las cuatro se midieron exactas. El `log²` viene entero del incremento y la difusión del acarreo de la
suma condicional que llaman. La multiplicación y la división necesitan además **el doble de alcance de cableado** que la
suma, `2n` celdas en lugar de `n`, porque el producto tiene `2n` bits. Se predijo y después se midió.

### 5.2 El quiebre de 1024 bits es la escalera de cableado

Con la escalera recuperada de 10 niveles, la suma sigue su ley hasta 512 bits y después crece más rápido
(360 a 1024 y 442 a 2048, en lugar de 348 y 405). La causa está en la librería: una cascada más larga que el
cable más largo se descompone en los cables más largos disponibles, de forma greedy. Pasado el tope de la
escalera eso serializa el trabajo, y la cantidad de instrucciones clavadas en el cable más largo se duplica
con cada nivel ausente.

Se puso a prueba como predicción. **Truncar la escalera corre el quiebre exactamente a `2 × (cable más
largo)`, en las siete escaleras probadas**, y el costo extra es `16·(2ᵏ − 1) − 1,5·k² − 2,5·k`
instrucciones para `k` niveles ausentes, con residuo cero en 78 puntos. Escrita antes de correr, predijo 558,
740 y 1052 instrucciones a 4096, 8192 y 16.384 bits, y las mediciones coincidieron al ciclo.

Vale para cualquier escalera, no solo las truncadas (`EXP-ANOMALIA-1024.md` §7.3): la suma pide una cantidad
fija de recorridos y tres desplazamientos de ancho completo, contados y la misma en cualquier escalera, y la
escalera solo decide cuánto cuesta servirlos. Escrita así, la forma cerrada predijo 120 de 120 puntos en doce
escaleras, entre ellas algunas sin potencias de dos, que cuestan 55 veces más porque el desplazamiento de la
librería solo usa potencias de dos. La escalera real es exacta hasta 512 bits y eficiente hasta 2048 (hasta
+9 %). A 4096 bits cuesta un 18-20 % más que la completa (`COSTO-DEL-CABLEADO.md` §3.6).

El costo es entonces **una función del cableado que se fabrica**, que es la pregunta de ingeniería: cuánto
cableado largo conviene pagar, y qué cuesta no fabricarlo (§8.3).

## 6. Aritmética de prefijos sobre el hardware de 2002

### 6.1 Kogge–Stone con las instrucciones originales

Kogge–Stone (1973) suma en `log₂ n` niveles. Cada bit lleva dos marcas sobre el rango que tiene debajo,
*genera* y *propaga*, y el nivel `k` combina cada bit con el que está `2^k` más abajo. Eso es exactamente
una distancia de cascada de la escalera por nivel. Lo que necesita de la celda es un OR
(`G := G OR (P AND G[i − 2^k])`), y la escritura condicional es ese OR (§2.4).

Una implementación suelta, sin nada más que las tres operaciones de 2002, cuesta **`14·L + 18`
instrucciones**, con residuo cero, verificada contra la aritmética del anfitrión en nueve anchos de 8 a 2048
bits, y con profundidad de cadena 1.

### 6.2 Dentro de la librería: G/K, sin tocar los operandos

Para reemplazar la suma de la librería, una rutina tiene que dejar intactos sus operandos y usar solo las
tres columnas que usan las rutinas de 2004 (el resultado y dos auxiliares). La versión de `src/l1/` lleva dos
marcas **monótonas** en lugar de G y P: *genera* y *anula*; *propaga* es ni una ni otra. Un rango más ancho
que el necesario sigue dando G y K correctos, porque el bit decisivo más cercano es el mismo. Por eso cada
nivel puede leer a la vecina ya actualizada, y no hace falta otra columna. Costo: **suma `12·L + 24`, resta
`12·L + 30`** (la negación y el `+1` entran gratis por G, K y el acarreo inicial).

Se desvía dentro de la librería, sobre la copia del build: la suma, la resta, las sumas de ancho completo de
la multiplicación, y las sumas de doble longitud de la división y de la raíz cuadrada (perfil `prefijos`, §9).

**La multiplicación admite mucho más que eso.** La de 2004 resuelve los acarreos con una suma completa cada 4
bits del multiplicador, y de ahí viene su `n·L²`. Pasar esas sumas por prefijos da solo 1,34× a 512 bits. Un
núcleo con carry-save, escrito con las mismas instrucciones, guarda los acarreos en cada paso y suma una sola
vez al final: `n·L + 24n + 14L + 32` instrucciones, exacto de 4 a 2048 bits, 3,33× sobre la de 2004 a 512
bits. Integrado a la librería, con el signo y el formato de 2004, cuesta **`n·L + 31n + 22L + 123`** y reemplaza
el lazo de la multiplicación (perfil `prefijos+csa`, el vigente). 216 productos de ancho completo son idénticos
a los de 2004 (`EXP-MULTIPLICACION-CARRY-SAVE.md`).

**La división y la raíz cuadrada también**, con el resto en carry-save (SRT de base 2). La de 2004 hace una
suma con propagación por cada bit del resultado, para saber el signo del resto. La SRT elige cada dígito en
`{−1, 0, 1}` mirando 4 bits altos de las dos mitades del resto y propaga una sola vez, al final (§8.4). En la
librería cuestan **`(2·tam − 1)·(2L + 79)`** y **`tam·(2L + 100)`**, más lo de antes y después del lazo (normalizar,
el signo, la coma). Son 101.214 y 61.719 instrucciones a 512 bits. Solo usan los auxiliares que reserva el
formato de operación (perfiles `prefijos+csa+srt` y `prefijos+csa+srt+raiz`; `EXP-DIVISION-SRT-LIBRERIA.md`,
`EXP-RAIZ-SRT-LIBRERIA.md`).

El perfil vigente (`prefijos+csa+srt+raiz`) contra la librería de 2004:

| bits | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|
| suma | 1,15× | 1,29× | 1,45× | **1,61×** | 1,78× | **1,95×** |
| resta | 1,34× | 1,49× | 1,65× | **1,81×** | 1,98× | **2,15×** |
| multiplicación (carry-save) | 1,90× | 2,17× | 2,45× | **2,73×** | 3,02× | **3,32×** |
| división (SRT) | 1,78× | 2,24× | 2,74× | **3,26×** | 3,80× | **4,36×** |
| raíz cuadrada (SRT) | 2,13× | 2,60× | 3,08× | **3,59×** | 4,10× | **4,63×** |

(Escalera de 13 niveles. Las sumas por prefijos se usan desde 64 bits; por debajo, las de 2004 son igual o más
rápidas. Con las sumas por prefijos solas, la multiplicación daba de 1,08× a 1,54×, la división de 1,35× a
2,26× y la raíz de 1,22× a 1,77×.) **Ningún resultado difiere** de la librería de 2004 ni del anfitrión, en
1.096 operaciones, 104 raíces cuadradas, 348 productos, 324 cocientes y 324 raíces de ancho completo, con 8 y
16 bits por celda.

### 6.3 Con la escalera real

Con la escalera recuperada de 10 niveles, las operaciones de 1024 bits o más necesitan una distancia de
cascada que la escalera no tiene. La rutina de prefijos entonces **repite su nivel más alto**: cada
repetición extiende el rango la mitad del cable más largo, y los rangos solapados siguen siendo correctos,
por la misma razón de antes. Es la misma serialización que sufre la suma de 2004, a 12 instrucciones por paso:

| 1024 bits, escalera real | 2004 | prefijos | |
|---|---:|---:|---:|
| suma | 360 | 220 | 1,64× |
| resta | 412 | 226 | 1,82× |
| multiplicación | 131.774 | 95.934 | 1,37× |
| división | 788.806 | 481.606 | 1,64× |
| raíz cuadrada | 525.441 | 371.841 | 1,41× |

Sigue ganando con hasta 4 niveles ausentes (8192 bits: 724 contra 740) y pierde con 5 (16.384: 1300 contra
1052); por eso, con más de 4 niveles ausentes la librería vuelve a la rutina de 2004. La multiplicación con
carry-save necesita todos los niveles de su difusión: con la escalera real entra hasta 512 bits (21.316 contra
57.250, 2,69×), y a 1024 bits corre la multiplicación por prefijos de la tabla. La división y la raíz SRT, que
difunden en un registro de doble longitud, entran hasta 256 bits; desde 512 corren las de prefijos.

## 7. π como prueba de punta a punta

### 7.1 La misma máquina, otro algoritmo

El programa de 2008 hace una raíz cuadrada cada 4 bits del ancho: 128 raíces a 40 decimales. Gauss–Legendre
duplica los dígitos correctos en cada iteración: a 40 decimales necesita 6 raíces cuadradas, 11
multiplicaciones y una división. Se escribió sobre la misma librería, con las mismas variables, anchos y
salida decimal. El programa de 2008 se conserva congelado al lado.

Escalera real, 40 decimales:

| | aritmética de 2004 | aritmética vigente | decimales correctos |
|---|---:|---:|---:|
| radicales anidados (2008) | 28.756.021 | 19.509.147 | 74 |
| **Gauss–Legendre** | 2.309.618 | **1.338.692** | **83** |

**21,5 veces menos instrucciones que el programa de 2008, y más dígitos correctos.** Las dos aritméticas dan
los mismos dígitos, carácter por carácter. (Con el perfil `prefijos`, Gauss–Legendre llevaba 1.576.270:
18,2 veces. Con la escalera real las raíces de 512 bits corren con prefijos, §6.3: la columna vigente es la misma
que con `prefijos+csa`.)

### 7.2 Más dígitos

Gauss–Legendre contra el programa de 2008, con más dígitos:

| decimales pedidos | ancho (bits) | instrucciones, aritmética vigente | decimales correctos |
|---:|---:|---:|---:|
| 80 | 1.024 | 1.427.297 | 83 |
| 160 | 2.048 | 3.312.446 | 170 |
| 320 | 4.096 | 7.587.299 | **344** |

(Escalera de 13 niveles; 14 a 320 decimales. Con la aritmética de 2004: 5,26 M, 13,71 M y 34,95 M
instrucciones, mismos dígitos.)

| decimales pedidos | programa de 2008, aritmética de 2004 | programa de 2008, vigente | decimales correctos |
|---:|---:|---:|---:|
| 80 | 131.105.745 | 31.978.077 | 151 |
| 160 | 597.899.540 | 129.060.385 | 305 |
| 320 | 2.708.156.802 | 522.559.251 | 614 |

Con el simulador de 2004, el programa de 2008 a estos tamaños lleva de horas a días. Primero se **estimó** a
partir de su estructura y del costo medido de una raíz a cada ancho (131 M, 597 M y 2.706 M con la
aritmética de 2004); después se **midió** con el simulador rápido de §9.1: todas las estimaciones quedan
dentro del 0,4 %. A 320 decimales el contador de ciclos de 2004, un `int` de 32 bits, da la vuelta y se
imprime negativo; el valor de arriba se lee módulo 2³².

Con la misma aritmética de los dos lados, Gauss–Legendre hace 22, 39 y 69 veces menos instrucciones con 80,
160 y 320 decimales pedidos. A igual cantidad de decimales correctos la comparación es más justa, porque el
programa de 2008 se pasa más: 9,7 veces (151 contra 170 decimales correctos) y 17 veces (305 contra 344). La
brecha crece unas 1,7 veces cada vez que se duplican los dígitos. (El programa de 2008 gasta casi todo en
raíces cuadradas: con la raíz SRT baja de 2,7 a 3,0 veces, más que Gauss–Legendre. Con `prefijos+csa` las
brechas eran 30, 53 y 94.)

### 7.3 Qué algoritmo, en esta máquina

Los costos medidos hacen que algunas elecciones habituales sean malas acá. Se corrieron dos alternativas sobre
la misma librería, con los mismos anchos, cada una con las iteraciones justas para llegar a la misma cantidad
de decimales correctos:

| decimales correctos, ancho | Gauss–Legendre | Borwein, orden 4 | Chudnovsky, serie directa |
|---|---:|---:|---:|
| ~40, 256 bits | **304.837** | 456.705 (1,50×) | 318.833 (1,05×) |
| ~83, 512 bits | **709.995** | — (salta de 40 a 148) | 1.131.201 (1,59×) |
| ~170, 2048 bits | **3.312.446** | 5.251.548 (1,59×) | 8.661.889 (2,61×) |

Con una **división corta** para el divisor `k³` de cada término (§8.4), Chudnovsky baja a 272.606 (0,89×) a
~40 decimales, 898.107 (1,26×) a ~83 y 6.455.251 (1,95×) a ~170, con los mismos dígitos: le gana a
Gauss–Legendre solo a ~40 decimales. (Perfil vigente. Con `prefijos+csa` Chudnovsky ganaba sin división corta a
~40, 0,93×, y con división corta hasta ~83: 0,66×, 0,81× y 1,07×. La raíz SRT abarata a Gauss–Legendre más que
la división SRT a Chudnovsky.)

Una iteración de Borwein vale acá 3,6 de Gauss–Legendre (dos raíces, una división y siete
multiplicaciones), y hacer la mitad de iteraciones no lo compensa. Chudnovsky agrega ~14 decimales por
término, cada uno con una división completa, así que su costo es lineal en los dígitos mientras que el de
Gauss–Legendre crece con su logaritmo; gana solo donde alcanzan tres términos. Lo que lo hace ganar en
máquinas convencionales (división binaria con multiplicación rápida) no está en esta librería. Los dos dan
los dígitos que se predijeron antes con precisión arbitraria, idénticos con las dos aritméticas.

Otras dos elecciones son **estimaciones sobre costos medidos**, no corridas. **La raíz por Newton pierde.** Con
la raíz SRT del perfil vigente una raíz cuesta 3,0 multiplicaciones a 512 bits (61.719 contra 20.801), y Newton,
con precisión creciente, unas 6. (Con `prefijos+csa`, sin la raíz SRT, la raíz bit a bit costaba 7,9 y Newton
ganaba en el papel.) **La fórmula de Machin no se volvió a evaluar.** La división sigue siendo la operación más
cara: 5,0 multiplicaciones a 512 bits, antes 9,6.

## 8. Celdas más anchas, punto flotante, cableado, división corta

### 8.1 16 bits por celda

La observación del propio autor sobre las celdas de 8 bits era que quedan justas, sobre todo en punto
flotante, y obligan a repartir variables entre bloques por software. Con 16 bits por celda, **todos los
conteos de ciclos son idénticos** (el microcódigo de 2004 no usa las columnas de más para ir más rápido) y
**la capacidad sube 2,5 veces**: de 42 a 106 variables de punto fijo por bloque, y de 20 a 52 de punto
flotante. La eficiencia de almacenamiento sube de 65,6 % a 82,8 %. El área de una celda de 16 bits no se
conoce sin síntesis (§10).

### 8.2 Punto flotante

Con mantisa de 32 bits y exponente de 8, la librería de 2004 cuesta 948 (suma), 980 (resta), 4.754
(multiplicación) y 11.668 (división) instrucciones, con error relativo ≤ 3·10⁻⁹. Trazada, una suma flotante
pasa un cuarto de su tiempo normalizando y un sexto alineando, y las dos cosas ya son logarítmicas. Por eso
desviar la suma de mantisas a la rutina de prefijos gana poco en suma y resta (≤ 6 % con mantisa de 256
bits). Gana **1,51× en multiplicación** (con la multiplicación con carry-save; 1,13× con las sumas por
prefijos solas) y **1,58× en división**, con mantisa de 256 bits, porque las dos usan por dentro las operaciones
de punto fijo. Los resultados son idénticos a los de la librería de 2004 en 192 operaciones.

**Una trampa de la librería original:** el exponente tiene que alcanzar para el valor *más* el ancho de la
mantisa. Con mantisa de 128 bits y exponente de 8, `0,1 × 1` devuelve `1,2·10⁷⁶` sin ningún aviso; con
exponente de 12 da bien. Es el mismo tipo de falla que la trampa de configuración de §4.1: una configuración
inválida que devuelve un número en lugar de un error.

### 8.3 Cuánto cableado fabricar

El nivel más alto de la escalera es la mitad de todo su cable: el nivel `j` tiene un cable de largo `2^j` por
celda, así que cada nivel que se agrega arriba duplica el largo total. Medido sobre operaciones de 512 bits,
con la escalera completa que necesita la multiplicación (hasta 1024 celdas) como referencia:

| cable más largo (celdas) | cable total | suma | multiplicación | división |
|---:|---:|---:|---:|---:|
| 1024 | 100 % | 296 | 56.735 | 329.987 |
| 512 | 50 % | 296 | +0,9 % | +0,3 % |
| 256 | 25 % | +4,1 % | +3,6 % | +1,6 % |
| 128 | 12,5 % | +12,5 % | +10,3 % | +5,6 % |
| 64 | 6,2 % | +30,7 % | +25,3 % | +16,3 % |

**Se pueden omitir tres cuartos del cableado largo por menos de 4 % en la multiplicación de 512 bits.** El
modelo de largo de cable (largo proporcional a `2^j` por nivel) es un modelo declarado, no una medición de
silicio; los conteos de instrucciones sí están medidos.

### 8.4 División corta

Si el divisor es un entero de pocos bits, en cada paso de una división larga solo cambia una ventana del
resto. Desplazando el registro en lugar del divisor, esa ventana queda fija y alineada, y la resta de prueba
es una resta por prefijos solo sobre `W` celdas (`W`, la potencia de dos que contiene al divisor más dos
bits). Cuesta **`15·log₂ W + 51` instrucciones por bit**, exacto, con profundidad de cadena 1: 111 por bit
con un divisor de 14 bits, a cualquier ancho. En la librería, con el mismo contrato y las mismas cinco
columnas que la división de 2004, con signo y truncada hacia cero:

| ancho | división de 2004 | división por prefijos | **división corta** |
|---:|---:|---:|---:|
| 256 | 137.973 | 80.629 | **36.509** (3,78×) |
| 512 | 329.987 | 174.339 | **65.238** (5,06×) |
| 1024 | 778.513 | 375.057 | **122.639** (6,35×) |
| 2048 | 1.814.815 | 803.103 | **237.384** (7,65×) |

Cada cociente es idéntico, dígito por dígito, al de 2004. El programa declara la cota del divisor, como un
tipo: la máquina es SIMD y no puede elegir el camino mirando el dato de cada palabra.

**Una división general, con el resto en carry-save** (`EXP-DIVISION-SRT.md`). La de 2004 hace una suma
con propagación por cada bit del cociente, para saber el signo del resto. La división SRT de base 2 guarda el resto
como dos vectores, elige cada dígito en `{−1, 0, 1}` mirando 4 bits altos de cada uno y no propaga nada hasta el
final. Escrita con las instrucciones de 2002 cuesta `2nL + 78n + 25L + 59` para `n` bits de cociente, exacta de 4
a 2048 bits. Con los 1024 bits de cociente que calcula la división de la librería con operandos de 512 bits son
**100.661** instrucciones: 3,3 veces menos que la de 2004 y 1,7 menos que la de prefijos, con cualquier divisor (la
división corta, para divisores de pocos bits, sigue siendo más barata).
**La raíz cuadrada sale con la misma recurrencia** (con el resto a la mitad, la raíz parcial hace de divisor):
`2nL + 96n + 13L + 37`, **58.522** a 512 bits, 2,5 veces menos que la de prefijos y 3,8 veces menos que la de 2004.
*(Corregido el 9-nov-2026: la primera versión comparaba la división con la mitad de los bits de cociente y decía
7,8×.)*

**Las dos están en la librería**, en el perfil vigente (§6.2; `EXP-DIVISION-SRT-LIBRERIA.md`,
`EXP-RAIZ-SRT-LIBRERIA.md`). Dan lo mismo que las de 2004, bit a bit, en 324 cocientes y 324 raíces de 32 a
2.048 bits. A 512 bits cuestan 101.214 y 61.719 instrucciones: 3,3 y 3,6 veces menos que las de 2004. La
integración agrega un 0,5 % y un 5,5 % a los núcleos. Solo usan los auxiliares que reserva el formato de
operación: las filas 7 y 8 de esas celdas tienen variables del programa, y una primera versión de la división
que las usaba pisaba variables vivas. Con la misma salida de π, contra `prefijos+csa`, Gauss–Legendre a 40
decimales es 1,79 veces más rápido, Borwein a 160 1,84 y Chudnovsky a 160 1,63. La división corta sigue
siendo más barata con divisores de pocos bits (65.238 a 512 bits).

### 8.5 El defecto de precisión de 2008, medido

La nota del autor de 2008 dice que algunas operaciones pierden cifras: la multiplicación, la raíz cuadrada, la
raíz cerca de uno, y por ella la potencia y el logaritmo, "ya que necesitan una raíz acumulada". Para separar
la operación del formato, los operandos los produce la propia librería y se imprimen sus bits exactos junto con
los del resultado; el anfitrión calcula el resultado exacto sobre esos mismos operandos. Peor caso, en bits
perdidos al final del resultado (0 = dentro de una unidad del último lugar):

| operación | 64 bits | 128 | 256 | 512 |
|---|---:|---:|---:|---:|
| multiplicación, división, raíz cuadrada (también de `1 ± 2⁻ᵏ`) | 0 | 0 | 0 | 0 |
| potencia `x^y` | 8,6 | 10,2 | 11,5 | 12,5 |
| `log2` | 7,5 | 8,7 | 10,2 | 11,2 |
| logaritmo natural | 9,1 | 73,2 | 201,2 | 457,2 |

La potencia y `log2` encadenan `W − 3` raíces cuadradas sucesivas de 2, cada vez más cerca de uno; cada raíz
trunca bien, pero los errores se suman. El logaritmo natural es `log2(x) / log2(e)` con `e` cargado desde un
`double` de C, así que nunca tiene más de unos 53 bits correctos: se predijo antes de correr que perdería 73,
201 y 457 bits a 128, 256 y 512, y los pierde. Cerca de uno, `ln(1 + 2⁻ᵏ)` pierde unos `k` bits más.

La medición encontró además un defecto que la nota no menciona: **la conversión de flotante a coma fija pierde
el bit más alto de la parte entera**. Con `I` bits enteros solo es correcta hasta `2^(I−2)`; con 8, el valor
100 queda −28. Cargar una constante en una variable de más de 64 bits pasa por esa conversión. No afecta
ninguna cifra publicada. Detalles: `docs/history/es/EXP-PRECISION-2008.md`.

### 8.6 La búsqueda asociativa

Una salida asociativa devuelve dos palabras: `sa`, el OR de las direcciones de las celdas que coinciden, y
`sb`, el OR de sus complementos. Ninguna coincidencia, una (su dirección es `sa`), o varias (difieren justo en
los bits de `sa & sb`). La librería de 2007 tiene una búsqueda asociativa completa construida sobre eso, pero
solo funciona sobre su organización multidimensional; con palabras sueltas su máscara de elementos vale 0 y no
encuentra nada, sin avisar.

Una búsqueda libre, que parte un rango de palabras por el bit más alto en que difieren las coincidencias,
encuentra `k` coincidencias con exactamente `2k − 1` salidas asociativas (una si `k ≤ 1`), con 16, 256 o 4096
palabras, sin ninguna instrucción de celda. Predicho antes de correr, medido exacto. Con aritmética: división
de prueba en paralelo, `N mod d` sobre 4096 posibles divisores al mismo tiempo en las mismas 28.180
instrucciones que sobre 16, y después 5 salidas para encontrar los tres divisores de 600.851.475.143 entre 2 y
4097, o una sola para mostrar que un primo no tiene ninguno. Detalles: `docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md`.

## 9. Reproducir todas las cifras

```bash
python3 tools/reproduce/cifras.py                    # nivel rápido: ~12 minutos
python3 tools/reproduce/cifras.py --nivel completo   # agrega los anchos lentos y π a 320 decimales: menos de una hora
```

Vuelve a compilar el sistema con los mismos scripts que citan los documentos. Vuelve a medir 811 cifras (nivel
rápido) y compara cada una con el valor escrito en su documento; sale con error si alguna difiere. Lo que no
cubre, sobre todo estimaciones, está listado en `tools/reproduce/README.md`. También controla que `archive/`
coincida con su manifiesto SHA-256. Requisitos: gcc/g++, iconv, perl y Python 3, nada más. La reproducción
congelada de §4 corre también en Docker
(`docker build -f repro/Dockerfile -t map-ap . && docker run --rm map-ap`).

Armarlo encontró errores en los documentos, que se corrigieron y se registraron como fe de erratas en lugar
de corregirse en silencio. Un conteo de dígitos correctos incluía el 3 inicial. Dos conteos de ciclos de §4.3,
a 10 y 20 decimales, venían de un estado anterior del port y no se reproducen (el de 40 decimales sí).

**Cada cifra dice con qué aritmética está medida** (`docs/history/es/PERFILES.md`). Hay seis perfiles
congelados: `2004` (la librería del archivo); `prefijos` (`src/l1/`, §6–§7 y §8.4); `prefijos+csa` (`prefijos`
más la multiplicación con carry-save, §6.2); `prefijos+csa+srt` (más la división SRT);
`prefijos+csa+srt+raiz` (más la raíz SRT); y `suelto` (núcleos que escriben su propio microcódigo, como el
Kogge–Stone de §6.1). Un perfil congelado no cambia sus ciclos. Una mejora va en un perfil
nuevo, y `cifras.py` controla que las cifras viejas sigan valiendo. Los experimentos cerrados conservan sus
números. Solo este informe, el inglés y el estado del laboratorio citan el **perfil vigente**.
`cifras.py --l1 prefijos+csa` muestra exactamente qué cifras dependen de la diferencia: 38 de 841, todos ciclos
de π y de la multiplicación misma, sin que cambie ningún resultado. Desde el 9 de noviembre de 2026 el perfil
vigente es `prefijos+csa+srt+raiz` (antes, ese mismo día, `prefijos+csa`): lo usan las tablas de §1, §6.2, §7 y
§8.2, y los grupos `VIGENTE` y `VIGENTE-GRANDE` de `cifras.py` las controlan. **Los ciclos de π además se derivan** (`docs/history/es/EXP-DEMANDA-Y-COSTO.md`). Un programa de π
pide a la librería una cantidad fija de operaciones, la misma con cualquier perfil, y cada llamada cuesta lo de
referencia de su operación más un desplazamiento por la ubicación de sus operandos que no depende del perfil.
Desde la demanda medida con `2004` se predicen exactos los ciclos con `prefijos` y `prefijos+csa`: 51 de 51, en
18 programas. Un perfil nuevo se puede evaluar con las leyes de sus operaciones, sin correr π: los dos perfiles
SRT se predijeron así, exactos, antes de medirlos en π.

### 9.1 Un simulador rápido, atado a las mismas cuentas

`f_MAP`, el simulador de 2004, recorre una vez por instrucción cada celda que el patrón selecciona.
`tools/fastsim/` reemplaza solo las seis funciones de `archive/MAP` que tocan las celdas (sobre la copia
temporal, como todo build): cada bit de la celda y el registro `q` pasan a ser un vector de bits sobre toda la
memoria, 64 celdas por palabra de máquina. La selección de un patrón se calcula una vez y queda en un caché.
Una búsqueda son unas pocas operaciones lógicas por palabra. Una cascada que lee una celda que la misma
instrucción acaba de actualizar, cosa que `f_MAP` permite, se resuelve con saltos de puntero. La librería, el microcódigo y la aritmética son el mismo código.

Un simulador rápido que diera otras cuentas sería otra máquina, así que se controla de dos maneras
(`tools/conformance/`):

- **Todas las cifras con los dos simuladores.** Las 615 cifras del nivel completo, incluidas la suma hasta
  16.384 bits y π a 320 decimales, dan lo mismo con los dos, y la salida cruda de las 150 corridas
  (resultados, dígitos, contadores, errores, 186.455 bytes) es idéntica byte por byte.
- **Instrucción por instrucción.** Las dos implementaciones viven en el mismo binario, con memorias separadas.
  Se corren en las dos 23 millones de instrucciones al azar: los ocho códigos de operación, todos los saltos,
  patrones dentro y fuera del bloque, y bloques reasignados con otro largo de palabra. Se compara cada celda
  después de cada instrucción, con 8 y 16 bits por celda: ninguna diferencia. Se probó el comparador con
  cuatro fallas inyectadas a propósito, y detecta las cuatro.

Corre de 23 a 37 veces más rápido que el simulador de 2004 tal como lo compila la reproducción (sin
optimización), y de 8 a 13 veces a igual optimización; Gauss–Legendre a 320 decimales pasa de ~16 minutos a
30 s. Los programas que escriben las celdas directamente, sin pasar por las funciones de acceso (dos
prototipos), siguen con el original. Detalles: `docs/history/es/EXP-SIMULADOR-RAPIDO.md`.

## 10. Lo que esto no muestra

- **Tiempo.** Todo acá son instrucciones contadas. No hay frecuencia de reloj, ni análisis de temporizado, ni
  silicio. "21,5 veces menos instrucciones" no es "21,5 veces más rápido" hasta que una instrucción tenga una
  duración.
- **Área y energía.** No están medidas. La tabla de cableado cuenta largo de cable bajo un modelo declarado;
  el área de una celda de 16 bits necesita síntesis.
- **Una comparación con otro hardware.** Los conteos de instrucciones solos no la sostienen: haría falta un
  tiempo de ciclo, área y energía, y nada de eso está medido acá.
- **Miles de dígitos.** El simulador rápido (§9.1) los pone al alcance de la simulación, pero no se
  corrieron. Ahí es donde empiezan a convenir los métodos tipo Chudnovsky.
- **El simulador rápido más allá de lo comparado.** Es confiable porque coincide con el núcleo de 2004 en
  todas las cifras y en instrucciones al azar sobre bloques de hasta 16.384 celdas. Más allá, solo a través
  de las cifras que reproduce y de los dígitos de π, que salen bien.
- **Que sea óptimo.** Las rutinas de prefijos son una implementación directa. Los lazos de la multiplicación,
  la división y la raíz se reemplazaron (carry-save y SRT), conservando el contrato y el manejo del signo de
  2004. La división y la raíz SRT no cubren unos pocos casos de borde (divisor cero o en el mínimo negativo,
  radicando negativo) y vuelven a las de prefijos con la escalera real desde 512 bits. La raíz por Newton está
  estimada, no implementada.

## 11. Estado del arte y qué se afirma

- **La clase de arquitectura es vieja y conocida.** Los procesadores asociativos de máscara y patrón se
  remontan por lo menos a Foster (*Content Addressable Parallel Processors*, 1976) y a EP0121763A2 (1984).
  Entre sus descendientes comerciales están las unidades de procesamiento asociativo de GSI Technology. La
  solicitud de MAP de 2002 describe una máquina de esa clase: celdas encadenadas en los dos sentidos,
  selección por patrón sin decodificadores, búsqueda y escritura en cascada, palabras y bloques de tamaño
  potencia de dos.
- **Los algoritmos son clásicos.** La suma condicional es de los años sesenta; Kogge–Stone, de 1973;
  Gauss–Legendre es todavía más antiguo.
- **No se afirma nada nuevo sobre el hardware.** Cada medición de §6 a §8 usa las tres operaciones y la
  escalera de potencias de dos de la solicitud de 2002, y las rutinas de prefijos no agregan ningún mecanismo.

Lo que este repositorio documenta, con fechas, es una implementación completa: un procesador asociativo
especificado en 2002, un simulador funcionando, una librería aritmética completa (punto fijo y flotante, raíz
cuadrada, potencia, logaritmo) y programas de aplicación de 2004–2008, reproducidos con exactitud en 2026,
junto con las mediciones de arriba.

## 12. Dónde están los detalles

Los informes de los experimentos se escribieron en castellano y están en carpetas `es/`, cada uno con sus
datos crudos y los comandos que lo reproducen.

| tema | documento |
|---|---|
| procedencia del archivo | `archive/PROCEDENCIA.md` |
| fechas del archivo | `docs/history/es/ARCHIVE-FECHAS.md`, `docs/history/archive-fechas.tsv` |
| la solicitud de 2002, el boletín de 2004 | `NOTICE.md` (inglés: la cita y el SHA-256 del boletín) |
| el port, la trampa de configuración, π | `docs/history/PI-VERIFICATION.md` (inglés) |
| la ley de la suma | `docs/history/A4-SCALING.md` (inglés) |
| el quiebre de 1024 bits y el modelo de la escalera | `docs/history/es/EXP-ANOMALIA-1024.md` |
| costo de las cuatro operaciones | `docs/history/es/EXP-ESCALADO-ARITMETICO.md` |
| la suma de 2004 trazada; Kogge–Stone suelta | `docs/history/es/EXP-SUMA-SIN-OR.md` |
| aritmética de prefijos en la librería | `docs/history/es/EXP-ARITMETICA-PREFIJOS.md` |
| escalera real, punto flotante | `docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md` |
| 16 bits por celda | `docs/history/es/EXP-16-BITS-POR-CELDA.md` |
| π por Gauss–Legendre | `docs/history/es/EXP-PI-GAUSS-LEGENDRE.md` |
| π por Borwein y por Chudnovsky | `docs/history/es/EXP-PI-BORWEIN-CHUDNOVSKY.md` |
| división corta | `docs/history/es/EXP-DIVISION-CORTA.md` |
| presupuesto de cableado | `docs/design/es/COSTO-DEL-CABLEADO.md` |
| el defecto de precisión de 2008 | `docs/history/es/EXP-PRECISION-2008.md` |
| la celda de 4 bits | `docs/history/es/EXP-CELDA-DE-4-BITS.md` |
| la búsqueda asociativa | `docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md` |
| la multiplicación con carry-save | `docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md` |
| la división y la raíz con el resto en carry-save (SRT) | `docs/history/es/EXP-DIVISION-SRT.md`, `EXP-DIVISION-SRT-LIBRERIA.md`, `EXP-RAIZ-SRT-LIBRERIA.md` |
| los perfiles: con qué aritmética está cada cifra | `docs/history/es/PERFILES.md` |
| demanda y costo: los ciclos de π en cualquier perfil, predichos | `docs/history/es/EXP-DEMANDA-Y-COSTO.md` |
| el simulador rápido y su conformidad | `docs/history/es/EXP-SIMULADOR-RAPIDO.md`, `tools/conformance/README.md` |
| reproducir todas las cifras | `tools/reproduce/README.md` |
