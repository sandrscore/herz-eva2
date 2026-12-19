# EVA2 native PC port

The matching game source now also builds as a native x86-64 module that runs
inside PS2Recomp's address space. It is checked function by function against the
recompiled game, and the live game can run it behind a switch that is off by
default; see "Native module" and "Live game". The next milestone is replaying
more of the game natively (saves, battles, every mode). Keep the matching PS2 build as a reference and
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
4. **Integrate gameplay incrementally (in progress).** The live game loads the
   module and takes a list of functions, off by default. One New Game route is
   compared; see "Live game". Still to replay: save round trips, battles, the
   other overlays and long sessions. Recompiled code makes tail calls as direct
   C++ calls that bypass the function table, so some callers still reach the
   recompiled copy; that is safe but limits coverage.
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
- **Scheduling.** Recompiled code returns to the EE scheduler when an event or
  time slice is due. Native code counts a guest-time budget down instead: one unit
  (8 cycles) per function entry and four per loop pass or `goto`. When it runs out,
  `eva2_checkpoint` charges the time and yields if the scheduler asks. Without
  this, a loop that waits for an interrupt would hang. All state of a suspended
  native call is on the guest stack, so thread switches and hhtask's context
  switch work. Native code is charged less guest time than the PS2 needed, so
  loads finish a few frames earlier and slowdowns shrink.
- **Addresses.** As in recompiled code, RAM repeats every 32 MB outside hardware
  ranges. The game depends on it: `func_00128F98` keeps a structure at 0x70004000,
  just past the scratchpad.
- **Left recompiled.** Functions with MIPS assembly, functions that touch hardware
  registers (also the pointer users listed in `HARDWARE_POINTERS`), callers of setjmp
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

2026-12-18: 3723 of the game's 3782 functions build natively, 57 stay recompiled.
3531 can be called from the harness. The others are variadic, take structures by
value, or have no recompiled entry point. Three RAM snapshots were used, with 12
generated cases per function for the first and 8 for the others:

| | Functions |
|---|---|
| Equal in every usable case | 3450 |
| Differ in at least one case | 51 |
| No usable case | 30 |

In cases, 66242 of 71506 are equal, 4894 are unusable and 370 differ. 22 to 29
functions per snapshot crash or time out the test process and have no result there.

An earlier run had 41 differing functions. The rest became usable when RAM was
repeated every 32 MB as in recompiled code. Of those only `func_001225F8` (the
draw pass, a division by zero in a singular camera matrix) was traced.

The first 41 were examined by hand, except that related ones were judged from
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

### Live game

PS2Recomp builds the loader from this checkout (`PS2X_EVA2_DECOMP_DIR`, default
`../eva2-decomp`) and reads `build/native/` at run time. After editing game source,
run `tools/native_build.py`; the port itself only needs a rebuild after changes to
`native/runtime/`. Increase `INTERFACE` in both places if they no longer fit together.

| Variable | Use |
|---|---|
| `PS2X_EVA2_NATIVE` | Unset or `0`: off. `all`, or a list of names, addresses and ranges; a leading `-` excludes, later items win: `all,-0x111000-0x113000,hhTaskSleep` |
| `PS2X_EVA2_NATIVE_DIR` | Folder with another `game.elf` and `game.tsv` |
| `PS2X_EVA2_NATIVE_REPORT` | File for call counts from recompiled into native code |
| `PS2X_EVA2_NATIVE_FROM` | VBlank at which native code turns on, so that two runs share a starting state |
| `PS2X_EVA2_STATE_DUMP` | `DIR:VBLANK,...` writes guest RAM, native or not |
| `PS2X_PAD_REPLAY_SYNC` | `rand()` trace of a reference run. `PS2X_PAD_REPLAY` then follows that run's count of random numbers instead of VBlanks, and the log names the first two numbers in a row that differ |

The launcher has it as Diagnostics, "Native game code". If the module is missing,
stale or the list is wrong, the log says why and the whole game runs recompiled.
With `all`, 3718 functions are native. Functions that the runtime's widescreen,
word wrap and ASCII features replace or inspect stay recompiled (`kInspected` in
`eva2_native.cpp`). A crash in native code prints the function and guest address.
To find a bad function, halve address ranges with the list.

#### Results (2026-12-18)

New Game from the title through the opening scenes to the first battle map, same
pad script with and without native code, 275 s each on the development PC:

- No crash, hang or assert at 4:3 or 16:9. Both ran at 60 VBlanks/s throughout.
- The random number stream has the same length and values (42,002 logged draws and
  4,672 by the model renderer). It is shifted by 2 to 4 frames where loads end sooner.
- Title, text cards, HUD, portraits and dialogue look the same in pictures.
  The start square on the first battle map is random and depends on timing:
  recompiled runs with inputs 0, 3, 7 and 12 ticks later also differ from each other.
- EE thread busy time on the battle map fell from 119 to 106 ms per second at
  4:3, and from 123 to 116 at 16:9 (one run each; VU and GS work is unchanged).

Saving, loading, free roam and the tutorial battle, 2026-12-18, replayed on the
Vulkan renderer (recordings do not stay in step on OpenGL). Except where noted,
these ran before the float fix below:

- **Save.** From the Tokyo-3 map to a new FILE 11, native from VBlank 2400: the save
  is byte-identical to the recompiled one. Native from boot it differed in 31 of
  421,608 bytes. Two recompiled saves with inputs a few frames apart differ in the
  same tables. Repeated with the float fix, native from 2400: all 50 card files and
  56,460 random numbers equal the recompiled run's.
