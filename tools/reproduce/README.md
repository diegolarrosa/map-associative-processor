# reproduce — todas las cifras, un comando

Carril evolutivo. `cifras.py` vuelve a medir las cifras que citan los documentos y las compara con el
valor escrito en cada uno. Sale con 1 si alguna difiere.

```bash
python3 tools/reproduce/cifras.py                     # nivel rápido: 811 cifras, ~14 min con 4 núcleos
python3 tools/reproduce/cifras.py --nivel completo    # todo: alrededor de una hora con 4 núcleos (π a 320: 31 min; el programa de 2008 a 320: 27 min)
python3 tools/reproduce/cifras.py --solo 'PI|FLOT'    # algunos grupos
python3 tools/reproduce/cifras.py --lista             # qué grupos hay y de qué documento sale cada uno
python3 tools/reproduce/cifras.py --informe cifras.md # la tabla completa en Markdown
python3 tools/reproduce/cifras.py --simulador rapido  # lo mismo con tools/fastsim/ (ver tools/conformance/)
```

Requisitos: los de `repro/build.sh` (gcc/g++, iconv, perl) y Python 3, sin paquetes. Los decimales de π
se cuentan con `bench/verifica_pi.py`, siempre **sin el 3**.

## Cómo está hecho

- **Los valores esperados están en el script**, al lado de la referencia al documento y a la sección de donde
  salen. Los que tienen CSV en `docs/history/` se leen del CSV. Si un documento cambia una cifra, se cambia
  acá. Si el código cambia una cifra, el script lo detecta.
- **Compila con los mismos scripts que citan los documentos**: `repro/build.sh` para la reproducción
  congelada, `tools/anomaly1024/build_conf.sh` para la librería de 2004 con escalera y bits por celda a
  elección, `src/l1/build.sh` para la aritmética de prefijos y `tools/site_trace/build_sitio.sh` para la
  traza. `archive/` no se toca.
- Cada build se hace una sola vez y los grupos corren en paralelo (`-j`, por omisión la cantidad de
  núcleos). Binarios y salidas van a `.reproduce/`, que git ignora.
- **El simulador.** Por omisión, el de 2004 (`f_MAP`). Con `--simulador rapido`, los mismos programas se
  compilan con `tools/fastsim/` y las salidas van a `.reproduce/rapido/`; `tools/conformance/compara.py`
  compara las dos corridas byte por byte. Los grupos `PI-2008-*` y `FASTSIM-FUZZ` usan siempre el rápido: el
  primero porque con `f_MAP` tardaría de horas a días, el segundo porque compara los dos.
- **Rápido y completo** miden las mismas cifras. El nivel completo agrega los anchos y las escaleras que
  tardan (la predicción de 16384 bits, las escaleras de 4 a 8 saltos a 1024 y 2048 bits, el presupuesto de
  cableado con salto máximo de 8 a 128, π de Gauss–Legendre a 80, 160 y 320 decimales) y más casos por
  operación.

## Qué controla

