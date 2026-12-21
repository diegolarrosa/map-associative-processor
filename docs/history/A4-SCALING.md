# A4 — Addition scaling law, measured

13 Aug 2026 · MAP library built from `archive/`, config `SIS_MAP_8_POTENCIA_DE_DOS`
(8 bits/cell, cascade jumps in powers of two) · cycles = `map_g.clock_1`
· **Profile:** `2004` (`docs/history/es/PERFILES.md`)

---

## 1. Measurement

Fixed-point addition, `c = a + b`, result verified (`7+5 == 12`) at every width.

| width (bits) | log₂ | cycles | Δ per doubling |
|---:|---:|---:|---:|
| 8 | 3 | 89 | — |
| 16 | 4 | 111 | 22 |
| 32 | 5 | 138 | 27 |
| 64 | 6 | 170 | 32 |
| 128 | 7 | 207 | 37 |
| 256 | 8 | 249 | 42 |
| 512 | 9 | 296 | 47 |
| 1024 | 10 | 360 | 64 ⚠ |
| 2048 | 11 | 442 | 82 ⚠ |

## 2. The law: exactly quadratic in log₂(width)

The cost of each doubling rises by **exactly 5 cycles**, every time:

    22, 27, 32, 37, 42, 47      second differences: 5, 5, 5, 5, 5

which integrates to

> ### cycles = 2.5·L² + 4.5·L + 53,  where L = log₂(width)

**Residual: zero at all seven points from 8 to 512 bits.** Not a fit — an
identity, to the cycle.

| width | measured | model | error |
|---:|---:|---:|---:|
| 8 | 89 | 89.0 | 0.0 |
| 16 | 111 | 111.0 | 0.0 |
| 32 | 138 | 138.0 | 0.0 |
| 64 | 170 | 170.0 | 0.0 |
| 128 | 207 | 207.0 | 0.0 |
| 256 | 249 | 249.0 | 0.0 |
| 512 | 296 | 296.0 | 0.0 |

Competing models, least squares over the same points:

| model | SSE |
|---|---:|
| **Θ(log²)** — 2.5L²+4.5L+53 | **0** |
| Θ(√n) — 8.14·√n + 95.6 | 2 942 |
| Θ(log n) — 42.6·L − 68.9 | 4 474 |
| Θ(n) — 0.160·n + 156.5 | 17 834 |

## 3. What this settles

**The A4 kill criterion is not triggered.** The v1/v2 objective said: *if the fit
comes out linear or √n instead of logarithmic, the central thesis has to be
rewritten.* It comes out **poly-logarithmic** — 2.5·log²(n) — which is
qualitatively on the logarithmic side of the divide and nowhere near linear.

It is, however, **log-squared, not log**. The earlier three-point estimate
(+24, +27 instructions per doubling, from counting lines in the flat microcode)
read as "constant per doubling" because two points cannot distinguish a constant
from a slowly growing one. With nine points the growth is unmistakable and
exactly linear in the level index — the signature of a prefix tree where level
*k* costs a constant more than level *k−1*, which is what addressing at stride
2^k in the pattern/mask scheme would produce.

**Practical meaning:** a 2048-bit addition costs 442 cycles against 89 for an
8-bit one. Widening the operand 256-fold costs 5× the cycles. That is the
property arbitrary-precision arithmetic needs, and it is now measured rather
than asserted.

## 4. The anomaly at ≥1024 bits — RESOLVED 15 Sep 2026

At 1024 and 2048 bits the second difference jumps from 5 to 12 and then 18
(Δ = 64 and 82, where the law predicts 52 and 57). Something changes regime
above 512 bits.

**It is the configured cascade-jump ladder, not the method.** `conf/cmap.h`
declares ten jumps, `{1,2,…,512}`. `MAP_busca_maximo_salto_en_cascada`
(`archive/MAP/Ap/mapext.c:36`) decomposes every traversal **greedily** into the
largest available jump; once the distance exceeds the largest jump, the
traversal serialises. Truncating the ladder moves the break to
`width = 2 × largest jump`, on demand, at any width one picks. Full cost model,
control experiment over 7 ladders (78 points, zero residual) and the
instruction-level count of the serialisation:

> **`docs/history/es/EXP-ANOMALIA-1024.md`**

```
cycles = law(J) + 5·J·k + k² + 2·k + 16·(2ᵏ − 1)
J = log₂(largest configured jump)   k = max(0, log₂(width) − J)
```

which reduces to §2's law at `k = 0`. Measured continuation of the series:
**4096 → 558, 8192 → 740, 16384 → 1052** — all three predicted before running,
to the cycle.

The three candidates guessed above (word boundary, cascade reach as an
algorithmic choice, auxiliary-space flip) were all wrong. Kept here as written:
in a probative record, a wrong guess and its correction are worth more than a
clean page.

## 5. Cross-check against the flat microcode

Counting instruction lines in the flat `.txt` programs gave 53 / 77 / 104 for
16 / 32 / 64 bits. The library measures 111 / 138 / 170 at the same widths — a
near-constant offset of about 60 cycles, which is the library's per-call setup
(variable lookup, level negotiation, auxiliary handling) on top of the same
kernel. The two independent sources agree on the *shape*; the library carries
fixed overhead the hand-written microcode does not.

**For the technical note, quote the microcode numbers, not the library's** — the
overhead is an artefact of the 2008 C++ convenience layer, not of the
architecture.

---

## Erratum (8 November 2026)

**§3, "the signature of a prefix tree".** The law is the signature of a
*conditional sum by doubling*, which is what the 2004 addition is
(`docs/history/es/EXP-SUMA-SIN-OR.md` §1): at each level the word splits in two,
the low half is already summed, and its carry is added to the high half as an
increment followed by a broadcast. The increment grows with the half it
works on, so level *k* costs a constant more than level *k−1* and the total is
quadratic in `L = log₂(width)`. In a prefix tree every level costs the same and
the total is linear in `L`: Kogge–Stone written with the same 2002 instructions
measures `14·L + 18` (`EXP-SUMA-SIN-OR.md`). The measurements and the law of §2
are unchanged; only the name of the mechanism was wrong.

**§3, wording.** "Arbitrary-precision arithmetic" replaces an earlier phrasing of
the same idea in the last paragraph of §3.