- **Load.** Recompiled and native code each loaded the save made by either. All four
  put the saved 421,608 bytes into RAM exactly and left the card unchanged. With the float fix one native load
  reached "Loading complete" without errors, but its RAM was not compared (the dump
  came too early).
- **Free roam.** A recorded session ran natively from boot without a crash. A
  scripted walk into Misato's apartment took the same path with the same clock and
  menus. The pictures showed stray slivers on Shinji (see the float fault below).
  With the fix they are gone.
- **Tutorial battle: not equal yet.** Four minutes of battle ran without a crash or
  assert, but Unit-01 lost and the credits played in all three native runs (from
  VBlank 3700 before and after the float fix, from 7000 after it). The one
  recompiled run wins, as the recording did. The float fix does not matter here: the
  runs before and after it start the first five battle scenes at the same random
  numbers. Native from 3700, the first scene is as long as in the reference (379
  random numbers) but starts 164 sooner, at draw 33407. Native from 7000, the second
  starts 274 sooner, at 34316. Every later roll then differs. Loads that end sooner would explain it,
  but that is not shown to be the cause. Missing control: recompiled runs with
  shifted inputs, to see whether the battle is lost there too.

Not tested: a won battle, the other overlays, sessions over eight minutes, the
Steam Deck.

A float fault also got past the comparison, because its generated memory held no
such values. Unused motion keys are filled with 0xFFFFFFFF. The EE reads a large
negative number, which `t = 0` cancels. x86 reads a quiet NaN, which spreads
without trapping, so `func_00125F08` set NaN scales. Sums, differences and products
now test their result for exponent 255 and redo it as PS2Recomp does
(`ee_arithmetic` in the builder, `module_lib.S`). `native_compare.py --extreme`
generates such floats.

With the fix, the apartment snapshot (12 cases) gives 3455 equal functions instead of
3450, 36 differing instead of 40, and none newly differing. `--extreme` adds three:
`func_00127BB0`, `func_00132DC8` and `func_0012FD48`, all given NaN or infinity as
input. They are not traced. The other two snapshots were not rerun.

Two other faults showed up only in the live game, because the function comparison stops at
system calls. A library function declared without parameters got only eight
arguments, and `func_00191D20` (texture registers) takes nine: every 2D image vanished
while state and random numbers still matched, so also compare pictures. Calls to
overlay code at 0x1F00000 jumped into guest data. The third, a CD queue fault,
was in the runtime (see "Findings in PS2Recomp").

#### Next steps

1. Explain the lost battle: replay `V0`'s recording recompiled with inputs a few
   ticks later. If that also loses, it is timing; otherwise bisect native ranges with
   `PS2X_EVA2_NATIVE_FROM=3700`, checking the random number at which the first battle
   scene starts (33571 in the reference).
2. Run the shoulder and PCSX2 snapshots again, with and without `--extreme`, and trace
   the three functions above.
3. Compare RAM after a native load with the float fix.

Scripts and runs are in `../PS2Recomp/out/native-live-01/boot/`: `vk.sh` (one run on
Vulkan), `battle.sh NAME VBLANK`, `spike.py` (bisects the sliver by picture), `al.py`
and `cr.py` (compare random numbers), `dd.py` (compares RAM dumps). `rep/V0` is the
recompiled battle, `rep/V1` to `V3` the native ones.

### Known differences from the EE

Check these first if live behavior differs.

- Quotients and square roots of a float with exponent 255 stay NaN or infinity until
  the next sum or product, as in PS2Recomp.
- Negative float to unsigned 64-bit conversion differs (only the GS LOD bias
  setter `func_0010BB80`, which has no callers in C).
- LQ and SQ ignore the low four address bits. SSE faults on them instead.
- Single precision rounds to nearest, as PS2Recomp does. EE hardware truncates.
- An int returned without a value is undefined in both versions and can differ.
- INT_MIN / -1 is treated as a division by zero.

### Findings in PS2Recomp

Fixed in that checkout on 2026-12-18, uncommitted there, and the game code
regenerated:

- **Sign branches tested 32 bits.** BLTZ, BGEZ, BLEZ, BGTZ and their likely and
  link forms test all 64. This broke the SDK's double subtraction (`dpsub`
  returned 7.0 for 1.0 - 2.0) and `pow`, so `func_00153CC8` filled the memory power
  table with 0 and INT_MAX instead of 25, 24, 23 and so on.
- **LWU sign-extended.** Packet writers that store such a value as 64 bits got a
  wrong upper half.

`tools/fix_sign_branches_and_lwu.py` there applies the same edit to generated
files in place. Run it after adopting overlay code generated before the fix. The
comparison used to link corrected copies of these functions. It now uses the
generated code as it is, so builds older than the fix show false differences.

- **CD reads could look finished early.** The runtime serves the game's two-slot
  read queue itself, but only cleared the busy word and never moved
  `D_00219838` to the next slot as `func_00107A30` does. `func_00107A18` then polled
  the wrong slot for every second read. Recompiled code usually won that race.
  Native code lost it and jumped to the title overlay before it was loaded. Fixed in
  `ps2xIOP/src/modules/eva2_sif.cpp`, which also affects the recompiled game.

Not changed:

- Division by zero takes its sign from the numerator only. The EE uses both.
- The MPEG stubs write to fixed addresses from another game (`MPEG.cpp`, 0x1717BC
  and 0x171800). In EVA2 those are code in `func_001716B0`. Recompiled and native
  code do not read it back.
