# demanda — lo que pide un programa, separado de lo que cuesta cada operación

Carril evolutivo. Mide la **demanda** de un programa (qué operaciones pide a la librería, de qué ancho, cuántas
veces) y el **costo de referencia** de cada operación en cada perfil (`docs/history/es/PERFILES.md`), y predice
los ciclos del programa con otro perfil:

```
ciclos(programa, perfil) = B(programa) + Σ llamadas(op, ancho) × referencia(op, ancho, perfil)
```

| archivo | qué hace |
|---|---|
| `ganchos.c` | con `-finstrument-functions`, reparte `clock_1` por llamada de la capa C++ a la librería; solo el tramo que mide el programa (`DEMANDA_VENTANA`) |
| `patch.py`, `patch.sh` | sobre la copia de las fuentes, envuelve las 45 `MAP_S_*_n` para que cada llamada anote su forma (ancho y coma de los operandos, enteros, divisor corto declarado) |
| `costos.cpp` | el costo de referencia: una llamada de cada operación en una dimensión recién creada |
| `nombres.py` | direcciones de función a nombres, con `nm` |
| `demanda.py` | `predice`, `verifica` (las 51 predicciones de `EXP-DEMANDA-Y-COSTO.md` §3) y `tablas` |

Compila con el simulador rápido (`tools/fastsim/build.sh`, variables `EXTRA_C_MAS` y `PATCH_MAS`). Los programas
de π del banco imprimen su tramo medido si `DEMANDA_OUT` está definida; su salida normal no cambia.

```bash
python3 tools/demanda/demanda.py predice --saltos 13 --desde 2004 bench/pi_gl.cpp 40
python3 tools/demanda/demanda.py verifica --desde 2004
```

Resultados: `docs/history/es/EXP-DEMANDA-Y-COSTO.md`.