| grupo | documento |
|---|---|
| `ARCHIVO` | `archive-sha256.txt` y `ARCHIVE-FECHAS.md`: `archive/` intacto, y el manifiesto de fechas atado a él |
| `REPRO-SUMA`, `REPRO-PI` | `A4-SCALING.md`, `PI-VERIFICATION.md`: la reproducción congelada |
| `ANOM-*`, `MODELOS` | `EXP-ANOMALIA-1024.md` y su CSV: la suma con cada escalera, la predicción, los modelos |
| `COSTO-*`, `16BITS-OPS` | `EXP-ESCALADO-ARITMETICO.md` y su CSV; `EXP-16-BITS-POR-CELDA.md` §1 |
| `CABLE-*` | `docs/design/es/COSTO-DEL-CABLEADO.md` §4: el presupuesto por salto máximo |
| `FASES`, `KS-SUELTA` | `EXP-SUMA-SIN-OR.md` y su CSV: la suma de 2004 por fase, Kogge–Stone `14·L + 18` |
| `PREF-*` | `EXP-ARITMETICA-PREFIJOS.md`: las cinco operaciones, 2004 contra prefijos, resultados idénticos |
| `REAL-*` | `EXP-PREFIJOS-ESCALERA-REAL.md` §2 y §6: la escalera real |
| `FLOT-*` | `EXP-PREFIJOS-ESCALERA-REAL.md` §4 y `EXP-16-BITS-POR-CELDA.md` §3: punto flotante |
| `CAPACIDAD` | `EXP-16-BITS-POR-CELDA.md` §2: cuántas variables entran |
| `DIV-CORTA*`, `PI-CORTA*` | `EXP-DIVISION-CORTA.md`: el prototipo, la división en la librería contra la de 2004, Chudnovsky |
| `PRECISION` | `EXP-PRECISION-2008.md`: bits perdidos por operación a 64 y 128 bits, y la carga que falla |
| `ANOM-32768` | `EXP-ANOMALIA-1024.md` §6: la predicción de 32.768 bits |
| `ASOCIATIVA` | `EXP-BUSQUEDA-ASOCIATIVA.md`: la búsqueda libre en `2k − 1` salidas y la división de prueba en paralelo |
| `ESCALERA-FORMA`, `ESCALERAS` | `EXP-ANOMALIA-1024.md` §7.3: la forma cerrada para cualquier escalera, contra 198 puntos, y las 12 escaleras medidas (3 en el nivel rápido) |
| `MULT-CSA` | `EXP-MULTIPLICACION-CARRY-SAVE.md` §3: la multiplicación con carry-save, `n·L + 24n + 14L + 32` |
| `MULT-CSA-LIB`, `MULT-CSA-BITS`, `PI-CSA*` | ídem §7: en la librería (perfil `prefijos+csa`), `n·L + 31n + 22L + 123`; operandos de ancho completo contra 2004 y el anfitrión; π |
| `DIV-SRT`, `RAIZ-SRT` | `EXP-DIVISION-SRT.md` §3 y §6: la división y la raíz con el resto en carry-save, `2nL + 78n + 25L + 59` y `2nL + 96n + 13L + 37` |
| `DIV-SRT-LIB`, `DIV-SRT-BITS`, `PI-SRT*`, `DEMANDA-SRT` | `EXP-DIVISION-SRT-LIBRERIA.md`: la división SRT en la librería (perfil `prefijos+csa+srt`), `(2·tam − 1)(2L + 79) + E`; cocientes de ancho completo contra 2004 y el anfitrión (8 y 16 bits por celda, escalera real); π; el perfil predicho desde la demanda |
| `RAIZ-SRT-LIB`, `RAIZ-SRT-BITS`, `PI-RAIZ*`, `DEMANDA-RAIZ` | `EXP-RAIZ-SRT-LIBRERIA.md`: la raíz SRT en la librería (perfil `prefijos+csa+srt+raiz`), `tam·(2L + 100) + E`; raíces de ancho completo contra 2004 y el anfitrión; π; el perfil predicho desde la demanda |
| `DEMANDA`, `DEMANDA-GRANDE` | `EXP-DEMANDA-Y-COSTO.md` §3: los ciclos de π en cada perfil, predichos desde la demanda medida con `2004`, y medidos |
| `ANCHO-EFICIENTE` | `COSTO-DEL-CABLEADO.md` §3.6: las cuatro operaciones a 4096 y 8192 bits, escalera real y completa |
| `CELDA-4` | `EXP-CELDA-DE-4-BITS.md`: la librería no suma con celdas de 4 bits; la suma de `tools/cuatro_bits/` sí, `12·L + 22` |
| `MULTDIV-PRED` | `EXP-ESCALADO-ARITMETICO.md` §1.3: las leyes exactas de mult y div, predichas a 4.096 y 8.192 bits |
| `PI-2008-*`, `FASTSIM-FUZZ` | `EXP-SIMULADOR-RAPIDO.md`: el programa de 2008 a 80, 160 y 320 decimales; la conformidad instrucción por instrucción |
| `PI-*` | `EXP-PI-GAUSS-LEGENDRE.md`, `EXP-ARITMETICA-PREFIJOS.md` §5.3, `EXP-PREFIJOS-ESCALERA-REAL.md` §3; `PI-OTROS*`: `EXP-PI-BORWEIN-CHUDNOVSKY.md` |

## Qué no controla (todavía)

- **Las estimaciones**: Newton, la división binaria de Chudnovsky. Son
  cálculos sobre costos medidos, no mediciones. Los costos que usan sí están controlados.
- **Las particiones por traza** fuera de la suma: la multiplicación local / con cascada de
  `COSTO-DEL-CABLEADO.md` §2 y la suma flotante de `EXP-PREFIJOS-ESCALERA-REAL.md` §4.1.
- **Las escaleras explícitas** (`SALTOS="1 4 16 64 256"`) de `COSTO-DEL-CABLEADO.md` §5.
- **La independencia del compilador** (gcc contra clang): la controla `repro/verify/reproduce.sh`.
- **La raíz a 4096 bits** de `EXP-PI-GAUSS-LEGENDRE.md` §6, que se usa para la estimación.
- **La profundidad de cadena de Kogge–Stone** (`EXP-SUMA-SIN-OR.md` §7). La de la suma de 2004 sí (`FASES`).
- **La tabla de incremento de 2004** (`4·log₂(n) + 6`): es contenido de un documento del autor, no una medición.
- Las cifras **superadas** que los documentos conservan como historia (marcadas "Superado" en cada uno).
