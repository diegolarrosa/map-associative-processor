# La celda de 4 bits: la librería de 2004 no la acepta, la máquina sí

**Capa de evidencia — experimento cerrado.** 9 de noviembre de 2026
**Perfiles:** `2004`, `suelto` (`docs/history/es/PERFILES.md`)
**Código:** `tools/cuatro_bits/suma4.cpp` · **Reproducción:** `cifras.py`, grupo `CELDA-4`
**Sigue a:** `EXP-ANOMALIA-1024.md` §7.1, que dejó declarado sin investigar por qué con 4 bits por celda la
suma sale mal

---

## 0. El resultado, en cinco líneas

1. **Con 4 bits por celda la librería de 2004-2008 no calcula mal: no calcula.** La suma en complemento a dos
   empieza con `#if CANTIDAD_DE_BITS_MAP < 8  return 1;  //Error de sistema`, y el envoltorio de C++ ignora
   el código de error. El resultado queda como estaba (0), y el verificador dice `MAL`.
2. **Es una decisión de diseño, en 5 lugares** de `archive/MAP/Ap/mapfap.c`: la suma y las cuatro rutinas de
   entrada y salida por celda. Además, los formatos de operación ubican auxiliares en hasta 6 posiciones de
   bit de la celda.
3. **El archivo muestra cuándo pasó.** De los programas de microcódigo de 2004 que declaran su celda, **66
   usan 4 bits** (comparación, complemento, conversión, desplazamientos, incremento y decremento:
   primitivas) y **108 usan 8 bits**, entre ellos **toda la aritmética** de varios bits. Los de 4 bits van de
   marzo a octubre de 2004; los de 8, desde abril.
4. **Con las instrucciones de 2002 y celdas de 4 bits, una suma de `n` bits funciona**: dos celdas por bit,
   `12·L + 22` instrucciones, correcta de 2 a 1.024 bits (`tools/cuatro_bits/suma4.cpp`).
5. **Conclusión:** la celda de 4 bits de la solicitud alcanza para la aritmética; la de 8 de la librería es
   una elección de organización de los datos, no un requisito de la máquina.

---

## 1. Qué hace la librería con 4 bits

`tools/anomaly1024/sweep_suma.cpp` con `NBITS=4` cuesta **80 instrucciones a cualquier ancho** y da `MAL`. Un
costo constante dice que el algoritmo no corre. Paso a paso:

- Las variables se cargan bien: `a = 7`, `b = 5`, `c = 0` quedan guardados correctamente.
- `MAP_S_suma_n` (`archive/MAP/Ap/mapsfap.c`) mueve los operandos a los auxiliares, elige complemento a dos
  (`MAP_S_busca_tipo_de_dato_3` da 4, igual que con 8 bits) y llama a `MAPOLUE_suma_con_dos_auxiliares_c2`
  (`archive/MAP/Ap/mapfap.c`).
- Esa rutina **devuelve 1 antes de emitir ninguna instrucción**:

  ```c
  #if CANTIDAD_DE_BITS_MAP < 8
     return 1;//Error de sistema
  #endif
  ```

- `MAP_S_suma_n` no mira el valor de retorno y copia el resultado (que no se escribió) a `c`.

Medido con la traza de sitio: con 8 bits, la suma emite 27 instrucciones en
`MAPOLUE_suma_con_dos_auxiliares_c2` y 10 en el incremento; con 4 bits, ninguna. Las 60 instrucciones que
quedan son los movimientos de operandos y resultado.

El mismo guardia está en `MAPUE_entrada_y_salida_por_celda_comienzo`, `…_ordena_para_la_entrada`,
`…_ordena_para_la_salida` y `…_restaura`. Y `MAP_S_carga_un_elemento_en_la_pila_del_formato_de_operacion`
ubica los auxiliares de la suma (`x1` a `x5`, `y1` a `y6`) en las posiciones de bit 0 a 5 de la celda: con 4
bits, las posiciones 4 y 5 caen en la celda siguiente. La librería está escrita para celdas de 8 bits. Con 5,
6 o 7 no compila: la máscara de datos de la celda (`MASCARA_DATOS_CELDA_MAP`, `archive/MAP/map2_def.h`) está
definida para 1, 2, 4, 8, 16 y 32 bits.

## 2. Cuándo pasó de 4 a 8 bits

