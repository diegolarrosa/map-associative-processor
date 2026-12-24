# MAP against current hardware

What MAP was compared against, how, and what each figure does not show. The figures are the same as in the investor
report (patent application AR 20260104073, filed December 13, 2026); here without the market part.

**How to read them.** MAP figures come from the simulator: instructions are counted, and energy is `C·V²` per switching
event with the switching activity measured in the simulator, projected to a 3 nm-class process in three corners of
voltage and capacitance (0.6, 0.7 and 0.8 V), hence the ranges. **There is no silicon yet, but the machine runs on an
FPGA prototype** (section 5), with results and cycle counts identical to the simulator; energy will be measured on a
test chip. The NVIDIA H100 (SXM) figures are **measured** on a rented GPU: whole-GPU power sampled during the run and
integrated, not datasheet values.

**Why the H100.** It is the GPU that defined the current wave of AI and is still among the most installed (Hopper, about
4 million delivered by late 2025; about 460,000 in the large clusters tracked by Air Street in June 2026, although
Blackwell already exceeds it in installed power), and it can be rented by the hour and measured one GPU at a time. It is a 5 nm-class part (TSMC 4N); moving from 5 to
3 nm lowers power by 30 – 35 % at equal speed, so the process explains **at most 1.5×** of any advantage below. Newer GPUs (B200, and Rubin at 3 nm) are next, as they become rentable one at a time.

---

## 1. A language model

**BitNet b1.58 2B4T** (Microsoft, April 2025, open weights): 2 billion parameters, each −1, 0 or +1, trained on 4
trillion tokens. Small enough to run on a laptop: the kind of model of on-device AI. On the H100 it runs with
Microsoft's official BitNet kernel (2-bit weights): the model authors' official, public kernel. It uses about 15 % of
the card's bandwidth, so the table also shows the H100's **floor**, the least it would spend with a perfect program.
**What MAP computes:** the model's matrices exactly (proven on hardware, section 5); attention and the choice of the
next word approximately, together with the host computer. MAP's figures include the host's work.

| | MAP (simulated) | H100 (measured) | |
|---|---:|---:|---|
| energy per token, one user | 5.7 – 6.9 mJ (at 4,096 context; almost flat with context) | 590 mJ at 512 context, 660 mJ at 2,048; 750 mJ at 4,096, extrapolated | **about 100× less** (96 to 131)¹ |
| the same, against the floor | 5.7 – 6.9 mJ | 81 – 279 mJ: the H100's floor² | **12 to 49× less** |
| tokens per second, one user | about 2,500 (399 µs per token, counted) | about 382 | **about 6× faster** |
| many users batched | 5.7 – 6.9 mJ | 10 – 34 mJ: the H100's floor² | **1.5 to 6× less** |

¹ Always at the same context. At 2,048 (the longest measured on the H100): 660 / 5.7 – 6.9 = 96 to 116 (MAP at 2,048
spends the same or less than at 4,096). At 4,096, extrapolated on the H100: 109 to 131.
² The floor: a perfect program doing the same approximate computation as MAP (the same quality), which only fetches
what it needs from memory, at the energy per byte measured in batch on the H100 (0.35 – 0.41 nJ) and at datasheet
energy (0.12 – 0.21), plus 1 – 3 mJ of compute. One user: about 670 MB per token (the weights and the conversation).
Batched: about 76 MB, because the weights are shared and each conversation's data is not. With full (exact) attention
the batched floor rises to 41 – 140 mJ. Measured: 64 users batched, 148 – 161 mJ per token (21 to 28× MAP), with our
own engine, not optimized for servers. It is the H100's floor: a GPU whose memory spends less per bit would have a
lower one.

![Energy per token](results/ia_energia_en.png)

**What it does not show**
- **The large advantage is serving one user.** In a data center the GPU batches requests and spreads the cost of reading
  the weights; there MAP wins by 1.5 to 6×.
- **On a device, against a personal computer, measured:** a Mac mini M4 running Microsoft's bitnet.cpp spent 218 mJ
  per token at 512 context and 260 at 2,048, at about 40 tokens per second. MAP would spend 32 to 46× less and be about
  60× faster. The Mac's memory was not measured, so the comparison favors the Mac. Phone accelerators: not yet
  measured.
- **How much chip it takes:** all of BitNet's weights and the memory of a 4,096-token conversation take about 300 mm²
  of cells at 3 nm (296 in the simulator), a large chip (the H100 is 814 mm²); the full-precision output layer stays in
  the host's memory, which reads only what it needs: it fits a computer, a car or a server; a phone would need a smaller model.
- Quality with approximate attention, measured on WikiText (Wikipedia articles, 4,096 context): loss rises 0.6 % on average (1.7 % over the last
  1,000 tokens), and the top token matches the exact model's in 93 % of positions. Longer conversations: not measured.

## 2. Nearest-neighbour search

**SIFT1M**, the public benchmark used since 2011: one million vectors of 128 dimensions; the 10 nearest to each query,
at recall@10 ≥ 0.95 on every machine. On the H100, NVIDIA's cuVS library with its list index (IVF) and graph index
(CAGRA), with batches from 1 to 10,000 queries, taking the cheapest at each batch size.

