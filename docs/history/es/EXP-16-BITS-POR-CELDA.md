# 16 bits por celda: mismo costo, 2,5 veces más variables por bloque

**Capa de evidencia — experimento cerrado.** 22 de octubre de 2026
**Perfiles:** `2004`; la suma de `src/l1/` de §1, `prefijos-v0` (histórico) (`docs/history/es/PERFILES.md`)
**Herramientas:** `tools/anomaly1024/build_conf.sh` con `NBITS=16`, `tools/cost/sweep_ops.cpp`,
`tools/cost/capacidad.cpp`, `repro/bench/pi.cpp`, `bench/compara_ks.sh suma`

> **Planteo del autor:** *"Con 8 bits tuve muchos problemas, con la multiplicación y otras operaciones, es
> muy ajustado, sobre todo en punto flotante; es posible que sirva mejor 16 bits, para no tener que hacer
> fragmentaciones por software."*

---

## 0. El resultado, en cinco líneas

1. **El costo en ciclos no cambia.** Las cuatro operaciones de punto fijo, las cuatro de punto flotante,
   la suma Kogge–Stone de `src/l1/` y π dan los **mismos ciclos y los mismos resultados** con 16 bits por
   celda que con 8. El microcódigo de 2004 no usa las 8 columnas de más para ir más rápido.
2. **Lo que cambia es cuánto entra en un bloque:** **42 → 106** variables de punto fijo y **20 → 52** de
   punto flotante, a cualquier ancho. Con 8 bits, 20 flotantes por bloque es el límite que obliga a
   repartir variables entre bloques: la fragmentación que el autor tuvo que hacer a mano.
3. **La eficiencia de almacenamiento sube de 65,6 % a 82,8 %**: el espacio de trabajo de la librería
   (auxiliares, distribución compleja) ocupa proporcionalmente menos.
4. **De paso, el costo del punto flotante**, pendiente desde la v4 (experimento 3): con mantisa de 32 bits,
   suma 948, resta 980, multiplicación 4.754 y división 11.668 ciclos, con error relativo ≤ 3·10⁻⁹.
5. **Precio:** una celda de 16 bits tiene el doble de almacenamiento. Si el almacenamiento es la mitad del
   área de la celda, el área crece ~1,5× y la capacidad 2,5×. **Neto favorable**, pero depende del área real
   de la celda, que no está medida.

---

## 1. Ciclos: idénticos

`NBITS=16` cambia `CANTIDAD_DE_BITS_MAP` en la copia del build (`EXP-ANOMALIA-1024.md` §2 ya lo había hecho
para la suma). Escalera de 13 saltos.

| | 8 bits por celda | 16 bits por celda |
|---|---|---|
| suma / resta / mult / div de punto fijo, 8 a 128 bits | 89 … 56.807 ciclos, `ok` | **idénticos**, `ok` |
| suma Kogge–Stone integrada (`src/l1/`), 8 a 2048 bits | 89 … 232 | **idénticos**; 0 diferencias en 80 sumas |
| punto flotante, mantisa 32 / exponente 8, 6 pares × 4 operaciones | 948 / 980 / 4.754 / 11.668 | **idénticos**, mismos resultados |
| π a 40 decimales (`repro/bench/pi.cpp`, escalera real) | `clock_1` = 28.756.021 | **28.756.005**; mismos dígitos, carácter por carácter |

Los 16 ciclos de diferencia en π son la única diferencia observada. No se investigó de dónde salen.

## 2. Capacidad: 2,5 veces más por bloque

Cantidad de variables que la librería puede crear en un bloque y todavía escribir, releer y operar
(búsqueda binaria; `tools/cost/capacidad.cpp` para punto fijo, un banco análogo con `creaFlot` para
punto flotante):

| | 8 bits por celda | 16 bits por celda | factor |
|---|---:|---:|---:|
| punto fijo, operandos de 8, 64 y 512 bits | **42** | **106** | 2,52× |
| punto flotante, mantisa 32 y 64, exponente 8 | **20** | **52** | 2,60× |

El bloque es de `8n` celdas en los dos casos. Con 16 bits por celda guarda `128n` bits; 106 operandos de
`n` bits son el **82,8 %** (con 8 bits por celda: 42 de 64, **65,6 %**).

## 3. Punto flotante: el costo que faltaba

Mantisa de 32 bits, exponente de 8, librería de 2004 sin cambios (`MapsVar::creaFlot`):

| operación | ciclos | contra punto fijo de 32 bits | error relativo máximo (6 pares) |
|---|---:|---:|---:|
| suma | 948 | 6,9× (138) | 2,8·10⁻⁹ |
| resta | 980 | 5,8× (170) | 9,1·10⁻¹⁰ |
| multiplicación | 4.754 | 2,1× (2.263) | 2,2·10⁻⁹ |
| división | 11.668 | 1,3× (9.163) | 2,5·10⁻⁹ |

La suma flotante cuesta casi 7 veces la de punto fijo: alinear exponentes y normalizar domina. **Ahí la
suma Kogge–Stone puede pesar**, si la alineación y la normalización usan la suma por dentro. Sin medir.

## 4. Lo que esto NO dice

- **El área de una celda de 16 bits.** Sin síntesis no se sabe cuánto de la celda es almacenamiento. Si es
  la mitad, la celda crece 1,5× y la capacidad 2,5×; si es casi toda, crece 2× y el neto sigue a favor (2,5×
  contra 2×).
- **Que la librería aproveche las 8 columnas de más para ir más rápido.** No lo hace: está escrita para 8.
  Una suma con columnas de sobra puede ahorrar instrucciones (la de `src/l1/` gasta 8 por no tener columnas
  para `a ⊕ b` y para el resultado parcial).
- **Punto flotante a otros anchos** y la precisión cerca de uno (el defecto conocido de 2008).

## 5. Estado

| Ítem | Estado |
|---|---|
| Que 16 bits por celda funcione en toda la librería | ✅ **Sí** — punto fijo, punto flotante, π y la suma de `src/l1/`, sin diferencias |
| Que cambie el costo en ciclos | ❌ **No** — idéntico (π: 16 ciclos menos de 28,7 M) |
| Capacidad por bloque | ✅ **42 → 106** fijo, **20 → 52** flotante |
| Costo del punto flotante (experimento 3) | ✅ **Medido** a mantisa 32: 948 / 980 / 4.754 / 11.668 |
| Área de la celda de 16 bits | ⬜ Necesita síntesis |
| Aprovechar las columnas de más en la suma | ❌ **No** (criterio del autor, 23-oct-2026): las columnas libres quedan para operaciones compuestas, que se definen en procesos útiles. Las primitivas se mejoran dentro de las tres columnas que ya usan |

## 6. Cómo reproducirlo

```bash
NBITS=16 NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops16
/tmp/ops16 8 16 32 64 128
NBITS=16 NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cost/capacidad.cpp /tmp/cap16
/tmp/cap16 64 106      # OK
/tmp/cap16 64 107      # Error: al crear variable
NBITS=16 bash tools/anomaly1024/build_conf.sh repro/bench/pi.cpp /tmp/pi16 && /tmp/pi16 40
NBITS=16 bash bench/compara_ks.sh suma 20 8 64 512 2048
```
