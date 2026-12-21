# MAP: an associative processor from 2002, reproduced and measured

**Technical report** · Diego Gerardo Larrosa · October 2026 · Spanish version: `es/INFORME.md`

MAP (*Procesador Masivo Asociativo Paralelo*) is an associative processor in which the bits of each number
are spread across many small memory cells and every operation is a masked search followed by a masked
write, applied to all cells at once. It was filed as an Argentine patent application in 2002 (published as
AR037398 A1, 2004, later abandoned) and implemented between 2004 and 2008 as a simulator, a microcode
library and application programs. That material was recovered in 2026, ported to current compilers
without modifying it, and measured.

This report is for someone who wants to evaluate the machine technically. It says what the machine is,
what was measured on the original code, what was learned since about what the same hardware can do, and
what none of this shows. Every measured figure in it is re-measured by one command (§9); estimates are
marked as such.

**Updated on 1 December 2026: symmetric cascades.** According to the author, the cell's cascades are
symmetric; the 2004 simulator walks them in one direction only, so the operations that read the cell above do
not chain in it. The carry-save multiplication and the SRT division and square root of the current profile
relied on that asymmetry and were corrected: they give the same results bit for bit under both semantics, with
7 % to 14 % more instructions. The figures in this report are the new ones. Some comparisons in parentheses with
earlier profiles are still those of 9 November 2026 (`tools/simetrica/RESULTADO.md` and the erratum of each
experiment).

---

## Contents