| GPU batch | cheapest on the H100 | H100, µJ per query | each query waits | MAP scanning all (94 µJ, 2 µs) spends less by | MAP with an index (10.0 – 13.4 µJ, 12 µs) spends less by |
|---:|---|---:|---:|---:|---:|
| 1 | IVF | 39,400 – 54,500 | 0.3 ms | 416 – 587× | 2,900 – 5,500× |
| 8 | IVF | 5,800 – 6,100 | 0.3 ms | 62 – 65× | 430 – 610× |
| 32 | IVF | 2,350 – 2,430 | 0.4 ms | 25 – 26× | 170 – 240× |
| 128 | CAGRA | 1,015 – 1,031 | 0.9 ms | 11× | 75 – 104× |
| 512 | CAGRA | 307 – 330 | 0.75 ms | 3 – 4× | 23 – 33× |
| 2,048 | CAGRA | 216 – 229 | 1.4 ms | 2× | 16 – 23× |
| 10,000 | CAGRA | 197 – 205 | 4.7 ms | 2× | 15 – 21× |

![Energy per query, by GPU batch size](results/busqueda_energia_en.png)

![How long each query waits](results/busqueda_espera_en.png)

**What it does not show**
- **Throughput:** batched, the GPU answers more queries per second than one MAP chip (about 1.6 million against about
  540,000 scanning all). MAP's case is energy and latency: every query answered on its own, in microseconds.
- **What was measured is a fixed dataset** (SIFT1M), with the indexes built beforehand on MAP and on the GPU. Where MAP
  should pay off most, when the data keeps changing or the condition changes with each query, is not yet measured.
- Against a search that always asks the same thing, with an index built for that question (like one on a database
  column), the comparison does not hold.
- The advantage shrinks when the set grows well beyond a few million items per chip.
- The index has a cost: it is built in seconds, and each query goes from 2 to 12 µs.

## 3. π: programmable, and not where MAP wins

The 2008 program runs unchanged in the simulator (74 correct decimals); with Gauss–Legendre on the same library, more
decimals in **18 to 21.5× fewer instructions**, depending on the arithmetic and the cascade wiring (19× with a
14-level cascade). See [`REPORT.md`](../REPORT.md); everything there is reproducible from
this repository.

MAP wins where one instruction is the operation: searching, comparing, selecting among many data at once. Multiplying
numbers of thousands or millions of digits takes thousands of instructions, and a CPU has a hardware multiplier:

| digits | MAP today (simulated) | MAP with an NTT multiplication (estimated, not written) | PC, one core (time measured; energy assumed³) |
|---:|---:|---:|---:|
| 10,000 | 50 ms, 0.12 J | 4.3 ms, 0.02 J | 1.8 ms, 0.02 – 0.07 J |
| 1,000,000 | 5.4 s, 835 J | 12 ms, 3.7 J | 0.44 s, 4.4 – 18 J |

³ Time multiplied by 10 – 40 W per core; not measured. Against y-cruncher on all cores, even with the NTT, MAP would
spend 3 to 5× more energy.

## 4. A weakness, corrected by a program

The first measurements lost most of the advantage when the GPU batched many requests: MAP does not read its data from
an external memory, so batching gives it nothing to share. The fix was a program, not a different chip:

| | before | after |
|---|---|---|
| search, against the H100 batching 10,000 | about 2× less energy (94 µJ per query) | **15 to 21× less** (10.0 – 13.4 µJ) |
| language model, MAP energy per token | 13 – 17 mJ | **5.7 – 6.9 mJ**, one user or many |

In search, an index like those of vector databases, written as a MAP program; in the language model, another way of
organizing the computation. Speed is unchanged (399 µs per token, against 406). In a chip, every such improvement would
reach chips already built.

## 5. On real hardware: an FPGA prototype

In December 2026 the machine ran on an FPGA (an AMD Virtex UltraScale+, rented by the hour on Amazon Web Services):
first with 2,048 cells, then with **1,048,576 cells** of 16 bits, at 250 MHz.

| test, on the 1,048,576-cell prototype | result |
|---|---|
| a test search from the library (not SIFT1M), from 8 to 4,096 records | identical to the simulator; **the same 510 search instructions** with 8 or 4,096 records |
| π, 40 decimals (29 million instructions) | all 40 decimals identical |
| **a real language-model matrix**: 2,560 × 2,560 BitNet b1.58 2B4T weights (6.5 million) | **all 2,560 results exact**, number by number, against the simulator and against a separate computation on an ordinary computer; repeated on video |

The prototype counted, in its own hardware, the same number of instructions and cycles the simulator had predicted
(in the matrix: 87,440 instructions and 301,640,440 cycles). **What it does not show:** an FPGA imitates a chip; it is
slower and spends more than a dedicated chip, so MAP's speed and energy still come from the simulator. The prototype's
hardware description is not in this repository.

## 6. What is not in this repository

The language-model and search experiments, the FPGA prototype, the energy model's code and the GPU measurement scripts
run in a private lab. Their detail is available to evaluators under a non-disclosure agreement: **contact@associativeprocessor.com**.
