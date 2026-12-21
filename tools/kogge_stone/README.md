# kogge_stone — suma en `Θ(log n)` con las instrucciones de 2002

Carril evolutivo. `ks_suma.cpp` suma muchas palabras a la vez con Kogge–Stone (1973), usando solo búsqueda
(`op0`), escritura donde la marca está en uno (`op1`) y búsqueda con cascada (`op6`). Sin cambios de
hardware: el OR del operador de prefijos es la escritura condicional.

Costo exacto `14·L + 18` ciclos, `L = log₂(bits)`; seis de las ocho columnas de la celda. Verifica contra aritmética del anfitrión y sale con 1
si algo falla.

```bash
NSALTOS=13 bash tools/anomaly1024/build_conf.sh tools/kogge_stone/ks_suma.cpp /tmp/ks
/tmp/ks 8 16 32 64 128 256 512 1024 2048
```

Necesita la escalera de saltos hasta `n/2` celdas: con la real de 10 saltos llega a 1024 bits. Compilado
con `tools/site_trace/build_sitio.sh` además vuelca la traza por instrucción (`SITEOUT=prefijo`).

Resultados y comparación con la suma de 2004: `docs/history/es/EXP-SUMA-SIN-OR.md`.
