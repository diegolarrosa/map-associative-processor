# El defecto de precisión de 2008, medido: la potencia y el logaritmo pierden bits, la multiplicación y la raíz no

**Capa de evidencia — experimento cerrado.** 8 de noviembre de 2026
**Perfiles:** `2004` (`docs/history/es/PERFILES.md`)
**Código:** `bench/precision.cpp`, `bench/verifica_precision.py` · **Reproducción:** `cifras.py`, grupo `PRECISION`
**Sigue a:** la nota del autor de 2008 (`archive/sis_con_obj/Pruebas/Precision/de que se trata.txt`), citada en
`PI-VERIFICATION.md` §3 y en `EXP-ESCALADO-ARITMETICO.md` §5 como defecto conocido y nunca medido

> *"Algunas operaciones no producen las cifras que deberían, por lo tanto se tienen que arreglar. Como por
> ejemplo: la multiplicación; la raíz cuadrada; la raíz cuadrada cuando se acerca a uno, esto genera
> problemas en varias operaciones, como la potencia y el logaritmo ya que necesitan una raíz acumulada."*
> — nota del autor, septiembre de 2008

---

## 0. El resultado, en cinco líneas

1. **La multiplicación, la división y la raíz cuadrada son correctas**, también cerca de uno, en coma fija y
   en flotante, de 64 a 512 bits: el resultado nunca se aparta más de 1 ulp (truncan). Lo que en 2008 se veía
   como cifras de más era el **formato** de los operandos, no la operación (§3).
2. **La potencia y `log2` sí pierden bits**, y cada vez más con el ancho: de 7,5 a 8,6 bits a 64, de 11,2 a
   12,5 a 512, unos `log₂ W + 3`. La causa es la que nombra la nota: **una raíz acumulada**. Las dos encadenan `W − 3` raíces
   sucesivas de 2, cada vez más cerca de uno, y el truncamiento de cada una se suma (§4).
3. **El logaritmo natural queda limitado a ~53 bits correctos a cualquier ancho**: se calcula como
   `log2(x) / log2(e)` y `e` se carga desde un `double`. Pierde 9,1 / 73,2 / 201,2 / 457,2 bits a 64 / 128 /
   256 / 512: lo predicho antes de correr (73, 201, 457) (§4).
4. **Cerca de uno, `ln` pierde casi todo**: `ln(1 + 2⁻ᵏ)` pierde unos `k` bits más, porque `log2` resta dos
   cantidades casi iguales (la parte entera del logaritmo de la mantisa y el exponente). A 512 bits, cerca de
   uno, no queda ningún bit bueno.
5. **Y apareció un defecto que la nota no menciona: la conversión de flotante a coma fija pierde el bit más
   alto de la parte entera** (§5). Con 8 bits de parte entera, 100 queda −28. Afecta la carga de constantes
   en variables de más de 64 bits. **No toca ninguna cifra publicada.**

---

## 1. Cómo se mide

Si los operandos se cargan desde el anfitrión, el error de la carga (el formato) se confunde con el de la
operación. Por eso `bench/precision.cpp` **hace los operandos con la propia librería** (√2, √3, 1 ± 2⁻ᵏ por
desplazamiento, constantes chicas) e **imprime los bits exactos** de los operandos y del resultado
(`MapsSerieDeBits`). `bench/verifica_precision.py` calcula en el anfitrión, con el módulo `decimal` de Python a
precisión sobrada, el resultado exacto de la operación **sobre esos mismos operandos**, y el error del
resultado en unidades de su último bit:

```
coma fija:  valor = M · 2^-coma,  ulp = 2^-coma        flotante:  valor = M · 2^E,  ulp = 2^E
```

Una operación que trunca bien da `|error| < 1 ulp`. **Bits perdidos** = `log₂ |error|` cuando pasa de 1.

Formatos: coma fija de `W` bits con la coma en `W − 8` (como `bench/pi_gl.cpp`) y flotante con mantisa de `W`
bits y exponente de 32. Escalera de 10 saltos (la real). Cada operación con varios operandos: 2 multiplicaciones,
2 divisiones, 5 raíces, 10 raíces cerca de uno (`1 ± 2⁻ᵏ`, `k` de 2 a `W − 10`), 5 raíces flotantes cerca de
uno, 10 potencias, 3 `log2`, 3 `ln` y 5 `ln(1 + 2⁻ᵏ)`: 45 operaciones por ancho. Los operandos que se cargan
desde un `double` llevan además el valor pedido, para controlar la carga.

## 2. Los números

Peor caso por operación, en bits perdidos (`0` = dentro de 1 ulp):

| operación | W = 64 | 128 | 256 | 512 |
|---|---:|---:|---:|---:|
| multiplicación (coma fija) | 0 | 0 | 0 | 0 |
| división (coma fija) | 0 | 0 | 0 | 0 |
| raíz (coma fija) | 0 | 0 | 0 | 0 |
| raíz de `1 + 2⁻ᵏ` y de `1 − 2⁻ᵏ` | 0 | 0 | 0 | 0 |
| raíz flotante de `1 + 2⁻ᵏ` | 0 | 0 | 0 | 0 |
| potencia `x^y` (flotante) | **8,6** | **10,2** | **11,5** | **12,5** |
| `log2` (flotante) | **7,5** | **8,7** | **10,2** | **11,2** |
| `ln` (flotante) | **9,1** | **73,2** | **201,2** | **457,2** |
| `ln(1 + 2⁻ᵏ)` | **59,1** | **124,3** | **252,3** | **todos** ¹ |

De `W − 2` bits significativos que tiene la mantisa. 177 operaciones; 84 con más de 1 ulp de error, todas
de potencia y logaritmo. Unos 20 minutos de simulación en total, 16 de ellos a 512 bits.

