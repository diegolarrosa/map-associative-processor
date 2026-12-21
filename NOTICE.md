# NOTICE

## Authorship

MAP (Procesador Masivo Asociativo Paralelo) and PFSV (Punto Fijo Simulado
Virtual) were designed, implemented, measured and documented by
**Diego Gerardo Larrosa**, Rosario, Argentina.

## Patent application — published, then abandoned

| field | value |
|---|---|
| Application number | **20020104395** — appears in the bulletin as **P020104395** |
| Filed | **15 November 2002**, INPI Argentina |
| **Publication** | **AR037398 A1** |
| Bulletin | **228**, dated **10 November 2004**, page 5 |
| IPC | **G11C 11/00** |
| Applicant / inventor | LARROSA, DIEGO GERARDO |
| Status | *Desistida forzada* — abandoned for failure to complete a procedural step |
| Bulletin PDF | `https://portaltramites.inpi.gob.ar/Uploads/Boletines/p101104_2.pdf` |
| Registry | `portaltramites.inpi.gob.ar/PatenteConsultas/BusquedaParametros` |

### Title

> CIRCUITO DE MEMORIA ASOCIATIVA, PARA REALIZAR OPERACIONES DE ESCRITURA Y DE
> BUSQUEDA DE PORCIONES SELECCIONABLES DE PALABRAS EN PARALELO, Y UN SISTEMA QUE
> LE PERMITE ADAPTARSE A DIFERENTES CONFIGURACIONES DE TAMAÑOS DE PALABRAS Y UN
> SISTEMA PARA QUE LAS OPERACIONES SOLO AFECTEN A UNA PORCION SELECCIONABLE DEL
> CIRCUITO

### Abstract, as published (Spanish, verbatim)

> Circuito de memoria asociativa, para realizar operaciones de escritura y de
> búsqueda de porciones seleccionables de palabras en paralelo, capaz de realizar
> todo tipo de cálculos aritméticos y lógicos en paralelo, con un sistema para el
> acceso aleatorio de las celdas, para realizar operaciones de lectura y
> escritura. El circuito de memoria se compone por un conjunto de celdas
> idénticas de 4 bits de capacidad cada una, en las cuales se efectúan las
> operaciones, se conectan entre sí en forma de cadena en los dos sentidos, desde
> la primer a la última celda. Un sistema de selección por patrón binario permite
> generar señales en todas las palabras del circuito a la vez, y también permite
> generar señales en paralelo dentro de esas palabras, las cuales se componen por
> celdas consecutivas, y son creadas a partir del patrón binario programado,
> pudiendo tomar una gran variedad de tamaños potencia de dos. Un sistema de
> selección por bloques permite asignar a un proceso dado, un arreglo de palabras
> consecutivas, previamente formadas. La operación de búsqueda en paralelo,
> compara selectivamente los datos almacenados en la celda y los datos brindados,
> en celdas de todas las palabras de un bloque a la vez, almacenando el resultado
> de la comparación en la misma celda, que se aplica en dos utilidades: como
> información en el direccionamiento asociativo y de base para la escritura en
> paralelo; esta operación puede continuar una comparación previamente realizada
> en otra celda, por medio de las entradas en cascada. La operación de escritura
> en paralelo es capaz de escribir selectivamente en celdas de todas las palabras
> de un bloque a la vez, basándose en la información almacenada con la operación
> de búsqueda en paralelo; esta operación también puede continuar la escritura
> realizada en otra celda. El direccionamiento asociativo permite interpretar la
> dirección de una celda gracias a su contenido, y se basa en la información
> obtenida con operaciones efectuadas de búsqueda en paralelo.

### The abstract describes what this repository measures

Three phrases in the 2002 abstract map directly onto artefacts in `archive/` and
onto the measurements in `docs/`:

