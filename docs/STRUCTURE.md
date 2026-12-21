# Repository structure — two tracks

This repository holds two things that must not be allowed to contaminate each
other: **a historical record with its reproduction**, and **an active research
project**. They are separated at the top level, and the separation is not
cosmetic — the two obey opposite rules.

---

## The two tracks

| | **Reproduction** | **Research** |
|---|---|---|
| Directories | `archive/`, `repro/`, `docs/history/` | `src/`, `bench/`, `tools/`, `docs/design/` |
| Rule | **Frozen.** Must produce identical output forever | **Free.** Changes without asking permission |
| Reason | A citation depends on it | Progress depends on it |
| Changes only when | a portability break must be repaired | anytime |
| Audience | someone verifying a claim, once | someone building on it |

The dividing line is **not old versus new**. `repro/verify/verify_pi.py` was
written in 2026, and it belongs to the reproduction track, because its job is to
sustain a published result. The line is **frozen versus evolving**.

---

## Layout

```
REPORT.md             the technical report
es/INFORME.md         the same report, in Spanish
archive/              the 2002-2008 material, UNMODIFIED, with its original names
                      MAP/  PFSV/  sis_con_obj/   see PROCEDENCIA.md

repro/                everything that builds and runs archive/        frozen
  build.sh              ports the 2004-2008 sources to modern gcc/clang
  bench/                pi.cpp, add_scaling.cpp
  verify/               verify_pi.py, reproduce.sh
  Dockerfile            the reproduction image

src/l1/               parallel-prefix arithmetic, routed into a copy of the library
bench/                experiments against the library and src/
tools/                measurement tools
  reproduce/            re-measures every figure cited in the documents
  anomaly1024/          configurable build (ladder, bits per cell), addition sweeps
  fastsim/              the fast simulator: same counts, bitset cells
  conformance/          fastsim against the 2004 core
  cost/ site_trace/ kogge_stone/ dates/
  division/             SRT division kernel with a carry-save remainder
  demanda/              demand of each π program and cost of each operation, per profile
  multiplicacion/       carry-save multiplication kernel; asociativa/ cuatro_bits/: associative search, 4-bit cells

docs/
  history/              measurements on archive/, raw data, errata
  history/es/           experiment reports, in Spanish
  design/es/            design studies, in Spanish
```

English is the main language; documents written in Spanish live in `es/`
folders next to the English material of the same area. Folder names are English
and unaccented, except inside `archive/`, which keeps its original names because
it is the record.

`archive/` stays at the repository root, even though it logically belongs inside
`repro/`. That is a deliberate concession to first impressions: whoever opens
this repository should see in three seconds that it is an archive with a
reproduction, not a software project with an old folder in it.

---

## Reproduction track

**Invariant: `git diff archive/` must always come back empty.**

`repro/build.sh` stages a temporary copy of the sources, patches the copy,
compiles, and discards it. The archive itself is never edited — not to fix a
bug, not to correct an encoding, not to remove a file. The bugs are part of the
record.

```
docker build -f repro/Dockerfile -t map-ap .
docker run --rm map-ap
```

Or on a Linux host with `build-essential`, `perl` and `python3-mpmath`:

```
./repro/build.sh repro/bench/pi.cpp pi
./pi 40 > digits.txt
./repro/verify/verify_pi.py digits.txt
```

**Once the technical note is published, this track is frozen.** It may be
modified only to repair a break — a compiler that stops accepting something, a
distribution that moves a package. Never to add a feature, never to improve a
number. If a result needs to change, that is a new result in the research
track, not an edit here.

## Research track

`src/` is the new core, built on the C functions of `archive/` that work,
bypassing the 2008 C++ wrapper where the known defect lives. It is free to
change shape as often as needed.

It carries one obligation, and only one.

---

## The coupling: conformance

The two tracks are not merely parallel. **The 2004 core is the oracle of the
new one.**

Any new implementation, in particular the fast simulator `tools/fastsim/`, must
reproduce `clock_1` **exactly**, cycle for cycle, not approximately. A fast
simulator that produces different counts is a different machine, not a faster
version of the same one.

`tools/conformance/` implements that check in two ways: every run of
`tools/reproduce/cifras.py` through both simulators, compared byte for byte, and
random instructions run on both cores side by side, compared cell by cell after
each one. The comparisons in `bench/` are a different check: they require the
parallel-prefix arithmetic of `src/` to give results bit-identical to the 2004
library (its cycle counts differ on purpose: it is meant to be faster).

This is what makes keeping the old code an engineering function rather than a
preservation instinct: every time the new core is touched, the 2004 one says
whether it drifted.

---

## Why this matters more than it looks

The reproduction track is what makes the claims verifiable, and verifiability is
this project's foundation — a published patent application from 2002 plus a
system that still runs and still produces the same numbers. That foundation does
not depend on how well the research track performs.

Which is worth remembering when a measurement comes back worse than hoped:
**the floor of this project does not depend on performance.**
