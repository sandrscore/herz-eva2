# EVA2 native PC port

The matching game source now also builds as a native x86-64 module that runs
inside PS2Recomp's address space. It is checked function by function against the
recompiled game; see "Native module". The next milestone is running the module
in the live game behind a switch. Keep the matching PS2 build as a reference and
keep the existing recompiled path selectable for comparisons. Prioritize
dependencies of the next playable feature over SDK completion.

## Baseline and reproduction

Run from this repository after the matching build. The audit uses Python
3.11 or later and reads the sibling PS2Recomp checkout. Use `--port PATH`
for a different location. The last two commands use the local Linux
development container. They can also run directly with Python and GCC.

```sh
.venv/bin/python tools/native_audit.py
distrobox enter ps2dev -- python3 tools/native_audit.py --cc gcc
distrobox enter ps2dev -- make -f native/Makefile test
```

The first inventory used the matching image at bcdb6bb and the local
PS2Recomp working tree based on 56da2fe. Regenerate it after changing
either checkout. The audit writes reports under `build/native-audit/`.

- `transfers.tsv` lists each direct J/JAL destination above the game
  boundary, the scan name, configured address binding, registry category
  and source PCs. Of 270 library entries, 112 have matching runtime stub
  names and 23 have syscall names. Eight have explicit MPEG address bindings
  in `eva2_export/config.toml`. Verify the actual dispatch and behavior
  before reusing any handler. Handlers take guest memory and CPU context.
- The other 135 include math and compiler helpers such as sinf and fptodp.
  Check aliases and existing implementations before writing replacements.
  A static count of sites cannot establish execution frequency or reachability.
- One further destination is the overlay at 0x01F00000, called from
  0x001409B0 in eeusb.c. Preserve the loader path until its callers and
  payloads are understood. Also trace indirect calls (110 JALR sites),
  callback tables and dependencies inside libraries as features need them.
- `host.tsv` records the first diagnostic per game translation unit.
  GCC 16.2 with GNU C11 reported 99 clean, 15 warning-only and 37 failing
  units out of 151. Examples include old varargs builtins, implicit
  declarations, incompatible callbacks and pointer truncation. The probe
  uses M2CTX to suppress assembly includes. Syntax checks skip assembly,
  linking and runtime layout checks. Inspect those separately.
- The host test compiles the six routines in `src/cpmoney.c` directly.
  It checks the money field at byte 108, clamping, updates and independence
  of IDs 1 and 16. The fixture replaces the assertion reporter and character
  lookup. It does not exercise saves or the real lookup's memory pointer
  update. No PS2Recomp code is linked into this test.

## Implementation sequence

1. **Compare the native routines.** Done for the whole game, not only the money
   routines, with generated arguments. See "Results".
2. **Define the host interface.** Done: guest addresses stay 32-bit and layouts
   stay those of the EE, so there are no translated pointers or copied records.
   Still preserve the memory card retry result until a separate fix is tested.
3. **Expand by subsystem.** Reuse tested runtime services for input, files,
   memory cards, scheduling and audio. Validate return values, errors and
   timing. Replace standard functions where compatible. Recover specialized
   HiG or SDK code only when an unresolved dependency warrants it.
4. **Integrate gameplay incrementally (next).** Load the module in the
   PS2Recomp runner and enable functions from a list, off by default. Recompiled
   code makes tail calls as direct C++ calls that bypass the function table, so
   some callers will keep reaching the recompiled copy; that is safe but limits
   coverage. Keep a switch back to recompiled code. Replay fixed inputs and
   compare state, RNG, save round trips and timing before enabling each
   replacement by default.
5. **Optimize and enhance.** Profile real workloads. Reuse VU1 capture
   replay and compare packets, images and any state read back by gameplay.
   Test widescreen, higher resolution and frame pacing separately. Keep
   simulation timing independent of display refresh. Track intentional
   behavior changes separately from compatibility fixes.

Run `tools/ok.sh` for every decomp commit. Keep generated reports and
host executables under build/. Keep PS2Recomp changes in its own checkout
and follow the owner's local commit restrictions.

## Native module

`tools/native_build.py` compiles every game unit with `gcc -mx32` (32-bit
pointers, 64-bit registers) and links `build/native/game.elf`. EE `long` becomes
`long long`. `native/runtime/` loads it:

- **Address space.** The guest's 4 GB address space is a 4 GB aligned host
  window with its base in GS. The builder rewrites the compiler's memory operands
  to use GS, so C code uses guest addresses unchanged. Game globals and constants
  bind to their original addresses in guest RAM.
- **Calls.** Every game function keeps its original address as its identity. A
  stub there jumps to native code or to `eva2_guest_call`, which runs the
  recompiled function, a runtime HLE handler or overlay code. Function pointers
  therefore work in both directions. Native frames live on the guest stack.
