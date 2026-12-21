# multiplicacion — la multiplicación con carry-save, con las instrucciones de 2002

Carril evolutivo. `csa_mult.cpp` multiplica `n × n → 2n` bits sin signo, muchas palabras a la vez, con
acumulación en carry-save: guarda los acarreos en cada paso y hace una sola suma con propagación al final
(Kogge–Stone). Solo usa búsqueda (`op0`), escritura donde la marca está en uno (`op1`) y escritura con
cascada (`op3`, `op7`). Siete de las ocho columnas en el lazo.

Costo exacto `n·L + 24n + 14L + 32` ciclos (`n·L + 20n + 14L + 32` hasta el 1-dic-2026: la paridad se corría con
un `op3` sobre toda la palabra, que con cascadas simétricas encadena; ver `tools/simetrica/`), `L = log₂(bits)`; profundidad de cadena 1. Verifica contra el
anfitrión y sale con 1 si algún producto falla.

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/multiplicacion/csa_mult.cpp /tmp/cm
/tmp/cm 4 8 16 32 64 128 256 512 1024 2048
```

Escribe las celdas directamente para cargar los operandos, así que corre con el simulador de 2004 (no con
`tools/fastsim/`). Compilado con `tools/site_trace/build_sitio.sh` vuelca la traza por instrucción
(`SITEOUT=prefijo`).

Resultados, y lo que no dice (signo, integración a la librería, Booth): `docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md`.