1. [Summary](#1-summary)
2. [The machine](#2-the-machine)
3. [The record: what was recovered, and how it is dated](#3-the-record)
4. [Reproducing the 2004–2008 system](#4-reproducing-the-20042008-system)
5. [What the original arithmetic costs](#5-what-the-original-arithmetic-costs)
6. [Parallel-prefix arithmetic on the 2002 hardware](#6-parallel-prefix-arithmetic-on-the-2002-hardware)
7. [π as an end-to-end test](#7-π-as-an-end-to-end-test)
8. [Wider cells, floating point, wiring, short division](#8-wider-cells-floating-point-wiring-short-division)
9. [Reproducing every figure](#9-reproducing-every-figure)
10. [What this does not show](#10-what-this-does-not-show)
11. [Prior art and what is claimed here](#11-prior-art-and-what-is-claimed-here)
12. [Where the details are](#12-where-the-details-are)

---

## 1. Summary

- **The original code runs, unmodified, on current compilers.** The port changes nothing in the archive:
  it stages a copy, patches the copy and compiles it. gcc and clang produce identical outputs, including
  every cycle count.
- **Cycle counts are counted, not timed.** The simulator increments a counter once per executed
  instruction. No compiler, flag or machine can change them.
- **Addition costs `2.5·L² + 4.5·L + 53` instructions** for `L = log₂(width)`, with zero residual from 8 to
  512 bits: 296 instructions for a 512-bit addition. Where the law breaks, at 1024 bits and above, the
  break is caused by the configured wiring ladder, and is predicted to the cycle (§5.2).
- **Costs do not depend on the data.** `0×0`, `7×5` and `65535×65535` take exactly the same number of
  instructions. The machine is constant-time by construction.
- **The same 2002 instruction set supports Kogge–Stone parallel-prefix addition** in `12·L + 24`
  instructions inside the library. Every operation built on addition gets faster, and the results are
  bit-identical to the 2004 library in every case tested. Multiplication goes further, with carry-save
  accumulation and a single prefix addition at the end; division and square root, with a carry-save remainder
  (SRT), without any carry-propagating addition per bit. At 2048 bits: addition 1.95×, subtraction 2.15×,
  multiplication 3.32×, division 4.36×, square root 4.63×. No hardware was added.
- **π, as an acceptance test:** the 2008 program (nested radicals) gives 74 correct decimals in
  28.76 M instructions. The same library running Gauss–Legendre gives 83 in 1.34 M instructions,
  **21.5× fewer**. At 320 requested decimals it gives 344 correct decimals in 7.59 M instructions.
- **Sixteen-bit cells cost the same cycles and hold 2.5× more variables per block.**
- **Dividing by a short integer costs 3.8 to 7.7 times fewer instructions** than the 2004 division, with
  identical results (§8.4); with it, Chudnovsky's series beats Gauss–Legendre at ~40 decimals.
- **A second simulator, on bit vectors, gives exactly the same counts** as the 2004 one and runs 8 to 37
  times faster (§9.1). With it the 2008 program was measured at 320 decimals for the first time: 2 708 M
  instructions and 614 correct decimals, where it had only been estimated.

## 2. The machine

### 2.1 Cells, words, blocks

The array is a chain of identical cells. In the 2002 application a cell holds 4 bits; the 2004–2008
implementation uses 8 bits per cell, and 16 also works (§8.1). Each cell also has one result latch, `q`.
The 2004 library refuses arithmetic on cells narrower than 8 bits, by an explicit check; with the 2002
instructions and two cells per bit, an `n`-bit addition on 4-bit cells works and costs `12·L + 22`
instructions (`docs/history/es/EXP-CELDA-DE-4-BITS.md`).

A **number does not live in one cell.** Bit `i` of a variable is held in one column (one bit position) of
the cell assigned to bit `i`. A 512-bit variable therefore occupies one column across 512 cells
(1024, at the library's spacing of two cells per bit), and an 8-bit cell can hold eight such variables side
by side. Every arithmetic operation works on all bit positions of all words at once.

Cells are grouped into **words** of power-of-two size and words into **blocks**. A block is the unit a
process is given; operations never cross its boundary.

### 2.2 Three operations

Every instruction applies one of three operations to every cell selected by a pattern:

| operation | effect |
|---|---|
| **search** | compare selected columns of the cell with a given bit pattern; store the result in `q` |
| **write** | write a given bit pattern into selected columns of every cell **where `q = 1`** |
| **search with cascade** | as search, but the result also requires that `q` was 1 in the cell at distance `s` (down or up the chain) |

**Cells are selected by pattern, not decoded by address.** A cell takes part if its index matches a
masked pattern. The same mechanism selects "bit `k` of every word" or "every cell of this block" in one
instruction.

**The cascade distance `s` comes from a ladder of powers of two**, `1, 2, 4, … , 2^(J−1)` cells. This
ladder is physical wiring: level `j` connects each cell to the one `2^j` cells away. The configuration
recovered from the archive has 10 levels, up to 512 cells.

That is the whole machine: no adder, no ALU, no carry chain. Arithmetic is a sequence of these instructions,
written as microcode in a C library.

### 2.3 One instruction is one step

A counted instruction could, in principle, hide a long chain inside one cycle: a cascade that reads a
neighbour that the same instruction has just changed. That was checked. The simulator was instrumented to
measure the **chain depth** of every executed instruction. In the 2004 addition and in the standalone
Kogge–Stone addition of §6.1 it is **1 in every instruction**, at every width traced. Each instruction
reads only values that existed before it started, so counting instructions is a fair proxy for hardware
steps. Multiplication and division were not traced this way; they are built from additions, shifts and
comparisons.

### 2.4 Two consequences that run through everything

- **The cost of an operation depends on the width of the numbers, not on how many there are.** A block of
  any size does one addition in the same number of instructions.
- **Write is conditional, and that is an OR.** Writing a 1 only where `q = 1` leaves every other cell
  untouched: it computes `x := x OR q` in one instruction. This turned out to be what parallel-prefix
  arithmetic needs (§6).

## 3. The record

### 3.1 What was recovered

Three directory trees were recovered in 2026 from an external disk, as they were kept in their working
folders. They are preserved in `archive/` and **never modified**:

| tree | content | files |
|---|---|---:|
| `MAP/` | the simulator and the arithmetic library, C/C++, ~74 000 lines | 77 |
| `PFSV/` | the C library, 247 microcode programs, 39 design documents, ~182 000 lines | 608 |
| `sis_con_obj/` | application programs (including π), prototype hardware specifications | 49 |

Build products were removed before archiving (13 were missed and are kept as found). Nothing else was
removed, renamed, re-encoded or corrected. `archive/PROCEDENCIA.md` declares exactly what was done.

### 3.2 How it is dated

Git keeps content, not file dates. The dates are therefore kept as data: a per-file manifest taken from
the ZIP files in which the trees were first compressed, bound to the content by SHA-256. All 734 files are
present with identical content. The last-modified dates run from 2004 to 2009.

Three independent records agree:

1. **File system dates**, as stored in the ZIPs (NTFS timestamps, UTC).
2. **Dates stored inside the documents.** 39 of the 41 Office documents carry their own creation and
   last-saved dates, 37 of them from 2004. They match the file system dates to within 0–6 hours, which
   is consistent with time zone and clock settings.
3. **Dates written by hand in code headers.** 41 files carry a `Fecha: dd-mm-yyyy` header line. None is
   later than its file's last modification; the median gap is 211 days.

A file date can be edited; three independent records agreeing is much harder to fabricate. **The date of
the design itself is the patent application: filed 15 November 2002, published as AR037398 A1 on
10 November 2004**, with an official number in a public bulletin.

## 4. Reproducing the 2004–2008 system

### 4.1 The port

The port needed eight mechanical fixes: character encoding, case-insensitive include paths, a Windows-only
`DLLIMPORT`, a C++-invalid `typedef`, a missing include guard, a tentative definition rejected by
gcc ≥ 10, two files the unity build had to include, and stray bytes in comments. All are applied to a
temporary copy at build time.

There was also **one substantive discovery: the hardware configuration.** The file that calls itself the
default configuration declares a single cascade level. Built against it, the system compiles, runs,
stores and reads values and counts cycles plausibly, and **every arithmetic operation returns zero**,
because a carry cannot travel without the ladder. The configuration the microcode was written for, named
in every microcode header, has 8 bits per cell and the power-of-two ladder. Both configuration files use
the same include guard, so whichever is seen first wins. The build derives the real one with its own guard.
Nothing crashes and nothing warns: the configuration has to be right or the answers are silently zero.

### 4.2 Addition: an exact law

Fixed-point addition, result checked at every width:

| bits | 8 | 16 | 32 | 64 | 128 | 256 | 512 |
|---|---:|---:|---:|---:|---:|---:|---:|
| instructions | 89 | 111 | 138 | 170 | 207 | 249 | 296 |

Each doubling of the width costs exactly 5 instructions more than the previous one: 22, 27, 32, 37, 42, 47.
That integrates to **`2.5·L² + 4.5·L + 53`**, an identity at all seven points, not a fit. Of the 53, 52 are
the C++ wrapper of 2008; the microcode core is `2.5·L² + 4.5·L + 1`.

The algorithm is a **conditional sum by doubling**. Each level of the doubling recomputes a prefix-AND over
its upper half and broadcasts the carry; traced instruction by instruction, those two account for the
whole quadratic term (4/5 and 1/5). The `log²` is therefore a property of this algorithm, not of the
machine (§6).

Subtraction has its own exact law, `2.5·L² + 8.5·L + 65`, with zero residual at nine points. The author's
2004 design documents already tabulate a cascaded increment at `4·log₂(n) + 6` instructions, up to 65 536
cells.

### 4.3 π: the acceptance test

π by nested radicals is the 2008 application program. It is a hard test because it chains addition,
subtraction, multiplication, division, square root, fixed point and binary-to-decimal conversion, and a
single error anywhere destroys the digits.

| decimals requested | instructions | correct decimals |
|---:|---:|---:|
| 10 | 1 338 434 | 18 |
| 20 | 6 187 140 | 37 |
| 40 | 28 756 021 | 74 |

The program prints two or three more digits than are correct. In 2008 the author noted that some
operations lose digits (`archive/sis_con_obj/Pruebas/Precision/`), naming multiplication and square root.
Measured in 2026 (§8.5), multiplication, division and square root are correct to the last bit; the losses
the note anticipates are in power and logarithm.

## 5. What the original arithmetic costs

### 5.1 The four operations

Measured with the 2004 library on a ladder long enough not to limit anything (13 levels):

| bits | 8 | 64 | 512 | 2048 |
|---|---:|---:|---:|---:|
| addition | 89 | 170 | 296 | 405 |
| subtraction | 113 | 206 | 344 | 461 |
| multiplication | 521 | 4 993 | 56 735 | 286 387 |
| division | 1 439 | 23 001 | 329 987 | 1 814 815 |
| square root | 1 215 | 16 995 | 221 295 | 1 165 431 |

**Multiplication is `Θ(n·log² n)`**: the width enters linearly. At 64 bits a multiplication costs 29
additions; at 2048 bits, 707. Like addition, multiplication and division have exact laws, counted line by
line in the microcode, with zero residual at nine widths:

```
multiplication = 5/8·n·L² + 17/8·n·L + 163/4·n + 10·L + 69
division       = 5·n·L²   + 21·n·L   + 50·n    + 14·L + 133          n = bits, L = log₂ n
```

Written before running, they predicted 640 189 and 4 186 413 instructions at 4096 bits and 1 425 607 and
9 568 571 at 8192; all four were measured exactly. The `log²` comes entirely from the carry increment and
broadcast of the conditional-sum addition they call. Multiplication and division also need **twice the wiring reach** of
addition, `2n` cells instead of `n`, because the product has `2n` bits. That was predicted, then measured.

### 5.2 The 1024-bit break is the wiring ladder

With the recovered 10-level ladder, addition follows its law up to 512 bits and then grows faster
(360 at 1024, 442 at 2048 instead of 348 and 405). The cause is in the library: a cascade longer than the
longest wire is decomposed greedily into the longest wires available. Past the top of the ladder that
serializes the work, and the number of instructions pinned at the longest wire doubles with each missing
level.

This was tested as a prediction. **Truncating the ladder moves the break to exactly `2 × (longest wire)`,
on all seven ladders tried**, and the extra cost is `16·(2ᵏ − 1) − 1.5·k² − 2.5·k` instructions for `k`
missing levels, with zero residual on 78 points. Written down before running, it predicted 558, 740 and
1052 instructions at 4096, 8192 and 16 384 bits, and the measurements matched to the cycle.

It holds for any ladder, not only truncated ones (`EXP-ANOMALIA-1024.md` §7.3). The sum asks for a fixed set
of traversals and three full-width shifts, counted and the same on every ladder; the ladder only decides what
serving them costs. Written that way, the closed form predicted 120 of 120 points on twelve ladders. Some of
them have no powers of two, and those cost 55 times more, because the library's shift only uses powers of
two. The real ladder is exact up to 512 bits and efficient up to 2048 (at most +9 %); at 4096 bits it costs
18-20 % more than the full one (`COSTO-DEL-CABLEADO.md` §3.6).

So the cost is **a function of the wiring that is built**, which is the engineering question: how much
long wiring to pay for, and what not building it costs (§8.3).

## 6. Parallel-prefix arithmetic on the 2002 hardware

### 6.1 Kogge–Stone with the original instructions

Kogge–Stone (1973) adds in `log₂ n` levels. Each bit keeps two flags for the range below it, *generate*
and *propagate*, and level `k` combines each bit with the bit `2^k` below. That is exactly one cascade
distance of the ladder per level. What it needs from the cell is an OR (`G := G OR (P AND G[i − 2^k])`),
and the conditional write is that OR (§2.4).

A standalone implementation with nothing but the three 2002 operations costs **`14·L + 18`
instructions**, with zero residual, verified against host arithmetic at nine widths from 8 to 2048 bits,
and chain depth 1.

### 6.2 Inside the library: G/K, operands untouched

To replace the library's addition, a routine must leave its operands intact and use only the three columns
the 2004 routines use (the result and two scratch). The version in `src/l1/` keeps two **monotone** marks
instead of G and P: *generate* and *kill*, with *propagate* meaning neither. A wider range than necessary
still gives the right G and K, because the nearest decisive bit is the same. Each level can therefore read
its already-updated neighbour, and no extra column is needed. Cost: **addition `12·L + 24`, subtraction
`12·L + 30`** (the negation and the `+1` enter for free through G, K and the initial carry).

It is routed into the library on the build copy: addition, subtraction, the full-width additions of
multiplication, and the double-length additions of division and square root (profile `prefijos`, §9).

**Multiplication admits much more than that.** The 2004 routine resolves carries with a full addition every
4 bits of the multiplier, and that is where its `n·L²` comes from. Routing those additions through prefixes
gives only 1.34× at 512 bits. A carry-save kernel written with the same instructions keeps the carries at
every step and adds once at the end: `n·L + 24n + 14L + 32` instructions, exact from 4 to 2048 bits, 3.33×
over the 2004 routine at 512 bits. Integrated into the library, with the 2004 sign handling and format, it
costs **`n·L + 31n + 22L + 123`** and replaces the multiplication loop (profile `prefijos+csa`, the current one).
216 full-width products are identical to the 2004 ones (`EXP-MULTIPLICACION-CARRY-SAVE.md`).

**So do division and square root**, with a carry-save remainder (radix-2 SRT). The 2004 routines do one
carry-propagating addition per result bit, to learn the sign of the remainder. SRT picks each digit in
`{−1, 0, 1}` from 4 high bits of both halves of the remainder and propagates once, at the end (§8.4). In the
library they cost **`(2·tam − 1)·(2L + 79)`** and **`tam·(2L + 100)`**, plus what comes before and after the loop
(normalizing, the sign, the binary point). That is 101 214 and 61 719 instructions at 512 bits. They use only the
auxiliary columns the operation format reserves (profiles `prefijos+csa+srt` and `prefijos+csa+srt+raiz`;
`EXP-DIVISION-SRT-LIBRERIA.md`, `EXP-RAIZ-SRT-LIBRERIA.md`, in Spanish).

Current profile (`prefijos+csa+srt+raiz`) against the 2004 library:

| bits | 64 | 128 | 256 | 512 | 1024 | 2048 |
|---|---:|---:|---:|---:|---:|---:|
| addition | 1.15× | 1.29× | 1.45× | **1.61×** | 1.78× | **1.95×** |
| subtraction | 1.34× | 1.49× | 1.65× | **1.81×** | 1.98× | **2.15×** |
| multiplication (carry-save) | 1.90× | 2.17× | 2.45× | **2.73×** | 3.02× | **3.32×** |
| division (SRT) | 1.78× | 2.24× | 2.74× | **3.26×** | 3.80× | **4.36×** |
| square root (SRT) | 2.13× | 2.60× | 3.08× | **3.59×** | 4.10× | **4.63×** |

(13-level ladder. The prefix additions are used from 64 bits up; below that the 2004 ones are as fast or
faster. With the prefix additions alone, multiplication was 1.08× to 1.54×, division 1.35× to 2.26× and square
root 1.22× to 1.77×.) **No result differs** from the 2004 library or from the host, in 1 096 operations, 104
square roots, 348 products, 324 quotients and 324 square roots at full width, with 8 and 16 bits per cell.

### 6.3 With the real ladder

With the recovered 10-level ladder, operations of 1024 bits and more need a cascade distance the ladder
does not have. The prefix routine then **repeats its top level**: each repetition extends the range by half
the longest wire, and overlapping ranges are still correct, for the same reason as above. That is the same
serialization the 2004 addition suffers, at 12 instructions per step:

| 1024 bits, real ladder | 2004 | prefix | |
|---|---:|---:|---:|
| addition | 360 | 220 | 1.64× |
| subtraction | 412 | 226 | 1.82× |
| multiplication | 131 774 | 95 934 | 1.37× |
| division | 788 806 | 481 606 | 1.64× |
| square root | 525 441 | 371 841 | 1.41× |

It still wins with up to 4 missing levels (8192 bits: 724 against 740) and loses with 5 (16 384: 1300
against 1052), so beyond 4 missing levels the library falls back to the 2004 routine. The carry-save
multiplication needs every level of its broadcast: with the real ladder it applies up to 512 bits (21 316
against 57 250, 2.69×) and at 1024 bits the prefix multiplication of the table runs. SRT division and
square root, which broadcast over a double-length register, apply up to 256 bits; from 512 the prefix ones run.

## 7. π as an end-to-end test

### 7.1 Same machine, another algorithm

The 2008 program does one square root per 4 bits of width: 128 square roots at 40 decimals. Gauss–Legendre
doubles the correct digits at every iteration: at 40 decimals it needs 6 square roots, 11
multiplications and one division. It was written against the same library, with the same variables,
widths and decimal output. The 2008 program is kept frozen next to it.

Real ladder, 40 decimals:

| | 2004 arithmetic | current arithmetic | correct decimals |
|---|---:|---:|---:|
| nested radicals (2008) | 28 756 021 | 19 509 147 | 74 |
| **Gauss–Legendre** | 2 309 618 | **1 338 692** | **83** |

**21.5× fewer instructions than the 2008 program, and more correct digits.** Both arithmetics give the same
digits, character for character. (With the `prefijos` profile, Gauss–Legendre took 1 576 270: 18.2×. With the
real ladder the 512-bit square roots run with prefixes, §6.3: the current column is the same as with
`prefijos+csa`.)

### 7.2 More digits

Gauss–Legendre against the 2008 program, at more digits:

| decimals requested | width (bits) | instructions, current arithmetic | correct decimals |
|---:|---:|---:|---:|
| 80 | 1 024 | 1 427 297 | 83 |
| 160 | 2 048 | 3 312 446 | 170 |
| 320 | 4 096 | 7 587 299 | **344** |

(13-level ladder, 14 at 320 decimals. With the 2004 arithmetic: 5.26 M, 13.71 M and 34.95 M instructions,
same digits.)

| decimals requested | 2008 program, 2004 arithmetic | 2008 program, current arithmetic | correct decimals |
|---:|---:|---:|---:|
| 80 | 131 105 745 | 31 978 077 | 151 |
| 160 | 597 899 540 | 129 060 385 | 305 |
| 320 | 2 708 156 802 | 522 559 251 | 614 |

The 2008 program at these sizes takes hours to days on the 2004 simulator. It was first **estimated** from
its structure and the measured cost of one square root at each width (131 M, 597 M and 2 706 M with the
2004 arithmetic), then **measured** with the fast simulator of §9.1: every estimate is within 0.4 %. At
320 decimals the 2004 cycle counter, a 32-bit `int`, wraps around and prints a negative number; the value
above is read modulo 2³².

With the same arithmetic on both sides, Gauss–Legendre takes 22×, 39× and 69× fewer instructions at 80,
160 and 320 requested decimals. At an equal number of correct decimals the comparison is fairer, because
the 2008 program overshoots more: 9.7× (151 against 170 correct decimals) and 17× (305 against 344). The gap
grows about 1.7× every time the digits double. (The 2008 program spends almost everything on square roots:
with the SRT square root it drops 2.7× to 3.0×, more than Gauss–Legendre. With `prefijos+csa` the gaps were
30×, 53× and 94×.)

### 7.3 Which algorithm, on this machine

Measured costs make some usual choices wrong here. Two alternatives were run on the same library, with the
same widths, each with just the iterations needed to reach the same number of correct decimals:

| correct decimals, width | Gauss–Legendre | Borwein, quartic | Chudnovsky, direct series |
|---|---:|---:|---:|
| ~40, 256 bits | **304 837** | 456 705 (1.50×) | 318 833 (1.05×) |
| ~83, 512 bits | **709 995** | — (jumps from 40 to 148) | 1 131 201 (1.59×) |
| ~170, 2048 bits | **3 312 446** | 5 251 548 (1.59×) | 8 661 889 (2.61×) |

With a **short division** for the per-term divisor `k³` (§8.4), Chudnovsky drops to 272 606 (0.89×) at
~40 decimals, 898 107 (1.26×) at ~83 and 6 455 251 (1.95×) at ~170, with the same digits: it beats
Gauss–Legendre only at ~40 decimals. (Current profile. With `prefijos+csa` Chudnovsky won without short
division at ~40, 0.93×, and with short division up to ~83: 0.66×, 0.81× and 1.07×. The SRT square root helps
Gauss–Legendre more than the SRT division helps Chudnovsky.)

A Borwein iteration costs 3.6 Gauss–Legendre iterations here (two square roots, a division and seven
multiplications), and halving the number of iterations does not pay for it. Chudnovsky adds ~14 decimals per
term, each with a full division, so its cost is linear in the digits while Gauss–Legendre's grows with their
logarithm; it wins only where three terms suffice. What makes Chudnovsky win on conventional machines
(binary splitting with fast multiplication) is not in this library. Both give the digits predicted in
advance with arbitrary precision, identical with both arithmetics.

Two further choices are **estimates from measured operation costs**, not runs. **Newton's square root
loses.** With the SRT square root of the current profile a square root costs 3.0 multiplications at 512 bits
(61 719 against 20 801), and Newton, with increasing precision, about 6. (With `prefijos+csa`, without the SRT
square root, the bit-by-bit square root cost 7.9 and Newton won on paper.) **Machin's formula has not been
re-evaluated.** Division is still the most expensive operation: 5.0 multiplications at 512 bits, 9.6 before.

## 8. Wider cells, floating point, wiring, short division

### 8.1 16 bits per cell

The author's own note on 8-bit cells was that they are tight, above all in floating point, and force
variables to be split across blocks by software. With 16 bits per cell, **every cycle count is identical**
(the 2004 microcode does not use the extra columns to go faster) and **capacity rises 2.5×**: from 42 to 106
fixed-point variables per block, and from 20 to 52 floating-point ones. Storage efficiency rises from 65.6 %
to 82.8 %. The area of a 16-bit cell is not known without synthesis (§10).

### 8.2 Floating point

With a 32-bit mantissa and 8-bit exponent, the 2004 library costs 948 (add), 980 (subtract), 4 754 (multiply)
and 11 668 (divide) instructions, with relative error ≤ 3·10⁻⁹. Traced, a floating add spends a quarter of
its time normalizing and a sixth aligning, both already logarithmic. Routing the mantissa addition through
the prefix routine therefore gains little on add and subtract (≤ 6 % at a 256-bit mantissa). It gains **1.51×
on multiplication** (with the carry-save multiplication; 1.13× with the prefix additions alone) and **1.58× on
division**, at a 256-bit mantissa, because both use the fixed-point operations inside. Results are
identical to the 2004 library in 192 operations.

**A trap in the original library:** the exponent must hold the value *plus* the mantissa width. With a
128-bit mantissa and an 8-bit exponent, `0.1 × 1` returns `1.2·10⁷⁶` without any warning; with a 12-bit
exponent it is correct. This is the same kind of failure as the configuration trap of §4.1: an invalid
configuration that returns a number instead of an error.

### 8.3 How much wiring to build

The top level of the ladder is half of all its wire: level `j` has one wire of length `2^j` per cell, so
each level added at the top doubles the total length. Measured on 512-bit operations, with the full ladder
the multiplication needs (up to 1024 cells) as reference:

| longest wire (cells) | total wire | addition | multiplication | division |
|---:|---:|---:|---:|---:|
| 1024 | 100 % | 296 | 56 735 | 329 987 |
| 512 | 50 % | 296 | +0.9 % | +0.3 % |
| 256 | 25 % | +4.1 % | +3.6 % | +1.6 % |
| 128 | 12.5 % | +12.5 % | +10.3 % | +5.6 % |
| 64 | 6.2 % | +30.7 % | +25.3 % | +16.3 % |

**Three quarters of the long wiring can be omitted for under 4 % on multiplication at 512 bits.** The
wire-length model (length proportional to `2^j` per level) is a stated model, not a silicon measurement; the
instruction counts are measured.

### 8.4 Short division

When the divisor is an integer of a few bits, only a window of the remainder changes at each step of a
long division. Shifting the register instead of the divisor keeps that window fixed and aligned, so the trial
subtraction is a prefix subtraction on `W` cells only (`W`, the power of two that holds the divisor plus two
bits). The cost is **`15·log₂ W + 51` instructions per bit**, exact, with chain depth 1: 111 per bit for a
14-bit divisor, at any width. Inside the library, with the same contract and the same five columns as the
2004 division, signed and truncated toward zero:

| width | 2004 division | prefix division | **short division** |
|---:|---:|---:|---:|
| 256 | 137 973 | 80 629 | **36 509** (3.78×) |
| 512 | 329 987 | 174 339 | **65 238** (5.06×) |
| 1024 | 778 513 | 375 057 | **122 639** (6.35×) |
| 2048 | 1 814 815 | 803 103 | **237 384** (7.65×) |

Every quotient is identical, digit for digit, to the 2004 one. The program declares the bound on the divisor,
as a type: the machine is SIMD and cannot choose a path by looking at each word's data.

**A general division, with a carry-save remainder** (`EXP-DIVISION-SRT.md`). The 2004 division does one
carry-propagating addition per quotient bit, to learn the sign of the remainder. Radix-2 SRT division keeps the
remainder as two vectors, picks each digit in `{−1, 0, 1}` from 4 high bits of each, and propagates nothing until
the end. Written with the 2002 instructions it costs `2nL + 78n + 25L + 59` for `n` quotient bits, exact from 4 to
2048 bits. With the 1024 quotient bits that the library division computes for 512-bit operands it takes **100 661**
instructions: 3.3 times fewer than the 2004 division and 1.7 fewer than the prefix one, for any divisor (the short
division, for divisors of a few bits, is still cheaper). **The square root follows from the same recurrence** (with the remainder halved, the partial
root acts as the divisor): `2nL + 96n + 13L + 37`, **58 522** at 512 bits, 2.5 times fewer than the prefix version
and 3.8 times fewer than the 2004 one. *(Corrected on 9 November 2026: the first version compared the division with
half the quotient bits and said 7.8×.)*

**Both are in the library**, in the current profile (§6.2; `EXP-DIVISION-SRT-LIBRERIA.md`,
`EXP-RAIZ-SRT-LIBRERIA.md`, in Spanish). They give the same results as the 2004 ones, bit for bit, on 324
quotients and 324 square roots from 32 to 2048 bits. At 512 bits they cost 101 214 and 61 719 instructions: 3.3
and 3.6 times fewer than the 2004 ones. Integration adds 0.5 % and 5.5 % to the kernels. They use only the
auxiliary columns the operation format reserves: rows 7 and 8 of those cells hold program variables, and a first
version of the division that used them overwrote live variables. With the same π output, against
`prefijos+csa`, Gauss–Legendre at 40 decimals runs 1.79 times faster, Borwein at 160 1.84 and Chudnovsky at 160
1.63. Short division is still cheaper for divisors of a few bits (65 238 at 512 bits).

### 8.5 The 2008 precision defect, measured

The author's 2008 note says some operations lose digits: multiplication, square root, square root near one,
and through it power and logarithm, "which need an accumulated root". To separate the operation from the
format, the operands are produced by the library itself and their exact bits are printed together with the
result's; the host computes the exact result on those same operands. Worst case, in bits lost at the end of
the result (0 = within one unit in the last place):

| operation | 64 bits | 128 | 256 | 512 |
|---|---:|---:|---:|---:|
| multiplication, division, square root (also of `1 ± 2⁻ᵏ`) | 0 | 0 | 0 | 0 |
| power `x^y` | 8.6 | 10.2 | 11.5 | 12.5 |
| `log2` | 7.5 | 8.7 | 10.2 | 11.2 |
| natural logarithm | 9.1 | 73.2 | 201.2 | 457.2 |

Power and `log2` chain `W − 3` successive square roots of 2, each closer to one; each root truncates
correctly, but the errors add up. The natural logarithm is `log2(x) / log2(e)` with `e` loaded from a C
`double`, so it never has more than about 53 correct bits: it was predicted to lose 73, 201 and 457 bits at
128, 256 and 512 before running, and does. Near one, `ln(1 + 2⁻ᵏ)` loses about `k` bits more.

The measurement also found a defect the note does not mention: **converting floating point to fixed point
drops the top bit of the integer part**. With `I` integer bits it is correct only up to `2^(I−2)`; with 8,
the value 100 becomes −28. Loading a constant into a variable wider than 64 bits goes through that
conversion. No published figure is affected. Details: `docs/history/es/EXP-PRECISION-2008.md`.

### 8.6 Associative search

One associative output returns two words: `sa`, the OR of the addresses of the cells that match, and `sb`,
the OR of their complements. No match, one match (its address is `sa`), or several (they differ exactly in the
bits of `sa & sb`). The 2007 library has a complete associative search built on it, but it only works on its
multidimensional organisation; on plain words its element mask is 0 and it silently finds nothing.

A free search, splitting a range of words by the highest bit in which the matches differ, finds `k` matches
with exactly `2k − 1` associative outputs (one if `k ≤ 1`), with 16, 256 or 4096 words, and no cell
instruction. Predicted before running, measured exact. Combined with arithmetic: trial division in
parallel, `N mod d` over 4096 candidates at once in the same 28 180 instructions as over 16, then 5 outputs to
find the three divisors of 600 851 475 143 between 2 and 4097, or a single output to show a prime has none.
Details: `docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md`.

## 9. Reproducing every figure

```bash
python3 tools/reproduce/cifras.py                    # quick level: ~12 minutes
python3 tools/reproduce/cifras.py --nivel completo   # adds the slow widths and π to 320 decimals: under an hour
```

It rebuilds the system with the same scripts the documents cite. It re-measures 811 figures (the quick
level) and compares each with the value written in its document; it exits with an error if any differs.
What it does not cover, mainly estimates, is listed in `tools/reproduce/README.md`.
It also checks that `archive/` matches its SHA-256 manifest. Requirements: gcc/g++, iconv, perl and
Python 3, nothing else. The frozen reproduction of §4 also runs in Docker
(`docker build -f repro/Dockerfile -t map-ap . && docker run --rm map-ap`).

Building it found errors in the documents, which are corrected and recorded as errata rather than
silently fixed. One count of correct digits included the leading 3. Two cycle counts of §4.3, at 10 and 20
decimals, came from an earlier state of the port and are not reproduced by it (the 40-decimal figure
is).

**Every figure names the arithmetic it was measured with** (`docs/history/es/PERFILES.md`). There are
six frozen profiles: `2004` (the archived library); `prefijos` (`src/l1/`, §6–§7 and §8.4); `prefijos+csa`
(`prefijos` plus the carry-save multiplication, §6.2); `prefijos+csa+srt` (plus the SRT division);
`prefijos+csa+srt+raiz` (plus the SRT square root); and `suelto` (kernels that write their own microcode, such as
Kogge–Stone in §6.1). A frozen profile does not change its cycle counts.
An improvement goes into a new profile, and `cifras.py` checks that the old figures still hold. Closed
experiments keep their numbers. Only this report, the Spanish one and the lab status cite the **current
profile**. `cifras.py --l1 prefijos+csa` shows exactly which figures depend on the
difference: 38 of 841, all π cycle counts and the multiplication itself, with no change in any result.
Since 9 November 2026 the current profile is `prefijos+csa+srt+raiz` (earlier that same day, `prefijos+csa`):
the tables of §1, §6.2, §7 and §8.2 use it, and the groups `VIGENTE` and `VIGENTE-GRANDE` of `cifras.py` check
them. **The π cycle counts are also derived**
(`docs/history/es/EXP-DEMANDA-Y-COSTO.md`). A π program asks the library for a fixed set of operations, the
same in every profile, and each call costs the operation's reference cost plus an offset for the placement of
its operands that does not depend on the profile. From the demand measured with `2004`, the cycle counts with
`prefijos` and `prefijos+csa` are predicted exactly: 51 of 51, on 18 programs. A new profile can be evaluated
from its operation laws, without running π: both SRT profiles were predicted that way, exactly.

### 9.1 A fast simulator, held to the same counts

`f_MAP`, the 2004 simulator, visits every selected cell of the block once per instruction. `tools/fastsim/`
replaces only the six functions of `archive/MAP` that touch cells (on the staged copy, like every build):
each bit of the cell and the `q` register become a bit vector over the whole memory, 64 cells per machine
word. A pattern's selection is computed once and cached. A search is a few logical operations per word.
A cascade that reads a cell the same instruction has just updated, which `f_MAP` allows, is resolved by
pointer jumping. The library, the microcode and the arithmetic are the same code.

A fast simulator that gives other counts would be a different machine, so it is checked two ways
(`tools/conformance/`):

- **Every figure through both simulators.** All 615 figures of the complete level, including additions up to
  16 384 bits and π to 320 decimals, come out the same through both, and the raw output of all 150 runs
  (results, digits, counters, errors, 186 455 bytes) is identical byte for byte.
- **Instruction by instruction.** Both implementations live in the same binary with separate memories.
  23 million random instructions, covering all eight opcodes, every jump, patterns in and out of the block
  and blocks reallocated with other word lengths, are run on both. Every cell is compared after each
  instruction, at 8 and 16 bits per cell: no difference. The comparator was checked against four faults
  injected on purpose and catches all four.

It runs 23 to 37 times faster than the 2004 simulator as the reproduction builds it (unoptimised), and
8 to 13 times faster at equal optimisation; Gauss–Legendre at 320 decimals goes from ~16 minutes to 30 s. Programs that write cells directly, bypassing the access functions (two prototypes), stay on the
original. Details: `docs/history/es/EXP-SIMULADOR-RAPIDO.md`.

## 10. What this does not show

- **Time.** Everything here is counted instructions. There is no clock rate, no timing analysis and
  no silicon. "21.5× fewer instructions" is not "21.5× faster" until an instruction has a duration.
- **Area and energy.** Not measured. The wiring table counts wire length under a stated model; the area of a
  16-bit cell needs synthesis.
- **A comparison with other hardware.** Instruction counts alone cannot support one: it would need a
  cycle time, area and energy, none of which is measured here.
- **Thousands of digits.** The fast simulator (§9.1) brings them within reach of simulation, but they have
  not been run. That is where Chudnovsky-type methods start to pay.
- **The fast simulator beyond what was compared.** It is trusted because it matches the 2004 core on every
  figure and on random instructions over blocks of up to 16 384 cells. Beyond that, only through the
  figures it reproduces and the digits of π, which come out right.
- **Optimality.** The prefix routines are one straightforward implementation. The multiplication, division
  and square root loops were replaced (carry-save and SRT), keeping the 2004 contract and sign handling. SRT
  division and square root do not cover a few edge cases (a zero divisor or one at the most negative value, a
  negative radicand) and fall back to the prefix ones on the real ladder from 512 bits. Newton's square root is
  estimated, not implemented.

## 11. Prior art and what is claimed here

- **The architecture class is old and well known.** Mask-and-pattern associative processors go back at
  least to Foster (*Content Addressable Parallel Processors*, 1976) and EP0121763A2 (1984). Commercial
  descendants include the GSI Technology associative processing units. MAP's 2002 application describes one
  such machine: cells chained in both directions, pattern selection without decoders, cascaded search and
  write, power-of-two words and blocks.
- **The algorithms are classical.** Conditional-sum addition is from the 1960s; Kogge–Stone is from 1973;
  Gauss–Legendre is older still.
- **Nothing new is claimed for the hardware.** Every measurement in §6–§8 uses the three operations and the
  power-of-two ladder of the 2002 application, and the prefix routines add no mechanism.

What this repository documents, with dates, is a complete implementation: an associative processor
specified in 2002, a working simulator, a complete arithmetic library (fixed and floating point, square
root, power, logarithm) and application programs from 2004–2008, reproduced exactly in 2026, together with
the measurements above.

## 12. Where the details are

The experiment reports were written in Spanish and are kept in `es/` folders, each with its raw data and the
commands that reproduce it. This report is their English account.

| topic | document |
|---|---|
| provenance of the archive | `archive/PROCEDENCIA.md` (Spanish) |
| dates of the archive | `docs/history/es/ARCHIVE-FECHAS.md`, `docs/history/archive-fechas.tsv` |
| the 2002 application, the 2004 bulletin | `NOTICE.md` (citation, and the SHA-256 of the bulletin) |
| the port, the configuration trap, π | `docs/history/PI-VERIFICATION.md` |
| the addition law | `docs/history/A4-SCALING.md` |
| the 1024-bit break and the ladder model | `docs/history/es/EXP-ANOMALIA-1024.md` |
| cost of the four operations | `docs/history/es/EXP-ESCALADO-ARITMETICO.md` |
| the 2004 addition traced; Kogge–Stone standalone | `docs/history/es/EXP-SUMA-SIN-OR.md` |
| prefix arithmetic in the library | `docs/history/es/EXP-ARITMETICA-PREFIJOS.md` |
| real ladder, floating point | `docs/history/es/EXP-PREFIJOS-ESCALERA-REAL.md` |
| 16 bits per cell | `docs/history/es/EXP-16-BITS-POR-CELDA.md` |
| π by Gauss–Legendre | `docs/history/es/EXP-PI-GAUSS-LEGENDRE.md` |
| π by Borwein and Chudnovsky | `docs/history/es/EXP-PI-BORWEIN-CHUDNOVSKY.md` |
| short division | `docs/history/es/EXP-DIVISION-CORTA.md` |
| wiring budget | `docs/design/es/COSTO-DEL-CABLEADO.md` |
| the 2008 precision defect | `docs/history/es/EXP-PRECISION-2008.md` |
| 4-bit cells | `docs/history/es/EXP-CELDA-DE-4-BITS.md` |
| associative search | `docs/history/es/EXP-BUSQUEDA-ASOCIATIVA.md` |
| carry-save multiplication | `docs/history/es/EXP-MULTIPLICACION-CARRY-SAVE.md` |
| division and square root with a carry-save remainder (SRT) | `docs/history/es/EXP-DIVISION-SRT.md`, `EXP-DIVISION-SRT-LIBRERIA.md`, `EXP-RAIZ-SRT-LIBRERIA.md` |
| profiles: which arithmetic each figure uses | `docs/history/es/PERFILES.md` |
| demand and cost: π cycles in any profile, predicted | `docs/history/es/EXP-DEMANDA-Y-COSTO.md` |
| the fast simulator and its conformance | `docs/history/es/EXP-SIMULADOR-RAPIDO.md`, `tools/conformance/README.md` |
| reproducing every figure | `tools/reproduce/README.md` (Spanish) |