- **Arithmetic.** The EE has no infinities, NaNs or traps. Overflow and invalid
  operations trap on the host, and `arithmetic.cpp` supplies the EE result. ee-gcc
  truncates decimal float constants (0.1f is 0x3dcccccc), so the builder rewrites
  them. The SDK's software doubles truncate too, so each native double operation
  runs with that rounding mode. Min, max and compare-mask instructions are rejected at build time.
- **Left recompiled.** Functions with MIPS assembly, callers of setjmp
  (`func_0013C0D4`) and the startup code. `build/native/report.txt` lists them.
- **Not covered.** Overlay code at 0x1F00000 has no native version and is called
  through the runtime.

### Commands

```sh
distrobox enter ps2dev -- python3 tools/native_build.py
distrobox enter ps2dev -- python3 tools/native_compare.py --ram RDRAM.bin --cases 4
distrobox enter ps2dev -- python3 tools/native_compare.py --no-build --ram RDRAM.bin \
    --functions func_001657D0,func_00165810 --cases 40 --show 100 --bisect
```

The second command links the PS2Recomp objects already built in
`../PS2Recomp`, and writes `build/native/compare.tsv`. It does not change that
checkout. For each case it runs the recompiled function twice and the native
one once from the same 32 MB RAM snapshot and compares the return value, all RAM
and the scratchpad. `--bisect` names the native function behind a difference.
`--native` limits which functions run natively.

A case ends when the function returns, asserts, or reaches system code (file,
GS, pad and thread calls), so code after the first such call is not tested here.
Cases where the recompiled function itself is unstable, hangs or follows a wild
pointer are counted as unusable. The stack and inflate's tables are excluded.

Arguments are generated: small integers with one large value every fourth case,
a few floats, and pointers to a buffer of small integers, floats and pointers. A
match only covers the paths those inputs reach. As a control, changing the clamp
constant in a copy of `game.elf` is reported for `func_001657D0` and its callers,
and `--bisect` names it.

### Results

2026-12-18: 3728 of the game's 3782 functions build natively, 52 stay recompiled.
3536 can be called from the harness. The others are variadic, take structures by
value, or have no recompiled entry point. Three RAM snapshots were used, with 12
generated cases per function for the first and 8 for the others:

| | Functions |
|---|---|
| Equal in every usable case | 3439 |
| Differ in at least one case | 41 |
| No usable case | 56 |

In cases, 63082 of 71533 are equal, 8112 are unusable and 339 differ. 22 to 29
functions per snapshot crash or time out the test process and have no result there.

The 41 functions were examined by hand, except that related ones were judged from
one example. Nearly all have one of these causes, none of them game logic:

- uninitialised stack data reaching memory, such as the fourth float of a vector
  that only sets three (`func_00121DD0`). Expect this as noise in replays;
- addresses of stack variables stored in globals, or stack overruns from garbage
  strings, since native frames have another size;
- generated pointers that overlap, are out of range or lead into code, and
  selectors past the end of a table (`func_00158E40`, `func_001527F8`);
- object files parsed from uninitialised heap (`hhObjectGetByName`);
- return values of functions that return nothing (`func_0012FF70`).

Not traced to a cause: `func_0012A5B0`, `func_0012B4A8`, `func_0012F550`,
`func_00112558` and `func_001713D8` (one snapshot), each in a few cases with
generated pointers or values.

### Known differences from the EE

Check these first if live behavior differs.

- A NaN or infinity that is already in memory propagates without a trap.
- Negative float to unsigned 64-bit conversion differs (only the GS LOD bias
  setter `func_0010BB80`, which has no callers in C).
- LQ and SQ ignore the low four address bits. SSE faults on them instead.
- Single precision rounds to nearest, as PS2Recomp does. EE hardware truncates.
- An int returned without a value is undefined in both versions and can differ.
- INT_MIN / -1 is treated as a division by zero.

### Findings in PS2Recomp (not changed there)

- **Sign branches test 32 bits.** `control_flow_emitter.cpp` (lines 445-461)
  emits `GPR_S32(...)` for BLTZ, BGEZ, BLEZ, BGTZ and their likely forms. The EE
  tests all 64 bits. This breaks the SDK's double subtraction: `dpsub` returns
  7.0 for 1.0 - 2.0, and `pow` fails with it. `func_00153CC8` then fills the memory
  power table with 0 and INT_MAX instead of 25, 24, 23 and so on. 7500 random
  double operations and the table are right once the branches are corrected.
- **LWU sign-extends.** `instruction_translator.cpp:196` emits `SET_GPR_U32`.
  The EE zero-extends. Packet writers that store such a value as 64 bits get a
  wrong upper half.
- Division by zero takes its sign from the numerator only. The EE uses both.
- The MPEG stubs write to fixed addresses from another game (`MPEG.cpp`, 0x1717BC
  and 0x171800). In EVA2 those are code in `func_001716B0`. Recompiled and native
  code do not read it back.

The comparison links corrected copies of the affected generated functions
(`corrected_functions` in `tools/native_compare.py`). Sign branches are corrected
only in library code, since the game tests 32-bit values. The live port still has
all of these errors. Native code calls the same library, so fix the branches
in PS2Recomp before comparing live behavior.
