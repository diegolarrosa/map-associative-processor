# MAP — a massively parallel associative processor (2002 / 2004–2008)

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25673545.svg)](https://doi.org/10.5281/zenodo.25673545)

An associative processor in which the bits of each number are spread across many small memory cells, and
every operation is a masked search or a masked write applied to all cells at once. There is no adder and no
ALU: arithmetic is microcode made of those two operations and a cascade between cells at power-of-two
distances.

- **2002**: patent application filed in Argentina, published as **AR037398 A1** (2004), later abandoned.
- **2004–2008**: simulator, arithmetic library (fixed and floating point, square root, power, logarithm),
  microcode and application programs.
- **2026**: recovered, ported to current compilers **without modifying the original files**, and measured.
  A new patent application covers what it takes to build it at large-chip scale: **AR 20260104073**,
  filed in Argentina on December 13, 2026 (patent pending).

Author: Diego Gerardo Larrosa.

**Start with [`REPORT.md`](REPORT.md)**: what the machine is, what was measured, what was learned since,
and what none of it shows. In Spanish: [`es/INFORME.md`](es/INFORME.md).

---

## Against current hardware

| | MAP (simulated, 3 nm) | NVIDIA H100 (measured) |
|---|---:|---:|
| language model (BitNet b1.58 2B), one user: energy per token | **5.7 – 6.9 mJ** | 590 – 660 mJ |
| the same, against the H100's floor (a perfect program) | **5.7 – 6.9 mJ** | 81 – 279 mJ (calculated) |
| the same: tokens per second | **~2,500** | ~380 |
| the same, many users batched: energy per token | **5.7 – 6.9 mJ** | 10 – 34 mJ (the H100's floor) |
| nearest neighbours among 1 M vectors (SIFT1M): latency of one query | **2 µs** | 0.3 ms |
| the same: energy per query, the GPU batching 10,000 | **10.0 – 13.4 µJ** | 197 – 205 µJ |

MAP figures come from the simulator, with energy projected to a 3 nm process (three voltage and capacitance corners,
hence the ranges). **There is no silicon yet, but the machine runs on an FPGA prototype** (a million cells, with results
and cycle counts identical to the simulator; [`docs/RESULTS.md`](docs/RESULTS.md) §5). The H100 figures are whole-GPU
power measured on a rented GPU. Search
latency is scanning the whole million; the energy row uses an index (12 µs per query). Charts, the batch-size sweep and
what each figure does not show: **[`docs/RESULTS.md`](docs/RESULTS.md)**.

The language-model and search experiments are not in this repository: they run in a private lab, and their detail is
available to evaluators under a non-disclosure agreement. What is here reproduces the 2002–2008 machine and its
arithmetic.

**Investor report:** [English](docs/report/INVESTOR-REPORT_en.pdf) · [castellano](docs/report/INFORME-INVERSORES_es.pdf).
**Investors and hardware partners:** contact@associativeprocessor.com

---

## Results in brief: the 2004 machine

| | |
|---|---|
| addition, 2004 library | `2.5·L² + 4.5·L + 53` instructions, `L = log₂(bits)`: exact from 8 to 512 bits (296 at 512); above that, the 10-level cascade wiring adds instructions (360 at 1024, 442 at 2048; [REPORT §5.2](REPORT.md)) |
| cost and data | identical for any operands (constant time by construction) |
| parallel-prefix arithmetic on the same 2002 instructions | addition 1.95×, division 2.26× fewer instructions at 2048 bits; results bit-identical to 2004 |
| π, 2008 program | 74 correct decimals in 28.76 M instructions |
| π, Gauss–Legendre on the same library | 83 correct decimals in 1.34 – 1.58 M (18 – 21.5× fewer, depending on the arithmetic and the cascade wiring; [REPORT §7.1](REPORT.md)); 344 correct when 320 are requested |
| 16-bit cells | same instruction counts, 2.5× more variables per block |

Instruction counts are **counted, not timed**: the simulator increments a counter per executed
instruction. gcc and clang give identical counts.

## Reproduce

Every measured figure in the documents, one command (gcc/g++, iconv, perl, Python 3):

```bash
python3 tools/reproduce/cifras.py                    # 541 figures, about 7 minutes
python3 tools/reproduce/cifras.py --nivel completo   # 646 figures, about an hour
```

The frozen reproduction of the 2004–2008 system alone, with nothing to install:

```bash
docker build -f repro/Dockerfile -t map-ap .
docker run --rm map-ap
```

## Layout

```
REPORT.md            the technical report — start here
es/INFORME.md        the same report, in Spanish
archive/             the 2002–2008 material, UNMODIFIED (original names); see archive/PROCEDENCIA.md
repro/               builds and runs archive/ — frozen
src/                 new arithmetic (parallel-prefix), applied to a copy of the library at build time
bench/               experiments: arithmetic comparisons, π
tools/               measurement tools; reproduce/ re-measures every figure
docs/
  STRUCTURE.md       the two tracks: frozen reproduction, evolving research
  history/           measurements on the original system, raw data, errata
  history/es/        experiment reports (Spanish)
  design/es/         design studies (Spanish)
```

English is the main language. The experiment reports were written in Spanish and are kept in `es/`
folders; `REPORT.md` is the English account of them, not a line-by-line translation.

**`archive/` is never modified.** Every build stages a copy, patches the copy and discards it.
`docs/history/archive-sha256.txt` holds the hash of every file and `docs/history/archive-fechas.tsv` its
original dates, which git does not keep (`docs/history/es/ARCHIVE-FECHAS.md`).

## Licence

| part | licence |
|---|---|
| code: `repro/`, `src/`, `bench/`, `tools/` | Apache-2.0 (`LICENSE`) |
| documentation: `docs/`, `REPORT.md`, `README.md`, `NOTICE.md` | CC BY 4.0 (`LICENSE-DOCS`) |
| `archive/` | historical record, preserved unmodified; see `archive/PROCEDENCIA.md` and `NOTICE.md` |
