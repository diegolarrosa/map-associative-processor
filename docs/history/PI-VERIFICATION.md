# π on MAP — reproduction and verification

**Profile:** `2004` (`docs/history/es/PERFILES.md`)

**The 2008 program runs on 2026 hardware and produces verified digits of π.**
This is the acceptance test for the whole system: reaching correct digits
requires addition, subtraction, multiplication, division, square root, fixed
point, and binary-to-decimal conversion to all work, chained, at high precision.

Original program: `archive/sis_con_obj/Proyectos/Cálculo del Pi/main_calcula_el_pi.cpp`,
dated 22 September 2008. Author: Diego Gerardo Larrosa.

---

## 1. Reproduce it

```
./tools/build.sh bench/pi.cpp pi
./pi 40 > digits.txt
./tools/verify_pi.py digits.txt
```

## 2. Results

| decimals requested | tamVar | roots | digits emitted | **digits correct** | cycles (`clock_1`) |
|---:|---:|---:|---:|---:|---:|
| 10 | 128 | 32 | 20 | **18** | 1 379 544 |
| 20 | 256 | 64 | 39 | **37** | 6 268 894 |
| 40 | 512 | 128 | 78 | **75** | 28 756 021 |

Variable width snaps to powers of two, so requesting 30 decimals gives the same
result as 20, and 50 the same as 40.

Verified against `mpmath`. At 40 decimals the output diverges at digit 76:

    reference  ...23078164062862089986
    MAP        ...230781640628582

## 3. The output overshoots by two to three digits — and that is a known defect

The program consistently emits two or three more digits than are correct. This
is not a surprise and not a new discovery: the author documented it himself in
2008, in `archive/PFSV/Pruebas/Precision/de que se trata.txt`:

> Some operations do not produce the digits they should, so they have to be
> fixed. For example: multiplication; square root; and square root as it
> approaches one, which causes problems in several operations such as power and
> logarithm since they need an accumulated root. Fixing this requires writing
> new functions.

The reproduction confirms the diagnosis and, for the first time, makes it
**measurable**: the loss is now a number that can be tracked against any
proposed fix. This is objective A9.

## 4. Cost — read this before quoting the cycle counts

**π by nested radicals is a worst case for the machine, not a benchmark of it.**

The formula yields roughly one bit of π per square root, so the requested
precision sets the number of roots directly — 128 roots at `tamVar = 512`. At
28.8 M cycles that is about **226 000 cycles per 512-bit square root**, and the
square roots are essentially the entire cost.

For contrast, on the same machine and the same configuration:

| operation | width | cycles |
|---|---:|---:|
| addition | 512 bits | **296** |
| addition | 32 bits | 138 |
| square root | 512 bits | ~226 000 |

The large numbers come from the algorithm's convergence, not from the adder.
Total cycles scale as roughly `tamVar^2.2` for the whole π computation, which
is consistent with multiplication and square root dominating — the open
question tracked as objective A10.

---

## 5. What made it work: the hardware configuration

This is the finding that unblocked everything, and it is worth stating plainly
because it cost a full debugging session and would cost the next person the
same.

`archive/MAP/cmap.h` describes itself as *"configuración básica, es la
configuración por defecto"* and declares:

```c
#define CANTIDAD_DE_SALTOS_MAP   1     // one cascade jump
#define CANTIDAD_DE_BITS_MAP     4     // (default)
```

Built against it, the system **compiles, links, initialises, stores and reads
values correctly, executes instructions, and counts cycles** — and every
arithmetic operation silently returns zero. A 32-bit addition consumed a
constant 616 cycles and produced nothing. With a single cascade jump the carry
cannot propagate through the prefix tree, so the machine performs a great deal
of correct work that never reaches a result.

The failure mode is worth naming because it is maximally misleading: nothing
crashes, nothing warns, the cycle counters look plausible, and the answer is
zero.

The real configuration is `archive/MAP/conf/cmap.h`: **8 bits per cell, cascade
jumps in powers of two**. It corresponds to the system family tabulated in
`archive/MAP/pfsv/sis_map2.c`:

```
{"SIS_MAP_8_POTENCIA_DE_DOS_5",  6, 8, 5, 0, {1,2,4,8,16}},
 name                            |  |  |     |
 instruction parameters ---------+  |  |     |
 bits per cell ---------------------+  |     |
 number of cascade jumps --------------+     |
 the jumps themselves ------------------------+
```

That is exactly what the microcode programs declare in their headers, e.g.
`NOMBRE_DE_SISTEMA_MAP SIS_MAP_8_POTENCIA_DE_DOS_5`.

**The trap:** both configuration files use the include guard `__CMAP__`.
Whichever is seen first wins, and the basic one usually wins. `tools/build.sh`
therefore derives a copy of the real configuration with a distinct guard, at
build time, so it always takes effect — and so that the archive keeps a single
source of truth and is never edited.