La herramienta de programación y visualización de 2004, PFSV (28-02-2004), admite 4 y 8 bits por celda, y
**su celda por omisión es de 4 bits** (`archive/PFSV/…/v_map2_d.c`: *"por defecto cada celda contiene cuatro
bits"*). Cada programa de microcódigo declara su configuración en la cabecera
(`CANTIDAD_DE_BITS_MAP`). Contados, con las fechas de `docs/history/archive-fechas.tsv`:

| celda declarada | programas | qué son | modificados |
|---|---:|---|---|
| 4 bits | 66 | comparación (16), operaciones simples (11), incremento y decremento (17), conversión (7), desplazamiento (7), complemento (3), expansión, distribución, entrada y salida, AND y NAND | 20-mar-2004 a 31-oct-2004 |
| 8 bits | 108 | suma, resta, multiplicación, división y raíz cuadrada, y sus macros | desde 28-abr-2004 (107 de 2004, 1 de 2008) |

Las primitivas se escribieron con la celda de la solicitud; la aritmética de varios bits, ya con 8.

## 3. Una suma de `n` bits con celdas de 4 bits

`tools/cuatro_bits/suma4.cpp`, solo con las instrucciones de la celda de 2002. Dos celdas por bit:

```
bit j:   celda 2j    (par)     A  B  G  K      operandos; el rango genera / anula acarreo
         celda 2j+1  (impar)   R  T  C  ·      resultado; marca; acarreo que entra
```

1. `G = a·b`, `K = ā·b̄` en las pares; `R = a ⊕ b` en las impares, por cascada de distancia 1 (4 + 4).
2. El bit 0 es decisivo: sin acarreo de entrada (2).
3. Prefijos (Kogge–Stone, en la forma `G`/`K` de `src/l1/mapk_suma.c`): el nivel `k` combina el bit `j` con
   el `j − 2ᵏ`, que está a `2ᵏ⁺¹` celdas. Cada paso se parte en dos instrucciones según el bit `k` del índice,
   así ninguna lee lo que ella misma escribe (`12·L − 6`).
4. El acarreo que entra al bit `j` es `G` del bit `j − 1`: de la celda `2j − 2` a la `2j + 1`, en dos saltos
   de 1 y de 2, porque 3 no es potencia de dos (6).
5. `R = R ⊕ C`, con `T` de marca (8).

Una palabra por bloque: una fuente de cascada fuera del bloque da `q = 0` (solicitud de 2002), así que el bit 0
no recibe nada de afuera. Cada ancho se verifica contra el anfitrión en 24 sumas: todos unos más uno
(acarreo de punta a punta), ceros, unos, alternados y 20 al azar.

| `n` | 2 | 4 | 8 | 16 | 32 | 64 | 128 | 256 | 512 | 1.024 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| instrucciones | 34 | 46 | 58 | 70 | 82 | 94 | 106 | 118 | 130 | 142 |
| resultado | ok | ok | ok | ok | ok | ok | ok | ok | ok | ok |

**`12·L + 22`, exacto.** Para comparar: Kogge–Stone con celdas de 8 bits, una celda por bit, cuesta
`14·L + 18` (`EXP-SUMA-SIN-OR.md`), y la suma de la librería de 2004, `2,5·L² + 4,5·L + 53`. Con dos celdas
por bit, el salto más largo es de `n` celdas, el mismo alcance que pide la suma con una celda por bit.

## 4. Lo que esto NO dice

- **Que la librería entera funcione con 4 bits.** Solo la suma está escrita para 4 bits, y aparte de la
  librería. La multiplicación, la división y la raíz de 2004 siguen pidiendo 8.
- **Qué celda conviene.** Con 4 bits hacen falta el doble de celdas por variable; con 8 o 16, menos celdas y
  más columnas por celda. Es un compromiso de área y de cableado que necesita síntesis.
- **Por qué el autor eligió 8 en 2004, según el archivo.** El archivo muestra cuándo, no por qué. *El autor
  lo confirmó el 9-nov-2026: el requisito de 8 bits lo puso por la cantidad de auxiliares que hacen falta
  para construir la torre de operaciones*, consistente con la ubicación de los auxiliares de §1.

## 5. Cómo reproducirlo

```bash
NBITS=4 NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/anomaly1024/sweep_suma.cpp /tmp/s && /tmp/s 8 64
# 80 ciclos a cualquier ancho, MAL
NBITS=4 NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cuatro_bits/suma4.cpp /tmp/s4
/tmp/s4 2 4 8 16 32 64 128 256 512 1024       # sale con 1 si alguna suma falla
grep -n "CANTIDAD_DE_BITS_MAP *< *8" archive/MAP/Ap/mapfap.c
```
