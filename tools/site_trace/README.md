# site_trace — de qué línea sale cada ciclo

Carril evolutivo. `build_sitio.sh` es `tools/anomaly1024/build_trace.sh` más dos agregados, ambos en la
copia temporal del simulador:

- **Sitio**: por cada instrucción emitida, el código de operación, el índice de salto y las dos direcciones
  de retorno (quién la emite y quién llamó a ese). `MAPTRACE_dump()` las escribe en el archivo `SITEOUT`.
- **Profundidad de cadena**: cuántas celdas seguidas encadena una instrucción con cascada dentro del mismo
  ciclo. 1 = cada celda lee a una vecina que no cambió en esa instrucción.

`clasifica.py` resuelve las direcciones con `addr2line` y reparte los ciclos de la suma de 2004 en fases.
Las filas suman `clock_1` al ciclo.

```bash
NSALTOS=13 bash tools/site_trace/build_sitio.sh tools/anomaly1024/trace_suma.cpp /tmp/ts
SITEOUT=/tmp/ts_512.txt /tmp/ts 512 > /dev/null
python3 tools/site_trace/clasifica.py /tmp/ts 512=/tmp/ts_512.txt
```

Resultados en `docs/history/es/EXP-SUMA-SIN-OR.md`.
