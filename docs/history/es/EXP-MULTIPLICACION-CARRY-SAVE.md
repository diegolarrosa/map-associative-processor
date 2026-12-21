# La multiplicación con carry-save: `n·L + 24n`, de 3,3× a 4,0× sobre la de 2004

**Capa de evidencia — experimento cerrado (prototipo).** 9 de noviembre de 2026
**Perfiles:** `2004`, `prefijos`, `prefijos+csa`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/multiplicacion/csa_mult.cpp`, `src/l1/mapk_mult.c`, `bench/mult_bits.cpp`, `bench/compara_mult.sh`
· **Reproducción:** `cifras.py`, grupos `MULT-CSA`, `MULT-CSA-LIB`, `MULT-CSA-BITS`, `PI-CSA`
**Sigue a:** `COSTO-DEL-CABLEADO.md` §1 (el 51 % de tráfico local), `EXP-ARITMETICA-PREFIJOS.md` (la
multiplicación con prefijos)

---

## Fe de erratas, 1-dic-2026: cascadas simétricas

**Las cifras de ciclos de este documento cambiaron** (`tools/simetrica/RESULTADO.md`). Según el autor, las
cascadas son simétricas: las operaciones 2 y 3 (leen de `i + s`) encadenan como la 6 y la 7. En el simulador de
2004 no encadenan, por el orden del recorrido. La paridad se escribía ya desplazada con un `op3` sobre toda la
palabra, y eso solo valía con la asimetría: con cascadas simétricas daba mal (36 % de los productos de la
librería). Ahora el corrimiento se parte en pares e impares, y la fuente de cada mitad está en la otra:

- **El núcleo** (§2 y §3) escribe la paridad en el lugar, en una columna libre (`X6`), y después la corre en dos
  mitades: `24 + L` por bit, en lugar de `20 + L`.
- **En la librería** (§7) no hay columna libre. La paridad pasa a `S` alta, que ya no hace falta, y se corre en dos
  mitades: `31 + L` por bit, en lugar de `26 + L`.

Los dos dan exacto con las dos semánticas (el simulador de 2004 tal cual y con `SIMETRICA=1`). Los resultados son
los mismos bit a bit; cambian solo los ciclos. **Las tablas del cuerpo quedan como estaban el 9-nov-2026; las
vigentes son estas.**

```
núcleo:     n·L + 24n + 14L + 32        (antes n·L + 20n + 14L + 32)
librería:   n·L + 31n + 22L + 123       (antes n·L + 26n + 22L + 123)
```

| bits | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 | 2.048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| núcleo (§3), antes | 148 | 258 | 472 | 902 | 1.780 | 3.586 | 7.312 | 15.006 | 30.892 | 63.674 |
| **núcleo (§3), ahora** | **164** | **290** | **536** | **1.030** | **2.036** | **4.098** | **8.336** | **17.054** | **34.988** | **71.866** |

| bits | 2004 | con prefijos | **carry-save en la librería** | sobre 2004 | sobre prefijos | antes |
|---:|---:|---:|---:|---:|---:|---:|
| 64 | 4.993 | 4.641 | **2.623** | 1,90× | 1,77× | 2.303 |
| 128 | 11.179 | 9.675 | **5.141** | 2,17× | 1,88× | 4.501 |
| 256 | 25.173 | 20.245 | **10.283** | 2,45× | 1,97× | 9.003 |
| 512 | 56.735 | 42.399 | **20.801** | 2,73× | 2,04× | 18.241 |
| 1.024 | 127.657 | 88.745 | **42.327** | 3,02× | 2,10× | 37.207 |
| 2.048 | 286.387 | 185.523 | **86.381** | 3,32× | 2,15× | 76.141 |
| 512, escalera real | 57.250 | 42.914 | **21.316** | 2,69× | 2,01× | 18.756 |

El núcleo sobre 2004 a 512 bits queda en 3,33× (antes 3,78×) y a 2.048 en 3,99× (antes 4,50×).

**π** (13 saltos, simulador rápido; la misma salida, dígito por dígito):

| programa | prefijos | carry-save | | decimales correctos | antes |
|---|---:|---:|---:|---:|---:|
| Chudnovsky, división corta, 40 | 1.006.240 | 790.260 | 1,27× | 55 | 764.660 |
| Chudnovsky, división corta, 160 | 10.621.248 | 7.250.420 | 1,46× | 169 | 6.902.260 |
| Borwein, 40 | 2.602.409 | 2.148.851 | 1,21× | 148 | 2.095.091 |
| Borwein, 160 | 11.738.386 | 9.656.404 | 1,22× | 170 | 9.441.364 |
| Gauss–Legendre, 40 | 1.511.210 | 1.273.632 | 1,19× | 83 | 1.245.472 |
| Gauss–Legendre, 160 | 7.844.821 | 6.555.975 | 1,20× | 170 | 6.422.855 |
| radicales anidados (2008), 40 | 18.518.427 | 18.518.427 | — | 74 | 18.518.427 |

**Lo que cambia en las conclusiones:** la ganancia de la librería sobre 2004 baja de 3,11× a 2,73× a 512 bits y de
3,76× a 3,32× a 2.048; sobre prefijos, de 2,32× a 2,04× y de 2,44× a 2,15×. Chudnovsky con división corta a 160 decimales
pasa de 1,54× a 1,46×. El sentido no cambia: el `n·L²` desaparece igual.


---

## 0. El resultado, en cinco líneas

(Las cifras de esta sección y de las siguientes son las del 9-nov-2026, antes de la fe de erratas de arriba.)

1. **El "tráfico local" de la multiplicación casi no es tráfico.** Repartido por la función que lo emite, el
   79 % de las instrucciones sin cascada está **dentro de las rutinas de suma** (el incremento del acarreo y
   la suma de 4 bits). No es desplazar ni enmascarar: es la suma.
2. **Por eso la "cota absoluta" de 1,96× (`COSTO-DEL-CABLEADO.md` §2) era falsa.** Suponía que esas
   instrucciones no cambian si cambia la suma.
3. **Un multiplicador con carry-save**, escrito solo con las instrucciones de 2002, guarda los acarreos en
   cada paso y hace **una sola** suma con propagación al final. Cuesta **`n·L + 20n + 14L + 32`**, exacto
   de 4 a 2.048 bits, con profundidad de cadena 1.
4. **A 512 bits: 15.006 instrucciones**, contra 56.735 de la librería de 2004 (**3,78×**) y 42.399 de la
   librería con prefijos (**2,83×**). A 2.048 bits, **4,50×** y **2,91×**. El `n·L²` desaparece.
5. **Integrada a la librería** (§7, 9-nov-2026): el lazo de `MAPOLUES_multiplicacion_c2` reemplazado, con
   el signo y el formato de 2004. **`n·L + 26n + 22L + 123`**, exacto; 216 productos de ancho completo
   idénticos a los de 2004 y al anfitrión; **3,11× a 512 bits y 3,76× a 2.048**; π por Chudnovsky a 160
   decimales, 1,54× menos instrucciones y los mismos dígitos. Es el perfil `prefijos+csa` (`PERFILES.md`),
   el vigente de los informes desde el 9-nov-2026.

---

## 1. Dónde gasta la multiplicación

`tools/cost/sitio_ops.cpp` con la traza de sitio, a 512 bits, escalera de 13 saltos. Instrucciones **sin
cascada** (el bit 1 del código de operación en cero), por la función que las emite:

| función | sin cascada | con cascada | qué es |
|---|---:|---:|---|
| `MAPLOUET3_incremento_cdym` | 12.332 | 7.716 | el incremento del acarreo (suma condicional) |
| `MAPOLUE_suma_con_dos_auxiliares_cdym` | 10.867 | 3.580 | la suma de 4 bits y la de doble longitud |
| `MAPOLUES_multiplicacion_c2` | 2.208 | 3.204 | el cuerpo de la multiplicación |
| desplazamientos (`…_pot2`, dos funciones) | 3.066 | 2.044 | el registro de desplazamiento y suma |
| `MAPLOT1_incremento_cdym` | 767 | 2.046 | la conversión de signo |
| el resto | 36 | | |
| **total** | **29.276 (51,6 %)** | **27.459** | |

**23.199 de las 29.276 instrucciones locales son de las sumas.** La partición de `COSTO-DEL-CABLEADO.md` §1
estaba bien contada, pero leída mal: "no toca la cascada" no quiere decir "no es la suma". Una suma de la
celda también busca y escribe en el lugar (genera, propaga, la suma final), y esas instrucciones se van
con la suma cuando la suma cambia.

La multiplicación de 2004 es la de desplazamiento y suma, con **carry-save por grupos de 4 bits**: por cada
bit del multiplicador, una suma segmentada en grupos de 4 bits, la difusión del bit del multiplicador y dos
desplazamientos de un bit; cada 4 bits, una suma completa de doble longitud resuelve los acarreos. Las
`n/4` sumas completas son el `n·L²`. Con prefijos (`src/l1/`) esas sumas pasan a `3·n·L + 6n`, y la
multiplicación queda en `≈ 4·n·L + 46,5·n` (42.399 a 512 bits).

## 2. El algoritmo

`tools/multiplicacion/csa_mult.cpp`. Una palabra de `2n` celdas, una celda por bit. Columnas: **seis de las
ocho**.

| columna | qué guarda |
|---|---|
| `A` | el multiplicando, en la mitad alta, fijo |
| `S1`, `S2` | la suma parcial, que es también el registro de desplazamiento: empieza con el multiplicador en la mitad baja; en cada paso sale un bit del multiplicador por la celda 0 y entra un bit del producto. Se alternan: la nueva se escribe ya desplazada |
| `C1`, `C2` | los acarreos guardados, alternados |
| `M` | el bit del multiplicador, difundido a la mitad alta |

Paso `j`, con el bit `j` del multiplicador en la celda 0 de `S`:

| | instrucciones |
|---|---:|
| borrar `M`, el acarreo nuevo y la suma nueva (una escritura de tres columnas) | 2 |
| sembrar: `M(n) = S(0)` con un salto de `n`, y `S(0) = 0` | 4 |
| difundir `M` en la mitad alta: nivel `k`, las celdas con el bit `k` en uno copian de `i − 2^k` | `L` |
| acarreo nuevo = mayoría(`S`, `C`, `A·M`), **en el lugar** | 6 |
| suma nueva = paridad(`S`, `C`, `A·M`) **de la celda `i + 1`**, en la otra columna | 8 |
| **por bit** | **`20 + L`** |

Tres detalles que hacen la cuenta:

- **El acarreo no se mueve.** Va a la celda de arriba, pero la suma se desplaza una celda hacia abajo en el
  mismo paso: los dos corrimientos se cancelan.
- **La difusión cuesta `L`, no `2L`.** Después de una escritura en cascada (`op7`), el registro `q` de cada
  celda coincide con `M`: el nivel siguiente no necesita volver a buscar. Cada nivel lee celdas que no
  están seleccionadas, así que ninguna instrucción encadena.
- **La paridad se escribe desplazada.** Cuatro patrones con el acarreo nuevo ya calculado: (acarreo 0,
  `S` = 1), (acarreo 0, `C` = 1), (acarreo 0, `A·M` = 1), (acarreo 1 y los tres en 1). Cada patrón es una
  búsqueda y una escritura con cascada desde `i + 1` (`op3`), que lee celdas todavía no procesadas.

Al final, `S + C` con la suma Kogge–Stone de `tools/kogge_stone/` sobre `2n` celdas: `14·(L + 1) + 18`. Total:

```
ciclos = n·(20 + L) + 14·(L + 1) + 18  =  n·L + 20n + 14L + 32
```

## 3. Resultados

Escalera de 13 saltos, 8 bits por celda, 16 productos por ancho en un bloque. Cada uno se compara bit a bit
con el anfitrión: todos unos por todos unos, `(2ⁿ − 1)·1`, `2ⁿ⁻¹·2ⁿ⁻¹`, cero por algo, y al azar.

| bits | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 | 2.048 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| lazo, `n·(20 + L)` | 88 | 184 | 384 | 800 | 1.664 | 3.456 | 7.168 | 14.848 | 30.720 | 63.488 |
| suma final | 60 | 74 | 88 | 102 | 116 | 130 | 144 | 158 | 172 | 186 |
| **total** | 148 | 258 | 472 | 902 | **1.780** | 3.586 | 7.312 | **15.006** | 30.892 | **63.674** |
| resultado | ok | ok | ok | ok | ok | ok | ok | ok | ok | ok |

**Exacto en los 10 anchos.** Profundidad de cadena 1 en todas las instrucciones, medida con la traza de sitio
a 64 y 512 bits (cuyo total coincide con `clock_1`).

| bits | 2004 | con prefijos (`src/l1/`) | **carry-save** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|
| 64 | 4.993 | 4.641 | **1.780** | 2,81× | 2,61× |
| 128 | 11.179 | 9.675 | **3.586** | 3,12× | 2,70× |
| 256 | 25.173 | 20.245 | **7.312** | 3,44× | 2,77× |
| 512 | 56.735 | 42.399 | **15.006** | **3,78×** | **2,83×** |
| 1.024 | 127.657 | 88.745 | **30.892** | 4,13× | 2,87× |
| 2.048 | 286.387 | 185.523 | **63.674** | **4,50×** | **2,91×** |

La ganancia sobre 2004 crece con el ancho porque se va el `n·L²`: la de 2004 es `5/8·n·L² + …`, esta es
`n·L + 20n`. Sobre la de prefijos tiende a 4× (`4·n·L` contra `n·L`), lentamente.

## 4. Lo que esto NO dice

- **Que la librería multiplique así.** Esta sección mide el núcleo, aparte de la librería: **sin signo**, con
  los operandos cargados directamente en sus columnas. La integración, con el signo y el formato de 2004,
  está en §7: cuesta `6n + 8L + 91` más que el núcleo.
- **Las columnas, al final.** El lazo usa seis. La suma final con la Kogge–Stone `G`/`P` usa una más
  (siete); con la formulación `G`/`K` de `src/l1/` (tres columnas de escritura) entraría en seis. No está
  hecho.
- **Booth radix-4.** No está evaluado. Con este esquema el término que crece es la difusión (`L` por bit),
  y Booth necesita difundir tres marcas por cada dos bits (cero, doble, signo): `1,5·L` por bit. Ganaría
  en la parte constante y perdería en la que crece. Además, con dos multiplicandos (`A` y `2A`) y las
  columnas alternadas no entra en ocho columnas; con celdas de 16 bits sí.
- **La división.** Su `n·L²` es la suma de doble longitud de cada bit del cociente, y cada paso necesita el
  signo del resto anterior. Con el resto en carry-save haría falta elegir el dígito mirando unos pocos bits
  altos (división SRT). No está evaluado.

## 5. Fe de erratas de `COSTO-DEL-CABLEADO.md` (9-nov-2026)

`COSTO-DEL-CABLEADO.md` §1 decía que el 51 % sin cascada era *"desplazar, enmascarar, seleccionar el bit
del multiplicador, escribir el producto parcial"*, y §2 sacaba de ahí una **cota absoluta de 1,96×** para
todo lo que viniera del lado de la suma. **Las dos cosas están mal.** El 79 % de esas instrucciones está en
las rutinas de suma (§1 de este documento); la cota suponía que no cambian cuando cambia la suma. El
prototipo de §3 multiplica **3,78× más rápido** a 512 bits. El conteo de §1 de ese documento (29.276
instrucciones sin cascada, 51,6 %) sigue siendo correcto; lo que se corrige es la lectura. Corregido en ese
documento, en `EXP-SUMA-SIN-OR.md` y en `MARGEN-ALGORITMICO.md`.

## 6. Cómo reproducirlo

```bash
# en la libreria (§7): 2004 contra carry-save, operandos de ancho completo (3 min)
bash bench/compara_mult.sh 12 64 128 256 512 1024 2048
PERFIL=prefijos+csa NSALTOS=13 bash src/l1/build.sh tools/cost/sweep_ops.cpp /tmp/oc && /tmp/oc 512

NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/multiplicacion/csa_mult.cpp /tmp/cm
/tmp/cm 4 8 16 32 64 128 256 512 1024 2048            # sale con 1 si algún producto falla

# profundidad de cadena
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/multiplicacion/csa_mult.cpp /tmp/cmt
SITEOUT=/tmp/cmt /tmp/cmt 512 > /dev/null && awk '{if($5>m)m=$5} END{print m}' /tmp/cmt_512.txt

# el reparto de §1
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/cost/sitio_ops.cpp /tmp/so
SITEOUT=/tmp/m512.txt /tmp/so mult 512
python3 tools/cost/sitios.py --por-funcion /tmp/so 512=/tmp/m512.txt
```

---

## 7. En la librería (9-nov-2026)

`src/l1/mapk_mult.c`, `MAPK_mult_csa`. La rutina de 2004 ya deja, antes de su lazo, el estado del que parte
el núcleo: los dos operandos en positivo en `x1` (mitad baja: el multiplicador; alta: el multiplicando) y el
multiplicador copiado en la mitad baja de `s`. `src/l1/patch.py` envuelve el lazo de 2004 en
`if(!MAPK_mult_csa(...)){ … }`; lo de antes (la conversión a positivo) y lo de después (el signo del producto)
quedan como estaban.

**Qué cambia respecto del núcleo.** La librería guarda los bits a paso 2 (celdas pares e impares, dos
"carriles") y sus auxiliares tienen distintas longitudes. `s`, `x1` y `x3` son de doble longitud y hacen de
`S`, `A` y la otra `S`. `x4`, `x5` y `x6` son de longitud simple, en la mitad alta, y hacen de los dos
acarreos y de `M`: en la mitad baja esas columnas son de otros datos. Las búsquedas que las leen van con el
patrón de la mitad alta, y la mitad baja se desplaza aparte: **`26 + L` por bit** en lugar de `20 + L`.
Al final, `q = 0` en la mitad baja (3 instrucciones), la suma de la mitad alta con `MAPK_prefijos`
(`12·L + 24`) y la copia a `s` (4).

**Un error que hubo que corregir.** La suma final lee, para el bit 0 de la mitad alta, el registro `q` de la
celda de abajo. En la suma de la librería esa celda es la de arriba de la instancia anterior, con `q`
limpio; acá es la última de la mitad baja, con el `q` que dejó el último desplazamiento. Daba mal el bit `n`
del producto en 53 de los 144 productos con coma (los de coma 0 no lo ven: ese bit no entra en el resultado). Lo
encontró la comparación de §7.1; la corrección son esas 3 instrucciones.

**Con la escalera real** falta el salto de `2n` celdas que siembra el bit del multiplicador. La siembra pasa
entonces `q` por celdas de la mitad baja, con búsquedas en cascada de máscara vacía que no escriben: un
salto más por bit. Así entra a 512 bits; a 1.024 le falta un nivel de la difusión y queda la de prefijos.

### 7.1 Verificación

`bench/mult_bits.cpp` escribe los bits de los operandos **directamente en sus celdas**, a ancho completo, y
lee los del producto. `bench/compara_mult.sh` lo compila con la multiplicación de 2004 y con esta, y compara
bit a bit entre las dos y contra el anfitrión (`⌊a·b / 2^coma⌋` en `n` bits, complemento a dos). Por ancho:
tres posiciones de la coma (0, `n/2`, `n − 2`) y 12 casos (−1·−1, el máximo y el mínimo al cuadrado,
mínimo·−1, cero por algo, y al azar).

| | productos | distintos de 2004 | distintos del anfitrión |
|---|---:|---:|---:|
| 64 a 2.048 bits, 13 saltos | 216 | **0** | **0** |
| 64 a 1.024 bits, escalera real | 96 | **0** | **0** |
| 64 y 512 bits, 16 bits por celda | 36 | **0** | **0** |

La de 2004 también coincide con el anfitrión en los 348. Los ciclos no dependen del dato, y profundidad de
cadena 1 en todas las instrucciones, de 64 a 2.048 bits.

### 7.2 Resultados

Contadas por función (`tools/cost/sitios.py`), ley exacta en seis anchos:

```
mult = n·L + 26n + 22L + 123        (la de 2004: 5/8·n·L² + 17/8·n·L + 163/4·n + 10L + 69)
       MAPK_mult_csa  n·L + 26n + 7   ·  MAPK_prefijos  12L + 24  ·  la conversión de 2004  10L + 92