¹ A 512 bits, `ln(1 + 2⁻⁵⁰²)` tiene un error de unos `2¹⁰²²` ulp: más bits que la mantisa. El resultado no
tiene ni la magnitud correcta. Las raíces cerca de uno dan exactamente −1 ulp en los
casos más cercanos: truncan bien.

## 3. La multiplicación y la raíz: era el formato

El programa de prueba de 2008 (`archive/sis_con_obj/Pruebas/Precision/Multiplicacion/main_mult.cpp`), corrido
sin cambios, imprime por ejemplo `−4,2464986909…` para `−1516 / 357 = −4,2464985994…`: difiere en el séptimo
decimal. Pero el operando es una variable de coma fija de 64 bits con 32 de fracción: guardar `−1516/1000/357`
ya tiene un error de hasta `2⁻³² ≈ 2,3·10⁻¹⁰`, que multiplicado por 1000 es ese séptimo decimal. Del mismo
modo `√2` con 32 bits de fracción y su cuadrado `1,99999999930…`: dentro de lo que el formato permite. Con los
operandos medidos por sus bits, la multiplicación, la división y la raíz no pierden nada (§2).

## 4. La potencia y el logaritmo: la raíz acumulada, y una constante de 53 bits

Código: `archive/MAP/spampa/spampa.cpp`, `MapsVar::pow`, `MapsVar::logInt2`, `MapsVar::log2`, `MapsVar::ln`.

- **`pow(x, y)`** calcula `2^(fracción)` multiplicando las raíces sucesivas `2^(1/2), 2^(1/4), …` que
  corresponden a los bits de la fracción: `W − 3` raíces, cada una de la anterior, cada vez más cerca de uno.
  Cada raíz trunca (bien, §2), pero los errores se arrastran a las siguientes y se suman en el producto.
- **`logInt2`**, base de `log2`, decide los bits de la fracción del logaritmo comparando con el producto
  acumulado de las mismas raíces: el mismo error.
- **Crecimiento:** de 1,6 a 1,0 bits más por cada duplicación del ancho (8,6 → 10,2 → 11,5 → 12,5), unos
  `log₂ W + 3`. Antes de correr 128 y 256 se predijo `log₂ W + 1`: la forma es esa, la constante quedó corta
  por 2 a 3 bits.
- **`ln(x) = log2(x) / log2(e)`**, con `e` cargado de la constante de C `2.7182818284590452354L`, que pasa por
  `operator=(double)`: 53 bits. Pierde `(W − 2) − 53` bits más lo de `log2`: **predicho 73, 201 y 457 a 128,
  256 y 512, medido 73,2, 201,2 y 457,2.**
- **`log2(x) = logInt2(mantisa) + exponente`.** Cerca de uno, los dos términos son casi opuestos (`≈ n` y
  `≈ −n`) y la diferencia es chica: el error absoluto de `logInt2` se vuelve error relativo enorme. Es "la raíz
  cuando se acerca a uno" de la nota, visto desde el logaritmo.

## 5. Un defecto que la nota no menciona: flotante → coma fija

Al cargar el `double` 100 en una variable de coma fija de 128 bits con 120 de fracción queda **−28**. A 64 bits,
lo mismo da 100. Medido:

| conversión | resultado |
|---|---|
| `double` → fijo de 64 bits, 8 enteros | correcta en todo el rango |
| `double` → fijo de **más** de 64 bits, 8 enteros | 64 → −64, 100 → −28, 127 → −1, −100 → 28 |
| ídem con 16 enteros | 16384 → −16384, 20000 → −12768 |
| ídem con 64 enteros | 4,6·10¹⁸ bien, 4,7·10¹⁸ (> 2⁶²) mal |
| **flotante → fijo, a cualquier ancho** (también 64) | 64 → −64, 100 → −28 |
| aritmética en coma fija (50 + 50) | 100, bien |

Con `I` bits de parte entera, **la conversión de flotante a coma fija solo es correcta hasta `2^(I−2)`**: pierde
el bit más alto. La carga de un `double` en una variable de más de 64 bits pasa por un flotante intermedio
(`MapsVar::operator=(double)`), por eso hereda el defecto; a 64 bits va directo y no. La conversión es
`MAP_S_copia_n` (`archive/MAP/sr/mapsfapr.c`), en la rama de destino fijo y origen flotante.

**No toca ninguna cifra publicada:** π, las sumas y las operaciones de los otros documentos usan valores muy por
debajo de `2^(I−2)`, y los resultados se verifican contra el anfitrión.

## 6. Lo que esto NO dice

- **Que haya que arreglar la librería de 2004.** Está en `archive/` y no se toca. Un arreglo, si se hace, va en
  `src/` como la aritmética de prefijos: una potencia y un logaritmo con bits de guarda, `e` y `ln 2` calculados
  a precisión completa, y la conversión con el bit que falta.
- **Que el seno, el coseno y la tangente estén bien o mal.** No se midieron (`mapsfap.c` tiene cuerpos vacíos
  para las trigonométricas).
- **El redondeo en cadenas largas** fuera de la potencia y el logaritmo (π, por ejemplo): `PI-VERIFICATION.md`
  ya mide cuántos dígitos salen bien.
- **Tiempo.** Ciclos contados; están en la salida del banco.

## 7. Cómo reproducirlo

```bash
OPT=-O2 bash tools/fastsim/build.sh bench/precision.cpp /tmp/prec
/tmp/prec 64 128 256 > p.txt                     # 512 aparte: unos 16 minutos
python3 bench/verifica_precision.py p.txt --detalle
python3 tools/reproduce/cifras.py --solo PRECISION
```
