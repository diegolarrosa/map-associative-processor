# src — the new core

Research track. Free to change; see `docs/STRUCTURE.md`.

Planned layers (see `docs/design/`):

| layer | what | language |
|---|---|---|
| L1 | thin C shim over the working `MAP_S_*` functions, bypassing the 2008 C++ wrapper. Encapsulates the hardware configuration choice — the trap that silently returns zero when it is wrong | C |
| L2 | modern host layer: value semantics, explicit lifetimes, mandatory configuration object, no global state, and every operation records its cost by category | C# |

`repro/bench/` stays in minimal C++ so the reproduction image remains
dependency-light. Two audiences, two toolchains: whoever verifies runs
`docker run`; whoever researches uses the host layer.

## Status

**L1: `l1/mapk_suma.c`.** Prefix (Kogge–Stone) addition and subtraction, carried
as two monotone marks G/K so the operands stay intact and three write columns
suffice, exactly like the 2004 routines. `l1/build.sh` builds the 2004 library
with these routed in (on the temporary copy; `archive/` is untouched, see
`l1/patch.py`): `MAP_S_suma_n`, `MAP_S_resta_n` (a + not b + 1 in one pass), the
full-width additions of the multiplication and the double-length additions of the
division and of the square root. At 512 bits: add 1.61x, sub 1.81x, mult 1.34x, div 1.89x; at 2048 bits
1.95x, 2.15x, 1.54x, 2.26x. Used from 64 bits up. Verified by `bench/compara_ks.sh`
against the 2004 library: 1,096 operations, identical results, 8 and 16 bits per
cell; pi gives the same digits and, with the 13-jump ladder, runs 1.54x faster at
40 decimals (28.6M -> 18.5M cycles). The square root's comparison is left as in
2004: it is already logarithmic and a prefix version would be slower. Details:
`docs/history/es/EXP-ARITMETICA-PREFIJOS.md`.

Since `docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md`, the prefix addition also
runs past the maximum jump (it repeats the last available level, up to 4
missing levels), so it applies with the real 10-jump ladder: at 1024 bits add
1.64x, sub 1.82x, mult 1.37x, div 1.64x, sqrt 1.41x; pi at 40 decimals 28.8M ->
19.5M cycles. The floating-point mantissa addition is routed too: float div up to
1.58x, mult 1.13x, add and sub within 6% (their cost is alignment and
normalization, already logarithmic). `bench/compara_flot.sh` checks it: 0
differences in 192 operations.

`l1/mapk_division.c` adds a **short division**: when the program declares that
the divisor is an integer of at most `d` bits (`MAPK_divisor_corto_bits = d`), the
fixed-point division runs as a long division with the remainder in a fixed
window of `W` cells, `15·log2 W + 51` instructions per quotient bit. 3.78x to 7.65x
fewer than the 2004 division from 256 to 2048 bits, quotients identical digit for
digit, signed. Without the declaration, the 2004 division runs unchanged.
`bench/compara_division_corta.sh` checks it; details in
`docs/history/es/EXP-DIVISION-CORTA.md`.

`l1/mapk_mult.c` replaces the **multiplication loop** with carry-save
accumulation: one 3:2 adder per multiplier bit and a single prefix addition at
the end, keeping the 2004 sign handling and data format. `n·L + 31n + 22L + 123`
instructions, exact; 2.73x over 2004 at 512 bits and 3.32x at 2048 (2.04x and
2.15x over the prefix version). (Until 1 December 2026 it was `n·L + 26n + 22L + 123`:
the parity shift was one `op3` over the whole word, which chains once cascades are
symmetric; it is now split into even and odd cells, see `tools/simetrica/`.); with the real ladder up to 512 bits. It is the
`prefijos+csa` profile (`PERFIL=prefijos+csa`, see `l1/perfil.sh` and
`docs/history/es/PERFILES.md`), the **current** one for the reports since 9 November
2026. Without `PERFIL` the scripts build `prefijos`, so every figure measured with
that profile stays as cited. `bench/compara_mult.sh` checks it with
full-width operands written straight into the cells: 216 products identical to
2004 and to the host. Details in `docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md`.

Nothing here may be used for a published number until `tools/conformance/`
passes. `bench/compara_ks.sh` is the first comparison of that kind (results,
not cycles: the new addition is meant to be faster).