| 2002 abstract | 2004-2008 implementation |
|---|---|
| *celdas idénticas de 4 bits de capacidad cada una* | the cell of Fig. 11; `CANTIDAD_DE_BITS_MAP` |
| *tamaños potencia de dos* | the `SIS_MAP_8_POTENCIA_DE_DOS_n` family in `archive/MAP/pfsv/sis_map2.c`, cascade jumps {1,2,4,8,16} — the configuration without which every arithmetic operation silently returns zero (see `docs/history/PI-VERIFICATION.md` §5) |
| *entradas en cascada* / *se conectan entre sí en forma de cadena en los dos sentidos* | the cascade the arithmetic is built on; the 2004 addition (a conditional sum by doubling) measures `2.5·L² + 4.5·L + 53` instructions |

The powers-of-two structure is not a later optimisation. It is in the 2002
application, and it is what lets a carry cross `n` bits in `log₂ n` steps: the
reason the addition is poly-logarithmic, and the reason parallel-prefix addition
runs on the same instructions (`REPORT.md` §6).

**Why this matters, and what it does not mean.**

The application was **published**. A published application is prior art with an
official number and an official date, citable and verifiable by any third party
— and that does not depend on what happened to it afterwards. In terms of
priority, a published-and-abandoned application counts the same as a granted
one.

No exclusive rights are claimed or held. None could be: the application was
abandoned, and it would in any case have expired twenty years from filing. This
repository is published for **record and priority**, not for protection.

Argentine publications are indexed by Espacenet, Latipat and Google Patents;
`AR037398A1` should resolve in all three.

### Suggested citation

> D. G. Larrosa, "Circuito de memoria asociativa, para realizar operaciones de
> escritura y de búsqueda de porciones seleccionables de palabras en paralelo…",
> Argentine patent application no. 20020104395, filed 15 Nov 2002, published as
> AR037398 A1, Boletín de Patentes no. 228, 10 Nov 2004, p. 5. IPC G11C 11/00.
> INPI Argentina.

The bulletin itself is not reproduced here: the issue lists some ninety other
applications, with their applicants' names and addresses. The author keeps an
unaltered copy of the complete issue (46 pages, SHA-256
`534a58d424acf9ee212871d8969cb72b6c2e4e3ef761ed7d64dbc0800547d94d`); the entry is on
pages 5–6. The authoritative source remains the INPI registry.

## Timeline

| | |
|---|---|
| **15 Nov 2002** | Patent application filed |
| **10 Nov 2004** | Published as AR037398A1 |
| **2004–2008** | Implementation and documentation: simulator, arithmetic library, microcode, application programs (`docs/history/es/ARCHIVE-FECHAS.md`) |
| **2021** | J. Reuben, *Design of In-Memory Parallel-Prefix Adders*, *JLPEA* 11(4):45 (MDPI): maps parallel-prefix addition onto a ReRAM array in O(log n), describing earlier in-memory adders as O(n) in operand width |
| **2026** | Sources recovered and ported without modification; measurements reproduced; parallel-prefix arithmetic implemented on the 2002 instruction set |

The 2004 library already added inside the memory array in O(log² n) instructions,
by conditional sum, on a different kind of array (an associative SRAM-style
processor, not ReRAM logic). Parallel-prefix addition on MAP's instruction set is
2026 work and is presented as such (`REPORT.md` §6, §11).

## Licence

| part | licence |
|---|---|
| `repro/`, `src/`, `bench/`, `tools/` | Apache-2.0 |
| `docs/`, `README.md`, this file | CC BY 4.0 |
| `archive/` | Historical record, preserved unmodified. See `archive/PROCEDENCIA.md` |

Apache-2.0 rather than MIT because it carries an express patent grant, which is
appropriate for a project that originated in a patent application.

## Third-party references

Prior art relevant to this work is set out in `REPORT.md` §11. In brief: the
mask-and-pattern associative processor architecture is canonical and predates
this work (Foster 1976; EP0121763A2, 1984; the Akerib family, NeoMagic Israel →
Mikamonu → GSI Technology). The parallel-prefix algorithm is Kogge–Stone, 1973.
What is dated here is a complete implementation: an associative processor
specified in 2002, a working simulator and a complete arithmetic library inside
the memory array (2004–2008), with a C++ layer on top of it (operator
overloading, comparisons that return masks, and predicated assignment
`v(q, x)`: copy where `q` is 1) — reproduced exactly in 2026, and extended with parallel-prefix arithmetic
on the same instruction set.
