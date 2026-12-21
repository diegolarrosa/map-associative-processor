# tools/anomaly1024 — el techo de la escalera de saltos en cascada

Herramientas del experimento cerrado en **`docs/history/es/EXP-ANOMALIA-1024.md`**: la anomalía de la
suma arriba de 512 bits es el **salto máximo configurado**, no un límite del método.

**Carril evolutivo.** `repro/` está congelado y solo cambia para reparar portabilidad, así que
`build_conf.sh` y `build_trace.sh` son **copias** de `repro/build.sh` con un agregado cada una, en
vez de variables de entorno nuevas en el script que la nota técnica cita. El precio: si entra un
parche de portabilidad en `repro/build.sh`, hay que replicarlo en las dos copias.

`archive/` no se modifica nunca: los tres scripts parchean una copia temporal y la descartan.

**`build_conf.sh` y `build_trace.sh` son compartidos.** `tools/cost/` los usa para sus propios bancos
en vez de tener una tercera copia de `repro/build.sh`. Si se los cambia, revisar los dos carriles.

| archivo | qué hace |
|---|---|
| `build_conf.sh` | `repro/build.sh` + la configuración de hardware desde el entorno: `NSALTOS` (niveles de la escalera 1,2,4,…), `SALTOS` (escalera explícita), `NBITS` (`CANTIDAD_DE_BITS_MAP`) |
| `build_trace.sh` | `build_conf.sh` + histograma de `(código de operación, índice de salto)` por instrucción emitida. El total tabulado coincide con `clock_1` al ciclo |
| `sweep_suma.cpp` | mide la suma a cada ancho que se pase por argumentos: `bits tamVar ciclos ok\|MAL` |
| `trace_suma.cpp` | igual, más el volcado del histograma por ancho |
| `run_sweep.sh` | el experimento de control completo → CSV en stdout |
| `modelo.py` | el modelo de costo y su verificación contra el CSV. Sale con código 1 si algún punto se desvía |
| `escalera.py` | la forma cerrada para **cualquier** escalera (§7.3) y su verificación contra los dos CSV; `escalera.py 4096 1 4 16 …` predice un punto; `--demanda` compara la demanda contada |
| `recorridos_patch.sh` | `PATCH` para `build_conf.sh`: anota cada recorrido y cada desplazamiento de varias celdas en stderr |
| `demanda.cpp` | la suma, con las anotaciones encendidas solo alrededor de `c = a + b` |
| `run_escaleras.sh` | mide la suma con las escaleras de la entrada (`escaleras.txt`, una por línea) en el simulador rápido → `docs/history/escaleras-datos.csv` |

## Uso

```bash
# la escalera real (10 niveles, salto máximo 512)
bash tools/anomaly1024/build_conf.sh tools/anomaly1024/sweep_suma.cpp /tmp/s
/tmp/s 8 16 32 64 128 256 512 1024 2048 4096

# truncar a 6 niveles (salto máximo 32): el quiebre pasa a caer en 64 bits
NSALTOS=6 bash tools/anomaly1024/build_conf.sh tools/anomaly1024/sweep_suma.cpp /tmp/s6
/tmp/s6 8 16 32 64 128 256

# una escalera de potencias de cuatro
SALTOS="1 4 16 64 256" bash tools/anomaly1024/build_conf.sh \
    tools/anomaly1024/sweep_suma.cpp /tmp/pc4 && /tmp/pc4 8 16 32 64 128 256 512

# dónde se van los ciclos
bash tools/anomaly1024/build_trace.sh tools/anomaly1024/trace_suma.cpp /tmp/tr
/tmp/tr 512 1024 2048 4096

# el barrido completo y su verificación
./tools/anomaly1024/run_sweep.sh > docs/history/anomalia-1024-datos.csv
python3 tools/anomaly1024/modelo.py docs/history/anomalia-1024-datos.csv
```

## Avisos

- `NBITS=4` compila y corre, pero el resultado sale **mal** (`MAL` en el verificador `7+5==12`),
  igual que con el `cmap.h` básico. Solo 8 y 16 bits por celda dan resultados correctos: la suma de la
  librería rechaza celdas de menos de 8 bits (`docs/history/es/EXP-CELDA-DE-4-BITS.md`).
- Los anchos grandes con escalera corta son caros: 16384 bits con la escalera real tarda ~1,5 min;
  el barrido completo, del orden de una hora. `ANCHOS="8 16 … 1024" ./run_sweep.sh` para una pasada
  rápida.
- El histograma de `build_trace.sh` cuenta un incremento de entero por instrucción y **no toca
  `clock_1`**: los ciclos medidos con traza y sin traza son los mismos.