```

| bits | 2004 | con prefijos | **carry-save** | sobre 2004 | sobre prefijos |
|---:|---:|---:|---:|---:|---:|
| 64 | 4.993 | 4.641 | **2.303** | 2,17× | 2,02× |
| 128 | 11.179 | 9.675 | **4.501** | 2,48× | 2,15× |
| 256 | 25.173 | 20.245 | **9.003** | 2,80× | 2,25× |
| 512 | 56.735 | 42.399 | **18.241** | **3,11×** | **2,32×** |
| 1.024 | 127.657 | 88.745 | **37.207** | 3,43× | 2,39× |
| 2.048 | 286.387 | 185.523 | **76.141** | **3,76×** | **2,44×** |
| 512, escalera real | 57.250 | 42.914 | **18.756** | 3,05× | 2,29× |

La suma, la resta y la división no cambian.

**π, de punta a punta** (13 saltos, simulador rápido), contra la librería con prefijos. **La misma salida**,
dígito por dígito:

| programa | prefijos | carry-save | | decimales correctos |
|---|---:|---:|---:|---:|
| Chudnovsky, división corta, 40 | 1.006.240 | 764.660 | 1,32× | 55 |
| Chudnovsky, división corta, 160 | 10.621.248 | **6.902.260** | **1,54×** | 169 |
| Borwein, 40 | 2.602.409 | 2.095.091 | 1,24× | 148 |
| Borwein, 160 | 11.738.386 | 9.441.364 | 1,24× | 170 |
| Gauss–Legendre, 40 | 1.511.210 | 1.245.472 | 1,21× | 83 |
| Gauss–Legendre, 160 | 7.844.821 | 6.422.855 | 1,22× | 170 |
| radicales anidados (2008), 40 | 18.518.427 | 18.518.427 | — | 74 |

El programa de 2008 no cambia: gasta en raíces cuadradas, que no pasan por esta multiplicación.

**Un perfil propio.** `MAPK_MULT_CSA = 0` deja `src/l1/` como estaba, con las cifras que citan los demás
documentos (las de la multiplicación con prefijos): es el perfil `prefijos`. Con la multiplicación con
carry-save es el perfil `prefijos+csa` (`PERFILES.md`), que se compila con `PERFIL=prefijos+csa` y es, desde
el 9-nov-2026, el vigente de los informes.
