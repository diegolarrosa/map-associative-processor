# tools/cost — el costo en ciclos de las cuatro operaciones

Herramientas del experimento cerrado en **`docs/history/es/EXP-ESCALADO-ARITMETICO.md`** (cómo
escalan la multiplicación y la división con el ancho).

**No hay build propio acá.** Estos programas se compilan con el build configurable de
`tools/anomaly1024/`, para no tener una tercera copia de `repro/build.sh`:

| archivo | qué hace |
|---|---|
| `sweep_ops.cpp` | mide suma, resta, multiplicación y división a cada ancho que se le pase |
| `trace_mult.cpp` | histograma de `(operación, salto)` de una multiplicación — de ahí sale el alcance `2n` |
| `capacidad.cpp` | cuántos operandos de `n` bits caben en un bloque (`docs/history/es/EXP-16-BITS-POR-CELDA.md` §2) |
| `modelo_costo.py` | las leyes de costo de las cuatro operaciones (exactas) y su verificación contra el CSV; sale con 1 si algo se desvía |
| `sitio_ops.cpp` | una multiplicación o una división con la traza de sitio (`tools/site_trace/build_sitio.sh`) |
| `sitios.py` | reparte la traza por línea del microcódigo (o por función, `--por-funcion`) y busca la ley exacta de cada una |

## Uso

```bash
# la tabla limpia: escalera larga, ningún punto tocado por el techo
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops
/tmp/ops 8 16 32 64 128 256 512 1024 2048

# la escalera real, para ver qué paga cada operación por falta de alcance
NSALTOS=10 bash tools/anomaly1024/build_conf.sh tools/cost/sweep_ops.cpp /tmp/ops10
/tmp/ops10 256 512 1024 2048

python3 tools/cost/modelo_costo.py docs/history/costo-aritmetico-datos.csv

bash tools/anomaly1024/build_trace.sh tools/cost/trace_mult.cpp /tmp/trm
/tmp/trm 8 16 32 64

# capacidad del bloque: 42 entran, 43 no (igual a 8, 64 y 512 bits)
bash tools/anomaly1024/build_conf.sh tools/cost/capacidad.cpp /tmp/cap
/tmp/cap 64 42 ; /tmp/cap 64 43
```

## Lo que hay que saber antes de agregar un banco acá

- **`lee()` cuesta ciclos**, y C++ no fija el orden de evaluación de los argumentos de una llamada
  (gcc va de derecha a izquierda). Hay que **congelar `clock_1` en una variable** antes de formatear,
  o el conteo sale inflado por dos órdenes de magnitud. `sweep_ops.cpp` lo hace.
- **El alcance de la escalera es parte del experimento, no un detalle.** Suma y resta necesitan `n`
  celdas; multiplicación y división, `2n`. Medir con `NSALTOS=10` arriba de 256 bits mezcla el costo
  de la operación con el exceso del techo (`docs/history/es/EXP-ANOMALIA-1024.md`).
- **El costo no depende de los valores de los operandos.** Están elegidos para que el resultado sea
  exacto en punto fijo a todo ancho, nada más. A 8 bits el margen es chico: `35×5=175` ya se pasa.
