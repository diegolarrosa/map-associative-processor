# Conformance

The 2004 core in `archive/` is the **oracle** for every new implementation.

Any new core, in particular the fast simulator `tools/fastsim/`, must reproduce `clock_1` **exactly**, cycle
for cycle. A fast simulator that produces different counts is a different machine, not a faster version of
the same one.

## What is checked

Two complementary checks, both implemented:

**1. Every figure, through both simulators** (`compara.py`). `tools/reproduce/cifras.py` saves the raw
output of every run (stdout, stderr, exit code) under `.reproduce/salidas/`; with `--simulador rapido` it
builds the same programs with `tools/fastsim/` and saves them under `.reproduce/rapido/salidas/`.
`compara.py` compares the two sets byte for byte.

```bash
python3 tools/reproduce/cifras.py
python3 tools/reproduce/cifras.py --simulador rapido
python3 tools/conformance/compara.py          # exits 1 if any output differs or is missing
```

The raw output includes results, π digits, and `clock_1` / `clock_2` wherever the program prints them.

**2. Instruction by instruction, at random** (`fuzz.cpp`). `tools/fastsim/patch.sh` keeps the six original
cell functions in the same binary (suffix `_original`, with their own memory). `fuzz.cpp` loads the same
data into both memories, runs the same random instruction on both, and after **every** instruction compares
every cell (data and `q`), the return value, the increment of `clock_1` / `clock_2`, and the associative
output `sa` / `sb`. It randomises opcode (all eight), ladder jump, data, column mask and pattern (free and
fixed bits, single cell, whole block, out of block, negative), and reallocates blocks of 16 shapes every
20 000 instructions so that the same memory comes back with another word length.

```bash
NSALTOS=13 bash tools/fastsim/build.sh tools/conformance/fuzz.cpp /tmp/fuzz
/tmp/fuzz 1000000 1                           # instructions, seed; exits 1 at the first difference
```

It was checked against four faults injected on purpose into copies of `fastsim.c`; it catches all four.
A third argument `grande` switches to blocks of 4 096 to 16 384 cells (words of 64 to 16 384), three at a
time; the same four faults are caught there too.

## Results

`docs/history/es/EXP-SIMULADOR-RAPIDO.md` §2: the complete level (615 figures, 150 raw outputs,
186 455 bytes) identical through both simulators, and 23 million random instructions, on blocks of up to
16 384 cells, with no difference. `cifras.py` carries the fuzz as group `FASTSIM-FUZZ`.

## Workloads to keep in the suite

- addition, widths 8 … 2048: expected `2.5·L² + 4.5·L + 53`, L = log₂(bits)
- π by nested radicals, 10 / 20 / 40 decimals: 18 / 37 / 74 correct decimals and `clock_1` =
  1338434 / 6187140 / 28756021 (see the erratum in `docs/history/PI-VERIFICATION.md`)
- the increment law: expected `4·log₂(n) + 6`

## Not covered

Programs that write cells directly (`map_g.p[...]`) bypass the access functions; `tools/kogge_stone/ks_suma.cpp`
and `tools/short_division/div_corta.cpp` always run on the original. Counters `clock_3`, `clock_4` (block reads and
writes), `clock_7` and `clock_8` (allocation and release) are kept by library code the fast simulator does not
replace. The variants `f2_MAP` and `s2_MAP` are not replaced either; the library does not call them.
