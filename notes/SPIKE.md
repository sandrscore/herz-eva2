# EVA2 decompilation spike — 2026-11-30

Question: is a matching decompilation of the EVA2 main ELF (SLPS-25299) feasible
for one person with an LLM agent, and how fast does it go?

## Toolchain (all verified working)

| Tool | Source | Notes |
|---|---|---|
| binutils `mips-ps2-decompals-*` v0.10 | github.com/decompals/binutils-mips-ps2-decompals | objdump with r5900 |
| objdiff-cli 3.8.3 | github.com/encounter/objdiff | not yet wired in |
| splat64 0.50.1, spimdisasm 1.43.0, pyelftools | pip into `.venv` (uv) | splat config not yet written |
| EE compilers | github.com/decompme/compilers release `compilers` | 2.96, 2.9-991111-01, 2.95.x (wibo), 3.2 builds |
| wibo | github.com/decompals/wibo | runs Windows 2.95.x / mwcc |
| wine 11.23 | installed in the `ps2dev` distrobox | only needed for ee-gcc 3.2-030210-beta2 (cygwin); ended up unnecessary |

## Compiler identification (the gating result)

- **Main game code: `ee-gcc 2.96-ee-001003-1`, `-O2 -G0`** (Sony's standard SDK compiler). No unusual flags.
- **`chara.c` (and maybe neighbours around 0x18b000–0x18d000): `ee-gcc 2.9-991111-01`, `-O2 -G0`.**
  Recognisable by 16-byte callee-save slots and 3-operand `mult`. Per-file compiler selection is needed.
- Two source idioms had to be found before anything matched:
  - game modules: `#define ASSERT(e) ((e) ? (void)0 : FUN_001051d0(__FILE__, __LINE__, #e))`
  - hahig engine: expression assert that stores expr/func/file/line into globals 0x215848/44/3c/40
    and calls 0x134b58; stubs are `return HH_ASSERTMSG(FALSE, ("未実装"));` (that `return` is what
    produces the tail call). A second variant passes `""` for func and message.
- Dead ends worth not repeating: gcc 3.2 builds (030210-beta2/030926/040921) look close (tail
  calls, delay-slot filling) but differ in cprop, epilogue order and `%lo` folding. The 2.96
  tail calls only appear for `return f(...)`, which is what misled the 3.x hypothesis.

## Free metadata in the ELF

- 109 source file names from assert strings (`notes/source_files.txt`); they occupy contiguous
  link-order ranges (`notes/func_files.tsv`) → file splits are mostly given.
- 165 function names recovered from assert strings (`config/symbols.txt`).
- Engine is in-house "hahig" (`../hahig/*.c`, `../hahig/ps2/hl*.h`); game modules `gm*`, `cp*`,
  `fc*`, `free*`, `ev*`, `chara.c`, `window.c`, …

## Matching results

Matcher: `tools/match.py` links address-named symbols and compares bytes; string-literal
addresses are masked ("fuzzy") until a real link exists. SHAPE = same length and same mnemonic
multiset (only register allocation / scheduling differ).

Seed functions (hand-picked, 6): **6/6 exact** — includes a 68-insn float/FPU setter.

Random stratified sample (seeded, `notes/sample.tsv`), 18 functions attempted:

| Function | insns | Result |
|---|---|---|
| option 17c110, cprel 155af0, cpconst 158928, choose 14e870, hhfont 116e98 | 17–37 | exact |
| chara 18b488 (991111) | 32 | exact |
| chara 18cec8 (991111) | 89 | exact |
| chara 1879b8, evseq 1715d8, restore 16ebd0 | 27–53 | exact |
| hhtext 132968 (constructor) | 114 | exact |
| soundse 10fb30 | 26 | SHAPE (store order) |
| restore 16ec40 (missed by recomp) | 69 | SHAPE |
| window 16c0a8 | 73 | 1 insn (`bne` vs `bnel`) |
| hhmodel 11a390 | 71 | near (stack-address CSE) |
| texture 10b1f8 (GS TEX0/TEX1/MIPTBP packing) | 135 | regalloc only; logic matches via SCE_GS_SET_* macros |
| option 17e028 | 40 | open (addressing shape) |
| hhtext 132c20 | 19 | open (loop not strength-reduced) |

**11/18 exact (61%), 5 near (28%), 2 open (11%)** on first pass + a few iterations.
Wall-clock for the random sample: ~10 minutes (file timestamps 22:10:58 → ~22:20).
Large (≥120 insns) functions are under-sampled (1 of 6 attempted).

## Size of the job

| Region | Functions | Instructions |
|---|---|---|
| Game code (< 0x190000) | 4,155 | 146,808 |
| …of which huge (≥ 400 insns) | 17 | 9,778 |
| SDK/libs (≥ 0x190000, approximate boundary) | 1,108 | 53,800 |
| VU microcode (`.vutext`, 35 programs) | — | 56 KB |
| Disc overlays | not yet counted | |

## Side findings relevant to PS2Recomp

- 641 recomp function starts are one instruction early (they include the 8-byte alignment nop).
- 0x16ec40 is a real function reached only by tail-call `j`; the recomp folded it into 0x16ebd0.
- `objdump` elides zero words as `...` unless `-z` is passed.

## Estimate (inference, not measured)

First-pass throughput in the sample: ~1.5–2 functions/min (~100 insns/min) for small/medium code.
Game code alone (147k insns) → roughly 25 agent-hours of first pass, plus ~2× for near-misses
(permuter), shared-type unification across files, data/rodata/bss splitting and a full relink.
The native PC port (renderer replacing VU1/GS, audio, IOP, file I/O) is separate and larger.

## Next steps

1. splat config for the main ELF (text/data/rodata/bss splits by file, using the assert map) and a
   real link so string/rodata relocs stop being fuzzy; wire objdiff.
2. decomp-permuter for the near-miss class (store order, regalloc, loop shape).
3. Shared headers (HHObj, camera/text/model work structs, sceGs types) instead of per-file ad-hoc structs.
4. Count and map the disc overlays; decide SDK strategy (match known libsce versions vs keep binary).