---

## 6. Everything else the port needed

All mechanical, all handled in `tools/build.sh`, none of it touching the
archive:

| # | issue |
|---|---|
| 1 | CP1252 → UTF-8 re-encoding |
| 2 | Case-insensitive include paths (`map/ap` vs `map/Ap`, `MAP\` vs `map/`) |
| 3 | `DLLIMPORT` — `__declspec(dllimport)`, Windows only |
| 4 | `typedef struct MAP;` — not valid C++ |
| 5 | `spampa.h` has no include guard |
| 6 | `map_g` is a tentative definition in a header; gcc ≥ 10 defaults to `-fno-common` |
| 7 | Unity build: `map_s.c` does not include `mapsfad.c` or `laux/f_mvcpp.c`, both needed |
| 8 | Stray CP1252 bytes inside comments, rejected by gcc as identifiers |

### Symbols missing from `MAP.zip`

| symbol | resolution |
|---|---|
| `_F_MAP`, `__F_MAP`, `_S_MAP` | Declared in `map2.c`, defined only in the PFSV development programs, where they are the plain call **plus debug tracing**. Without tracing they are direct aliases — and each is one `clock_1` tick, so **cycle counts are unaffected**. |
| `pow2` | Called in `mapflot.c` with **no declaration anywhere**, so C89 implicitly typed it `int` — silently wrong on any floating-point path. It is 2^x. |

These are seams where the archive was split between the two source trees, not
defects in the design.

### Incidental finding

The trigonometric functions are empty stubs in `mapsfap.c`:
`int MAP_S_cos_n(...){}`, and the same for `sin`, `tan`, `acos`, `asin`, `atan`.
This confirms the empty *Trigonométricas* row in
`archive/PFSV/Descomposición de Operaciones.doc` — declared, never written.
Power and logarithm, by contrast, are fully implemented.

---

## 7. Provenance

Nothing in `archive/` is modified. `tools/build.sh` stages a temporary copy,
patches the copy, compiles, and discards it. `git diff archive/` must always
come back empty. The only permanent artefacts of this port are the build
script, the instrumented benchmark in `bench/`, the verifier in `tools/`, and
this document.

---

## Erratum (22 October 2026)

**The "digits correct" column of §2 mixes two counts.** `repro/verify/verify_pi.py`
counts digits *including* the leading 3. At 40 decimals the table gives its count
(75 digits = 74 decimals, and "diverges at digit 76" is right). At 10 and 20 decimals
it gives decimals (18 and 37), where the verifier prints 19 and 38. In one unit:

| decimals requested | digits correct, with the 3 (`verify_pi.py`) | decimals correct |
|---:|---:|---:|
| 10 | 19 | 18 |
| 20 | 38 | 37 |
| 40 | 75 | 74 |

The digits and the cycle counts are unchanged; only the label was inconsistent. The
"digits emitted" column has the same mix (20 / 39 are decimals, 78 includes the 3).

**Paths.** §1 and §7 refer to the layout before the split into tracks:
`tools/build.sh` is now `repro/build.sh`, `bench/pi.cpp` is `repro/bench/pi.cpp`, and
`tools/verify_pi.py` is `repro/verify/verify_pi.py`.

**Cycle counts at 10 and 20 decimals.** `repro/build.sh` with the unmodified
`repro/bench/pi.cpp` gives today:

| decimals requested | `clock_1` in §2 | `clock_1` measured, 22 October 2026 |
|---:|---:|---:|
| 10 | 1 379 544 | **1 338 434** |
| 20 | 6 268 894 | **6 187 140** |
| 40 | 28 756 021 | 28 756 021 |

Nothing in `repro/` has changed since the first commit, and no ladder length
reproduces the two figures of §2 (9 to 13 levels give 1 338 434 at 10 decimals;
7 and 8 give 1 402 710 and 1 351 106). They entered with the first commit and
most likely come from an earlier state of the port, like the "28.9 M" in the
header comment of `pi.cpp`. The 40-decimal figure, which is the one cited, and
all the digits are unaffected.

Every figure of this document is now checked by `tools/reproduce/cifras.py`
(group `REPRO-PI`), counted in decimals and with the cycle counts measured above.

## Erratum (8 November 2026)

**Path.** §3 cites `archive/PFSV/Pruebas/Precision/de que se trata.txt`. The file is
`archive/sis_con_obj/Pruebas/Precision/de que se trata.txt`.

**What the 2008 note names.** §3 reads the two or three extra digits as the defect the
author documented, which names multiplication and square root. Measured since
(`docs/history/es/EXP-PRECISION-2008.md`): multiplication, division and square root,
also near one, are correct to within one unit in the last bit at 64 to 512 bits. The
losses the note anticipates are real in power and logarithm, which chain hundreds of
successive roots. The extra digits of §2 are not a defect of any single operation.
