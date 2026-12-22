# EVA2 native PC port

Our goal is a standalone desktop game for Windows and Linux, built from the
matching C source, with faithful gameplay, smooth frame pacing and editable
game data. Keep both the matching PS2 image and the selectable recompiled
path as references. Steam Deck testing and device-specific performance work
are outside this roadmap.

The current Linux x86-64 module runs inside PS2Recomp. It can replace most
main ELF game functions, but still needs the runtime, generated code, guest
memory and overlays. Function counts measure compilation coverage only.
The [standalone desktop](#standalone-desktop) runs a read-only save browser
and the game clock on Linux and Windows x64. See [Next steps](#next-steps).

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

## Desktop roadmap

1. **Grow the standalone desktop build (current).** Run game code directly
   on the host, starting with task scheduling, controller input and the game
   loop. Introduce desktop services for files, saves, audio and graphics as
   their callers come over. Keep host pointers out of on-disc and save data.
   Keep simulation updates independent of display refresh.
2. **Remove generated dependencies.** Use the module inventory to identify
   reachable SDK routines, overlays, hardware access and callbacks. Replace
   them along a playable route. Reuse tested runtime components through
   portable interfaces. Verify a full session with no generated game code.
3. **Ship Windows and Linux builds.** Isolate host-specific context switching
   and memory management. Build from a clean checkout with user-supplied
   assets and no sibling repository. Verify controller and keyboard behavior,
   save interchange, scenario transitions and longer sessions on both hosts.
4. **Profile and modernize rendering.** Measure desktop frame times in heavy
   battles. Reuse Vulkan and VU1 replay fixtures. Replace expensive VU, DMA
   and packet paths incrementally where measurements justify it. Compare
   pictures and keep gameplay readbacks exact. Decouple display refresh from
   simulation. Test resolution and widescreen changes separately.
5. **Support mods.** Name structures and document data formats as they are
   recovered. Provide editable dialogue, character and AI data, asset
   overrides and settings. Keep intentional gameplay changes independently
   selectable and verify the original behavior with mods disabled.

Validate throughout against the original game and matching source. Use
PCSX2 and PS2Recomp for comparison when useful. Compare mechanics under
equivalent starting conditions, responsiveness during manual play and
state at known events. Recordings are optional smoke tests for crashes
and broad progression. Draw indices, frame-perfect replay alignment and a
particular battle outcome are outside the acceptance criteria. Investigate
timing differences when they cause an independently reproducible issue.

Run `tools/ok.sh` for every decomp commit. Keep generated reports and
host executables under build/. Keep PS2Recomp changes in its own checkout
and follow the owner's local commit restrictions.

## Standalone desktop

### Handoff on 2026-12-19

Build from the repository root. Linux requires GCC, glibc, pkg-config,
SDL3 and zlib development files. The following example uses the local
copied card and extracted disc. Substitute your own paths as needed.

```sh
distrobox enter ps2dev -- make -f native/Makefile test desktop
distrobox enter ps2dev -- build/native/eva2-desktop build/native-audit/load02/mc0 ../eva2-deck/disc_data/GAME/SAVE.HAR
```

The first argument is a folder containing BISLPS-25299-01 through -11
directories with like-named files. Empty slots are fine. Omit SAVE.HAR
to run without portraits. Up and Down select, Enter or Circle loads,
Space or Start toggles the clock, Backspace or Cross returns or exits.
Escape closes the program. The clock starts paused. All changes stay in RAM.

For Windows x64, set MINGW_CC to the LLVM-MinGW x86_64-w64-mingw32-clang
executable, SDL3_DIR to the SDL3 MinGW x64 directory containing include,
lib and bin, and MINIZ_DIR to the directory containing miniz_tinfl.c and
its headers. Run these commands from the repository root.

```sh
python3 tools/desktop_windows.py
build/windows/eva2-desktop.exe CARD_DIRECTORY GAME/SAVE.HAR
```

Keep SDL3.dll beside the executable. The script limits public functions in
mixed game and SDK units in temporary LLVM IR so the compiler can remove
unused EE code before COFF linking. Add newly required functions to EXPORTS.
Linux uses linker section garbage collection. Neither desktop build links
PS2Recomp or requires the original ELF.

For a headless check set SDL_VIDEODRIVER=dummy and put `--smoke` before the
card directory. This selects the first available file, loads it and returns
to the picker. It requires all 16 portraits when given an archive.
The normal interactive run allows missing portraits.

### What runs

- The desktop branches of cdfile.c 0x106950 and gmmain.c 0x15C348 drive
  frame updates, tasks and mode changes. SDL pumps once per tick at a
  nominal 60 Hz. Mode transitions retain the four four-tick waits.
  Hardware synchronization, object updates and audio are still bypassed.
- Desktop handlers stand in for the overlays. The slot picker uses choose.c.
  saveload.c 0x17E950 checks size and magic on a 0x66EE8-byte game state.
  TITLE.BIN at 0x1F0013C calls 0x17F688 and selects mode 4 for kind 3,
  otherwise mode 2. The table at 0x1DC338 identifies ending and free roam.
  Both lead to a state viewer here. Neither overlay runs on the desktop yet.
- gmsave.c owns the clock and timers. The host resets timer callbacks on
  each load and copies the interval from offset 0x50C94. The original strict
  comparison advances a minute after 61 active ticks for interval 60.
  Scenario-cleared saves remain paused. No NPC or event simulation runs.
- archive.c uses HiG name lookup, raw deflate and indexed PSMT8 HGPT
  decoding. All 16 SAVE.HAR portraits matched the local Python decoder.

### Verification

Linux tests and the undefined-behavior sanitizer build passed. All eight
copied card files loaded with every byte intact. The Windows x64 scheduler,
input, archive and session tests and desktop smoke check passed under Wine.
Session tests cover bad size and magic, short reads, mode history, midnight,
pause, timer callbacks and reloading an unchanged file. Real Windows and
physical controllers remain unverified. The matching build passed. The
Linux module ELF and manifest matched the pre-loop copies byte for byte.
All 12 callable helpers in the focused apartment snapshot check matched.

## Standalone tasks (2026-12-19)

Run `make -f native/Makefile test` on Linux with GCC, glibc, pkg-config
and SDL3 and zlib development files. This needs
neither the original executable nor PS2Recomp. For the scheduler alone use
`test-tasks`. The same target passes with
`CFLAGS="-fsanitize=undefined -fno-sanitize-recover=all"`.

`native/desktop/tasks.c` builds the scheduler section of `src/hahig/hhtask.c`
with `EVA2_DESKTOP_TASKS`. The game maintains the priority list, free slots,
sleep counts and scratch reservations. In place of EE register saves the
Linux backend uses ucontext on a single game thread with a separate 256 KiB
host stack per slot. Windows uses fibers and respects threads that are
already fibers. Call desktop_tasks_shutdown() on the game thread when
finished to release the contexts. Task handles are opaque. The structures use host
pointers and must stay separate from guest RAM. The task debug page and EE
cache flush are disabled here.

Call `desktop_tasks_init()` before creating tasks and `func_00137250()` once
per simulation frame. Use `hhTaskKill` to cancel another task. Returning
from an entry or calling `func_00137630` ends the current task. The desktop
path retains the next runnable candidate before the free list reuses the
link. The tests cover equal priority ordering, nested yields, sleep,
suspend and wake, exit, cancellation and 100 passes through all 32 slots.
They also run the real `func_0015C5D0` controller wait from `src/gmmain.c`
with scripted device responses for connection and timeout.

The full game still runs in the separate PS2Recomp module. Its ELF and
manifest were byte-identical before and after the desktop scheduler change.
All 74 comparison cases for eight existing task helpers matched. These
checks cover the module, while the standalone tests exercise host switching.

## Desktop input

```sh
distrobox enter ps2dev -- make -f native/Makefile test-input input-monitor
distrobox enter ps2dev -- build/native/input-monitor
```

The monitor runs the standalone scheduler at 60 ticks per second. F1 and F2
select the displayed port. Escape closes the window. F3 or gamepad Start
opens a stick-mode selector. Navigate with port 1, use Circle to apply or
Cross to cancel. The setting applies to both ports for the session.

The selector runs the original `func_0014DDF8` from `src/choose.c` as a
HiG task. It owns repeat, wrapping, confirmation, cancellation and restoring
the previous pad mode. SDL draws the choice records using diagnostic text.
The settings and labels are specific to this monitor. Original window art,
fonts and menu sounds are outside this build.

For a headless check
use `SDL_VIDEODRIVER=dummy build/native/input-monitor --smoke` inside
the build environment.

| Keyboard | Game input |
|---|---|
| Arrows | D-pad |
| WASD | Left stick |
| Keypad 4, 6, 8, 2 | Right stick |
| Enter, Backspace | Circle, Cross |
| I, J | Triangle, Square |
| Q, E | L1, R1 |
| 1, 3 | L2, R2 |
| Left and right Shift | L3, R3 |
| Space, Tab | Start, Select |

SDL gamepads use physical button positions. The keyboard shares port 1
with the first gamepad and keeps it connected when that pad is removed.
The monitor enables left stick as D-pad. The adapter latches digital
presses between ticks, clears keyboard state on focus loss and maps the
full signed axis range to 0–255. Rumble is disabled.

After SDL initialization call `desktop_input_init(true)`, forward SDL
events to `desktop_input_event` and call `desktop_input_step` once before
each task frame. Close with `desktop_input_close` before SDL shutdown.
The adapter initializes the two pad records and guard words, supplies
type 7 packets and uses the original stick calibration table. The port
state machine and button globals come from `src/debug.c`. The original
`src/pad.c` processes sticks, edges and repeats. The connection check
in `src/gmmain.c` runs as a task.

`test-input` uses synthetic keyboard events and two SDL virtual gamepads.
It covers hotplugging, independent ports, all 256 horizontal axis values,
trigger buttons, focus loss, short taps and repeat timing observed by a
scheduled task. Menu tests cover wrap, apply and cancel. It also passed with undefined-behavior sanitization.
Physical controller testing and validation on Windows hardware remain open.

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
- **Mode overlays.** TITLE has a native module. FREE, BATTLE, ENDING and MINI
  do not yet and are called through the runtime. See “Overlay modules”.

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

Before the archive loader change, 3723 of the game's 3782 functions built natively, 57 stayed recompiled.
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

Not traced to a cause: `func_0012A5B0`,
`func_00112558` and `func_001713D8` (one snapshot), each in a few cases with
generated pointers or values.

### Overlay modules (2026-12-22)

The builder makes one module per mode overlay in `OVERLAYS` (native_build.py),
now only TITLE: `title.elf`, `title.tsv` and the report `title.txt`. All 78
functions are native. To add another, give its file and a free module base (up to
0x42000000; the game is at 0x40000000).

- All overlays use guest address 0x1F00000, so each module has its own base and
  they can stay loaded together. `find()` in bridge.cpp picks the one whose first
  64 bytes are in guest RAM, as the runtime's own dispatcher does.
- Overlay pages also hold data, so there are no jumps at the guest addresses.
  Calls between an overlay's functions use a 16-byte stub per function in the
  module, set to the native or the recompiled version. Calls to the game go to
  its stubs as before. Function pointers into an overlay go through the bridge,
  which is slower. That may matter for FREE and BATTLE.
- `eva2_native::loadOverlay()` loads a module after `load()`. PS2Recomp's
  `eva2_native.cpp` does not call it yet, so a live game still runs TITLE
  recompiled. The standalone desktop build does not use it either.

```sh
distrobox enter ps2dev -- python3 tools/native_compare.py --overlay title --ram RDRAM.bin
```

The RAM image must have the overlay loaded. The apartment snapshot does.
`--tag` and `--module` let runs share a build and test a modified module.
With 12 cases, 78 of 78 functions match in three snapshots
(`live-entry-verification-02`, `live-discovery-01` and the boot dump
`L2/ram-1700.bin`) and 77 in the apartment snapshot, where
`func_title_01F02778` gets index -2 and prints from an invalid string pointer.
As a control, a module whose `func_title_01F00AA0` returns at once is reported for
that function only. About a quarter of the cases, including the menu loops and
the entry, stop at the first system call, so a live run is still needed.

`func_00139C88` and `func_00184D48` in the game sometimes report "worker status 9"
(the 20-second limit). The previous harness does the same.

### Archive loaders (2026-12-18)

The archive change raised the build count to 3729. Texture, object and motion IDs
use high bytes 0x10, 0x11 and 0x12, overlapping the EE hardware address
range. `ARCHIVE_IDS` admits the reviewed immediate operations in six file
lookup and enumeration functions. Register loads from those addresses
and stores to them still fall back. Test with
`.venv/bin/python -m unittest native.tests.test_native_build`.

Using `live-apartment-callback-verification-61/rdram.bin` under the sibling
`eva2_export/evidence/gameplay-frontier-01/`, four generated cases gave
10,440 equal, 458 unusable and 43 different across 3,537 functions.
All 18 functions with differences reproduced the same counts on the
previous module. Repeating after the harness changes gave identical
per-function counts. Three workers returned no cases (status 9 for
0x136A40, 0x184C00 and 0x184D48 on both runs). All 24 new cases matched, but 12 stopped at assertions
and four stopped at system calls. Local reports are in
`build/native-audit/assets-comparison.tsv` and `baseline.tsv`.

The Vulkan replay in `build/native-audit/assets/` enabled the rebuilt
module at VBlank 3700. All 34,870 complete draws including callers and
renderer counts agreed with V2, including both scene starts. The bridge
recorded five entries into hhObjectGetByID and four into func_00127490.
Calls between native functions are invisible to that counter.

To test real file IDs in loaded HHArchive tables, use a snapshot with
both object and texture archives mounted.

```sh
RAM=../PS2Recomp/eva2_export/evidence/gameplay-frontier-01/live-pad-mode-world-controls-35/rdram.bin
distrobox enter ps2dev -- python3 tools/native_compare.py --ram "$RAM" --archive-ids --cases 12 --all --show 16
```

The harness takes distinct low 24-bit IDs in archive order and calls the
same two lookup functions from identical RAM. This mode leaves the
generated-argument buffer untouched. The default test stack ends at
0x1E00000 inside the range used by malloc. Object 0x900000 produced
different failures there, even with the previous native callees. The
archive probe now checks the 64 KiB below 0x1ED0000 is zero and uses it
as its stack. Both paths then hit the same assertion for this ID. It
does not count as a successful load.

The other 11 objects and 12 textures returned identical pointers. All 23
still differ under strict RAM comparison. In `build/native-audit/archive-owners.log`
every differing byte lies in a former HHMemBlock owner slot at +0x30
(0x404710, 0x4048D0 or 0x495CD0). The probe verified that both paths
put the block on the free list and the slot holds a pointer into the
test stack. HHMemBlk uses this slot as padding. The comparison preserves
these differences. A matching return does not establish that all future
uses of the assets are correct.

### DMA and VIF packet writers (2026-12-19)

The builder compiles 3735 functions. Six packet writers were excluded
because their data words look like MMIO addresses. `PACKET_WORDS` permits
reviewed immediate stores and tag construction. Hardware access stays
recompiled, as does `HahiGModelDraw` because the renderer identifies its
random draws by the EE return address.

```sh
RAM=../PS2Recomp/eva2_export/evidence/gameplay-frontier-01/live-apartment-callback-verification-61/rdram.bin
distrobox enter ps2dev -- python3 tools/native_compare.py --ram "$RAM" --packets --all
```

All 31 cases returned and matched, including both particle packet buffers,
trail and batch boundaries, textured and untextured primitives and regular
and skinned mesh batches. This mode fails if a case is missing, differs or
stops before returning. See `native/tests/packet_cases.inc` and the local
`build/native-audit/packet-fixtures.tsv`.

The separate four-case generated run (`packets-generated.tsv`) covered
3543 functions, with 10,455 equal, 459 unusable and 44 different cases.
Counts were unchanged for all 3537 previously tested functions. The new
line particle difference was a reference assertion versus a native fault.
Replaying the input generator gives `self->work = 0xC` for that object
(0x1E14000). The quad worker ended with status 9 and no results. Its four
work pointers were 0xF, 0xB, 0x8 and 0x1. None denotes valid particle
storage. Retain these results separately from the structured tests.

### What still needs generated code

After a native build, run `.venv/bin/python tools/native_audit.py --module build/native`.
The new `build/native-audit/fallbacks.tsv` lists the game's static exceptions to
`all` with their direct J/JAL sites. It reads the module manifest, builder report
and the sibling runtime's inspection list. The list fell from 67 to 61 after the archive change and to 55 after the packet change.

| Reason | Entries |
|---|---:|
| Hardware register constants or pointers flagged by the builder | 28 |
| EE assembly in game units | 15 |
| Task context save/restore and their setjmp callers | 4 |
| Startup assembly | 3 |
| Native code available but runtime inspects EE state | 5 |

The first four categories account for 50 entries without native code. Three startup and two
context-switch entries are outside the builder's 45 exclusions. The manifest
contains 3,785 entries below the library boundary including startup, so use
the manifest denominator when counting dispatch entries. The matching scan
reports 3,782 game functions. The separate `transfers.tsv` covers direct calls
to libraries and the overlay entry, not the code in the five PROG binaries.

`hhTaskTrans` has 176 direct sites, the RNG wrapper has 42. These counts indicate how many callers need compatibility. They do not
measure runtime frequency. The live calls report counts entry into native
code, the opposite direction. Before prioritizing replacements, count actual
fallback execution, including direct generated calls, and check whether each
flagged constant really accesses hardware. Keep the module available as a reference while the standalone build grows.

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
With `all`, 3730 functions are native. Functions that the runtime's widescreen,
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
  but that is not shown to be the cause. The shorter shifted control below tests the first
  two scenes. The eventual outcome with shifted inputs is still unknown.

Later runs reached post-battle free roam with a mid-battle switch and
with native code from boot (see below).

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

Rerun on 2026-12-22 after the decompilation was completed and the `.align 3`
workarounds were removed (apartment snapshot, 12 cases): 3543 functions tested,
3485 equal, 24 differing. `func_001055A0` faults and `func_001527F8` hangs in one
generated case each when native, as before. Against the run above, 17 functions improved and three got worse:

- `func_0016FDE8` and `func_0016FE28` now get past the archive load. The second
  stores the address of its local `Event` in a global, and the native frame has
  another size (0x50 bytes). Both already differed on 2026-12-19.
- `func_0012B4A8` was a fault in the test, fixed the same day. `func_0012A5F0`
  loads sqrt(2) relative to `gp`, and `compare.cpp` left `gp` at 0, so the
  recompiled side read 0. With `gp` set to 0x21D770 it matches, and so do
  `func_0012F550`: 3488 equal, 22 differing.

The `func_001055A0` fault comes from the generated input, not the native code.
The function prints a DMA transfer and ends its indent string with
`indent[depth] = 0`, checking only `depth < 15`; the original does the same
(`slti`, then `sb` to sp + depth). The test passed depth 0xC191BF41, so the store
goes to 0xC371BEA1, outside guest memory. In the game depth starts at 0 in
`func_001052C8` and only increases, so this cannot happen there.

Two other faults showed up only in the live game, because the function comparison stops at
system calls. A library function declared without parameters got only eight
arguments, and `func_00191D20` (texture registers) takes nine: every 2D image vanished
while state and random numbers still matched, so also compare pictures. Calls to
overlay code at 0x1F00000 jumped into guest data. The third, a CD queue fault,
was in the runtime (see "Findings in PS2Recomp").

#### Battle trace analysis (2026-12-18)

Compare the traces at the same transition, as well as by draw index.

```sh
R=../PS2Recomp/out/native-live-01/boot/rep
.venv/bin/python tools/native_replay.py --bursts-from 30597 "$R/V0/rand" \
    "$R/V2/rand" "$R/V3/rand" build/native-audit/sync-ref/rand
```

The trace omits renderer draws but counts them. A burst starts at the first
logged draw with an increased renderer count after an unchanged interval.
The first two bursts after index 30597 mark scene transitions on this route.
Check alignment on new routes before comparing totals. Indices are zero-based.
The wrapper caller comes from an EE stack slot and is unreliable for native
callers. In the caller column 0x1657EC identifies no specific function.
In the return address column it is the bridge resume address. Only the
main loop calls rand directly from native code with this module, so the
reader groups that address with the recompiled loop at 0x1069D4.

| Transition | Reference index | Native index | Main loop delta | Overlay delta |
|---|---:|---:|---:|---:|
| First, V1 and V2 enabled at 3700 | 33571 | 33407 | −30 | −134 |
| First, V3 enabled at 7000 | 33571 | 33571 | 0 | 0 |
| Second, V3 | 34590 | 34316 | −212 | −62 |

At index 30605 in V2, a wrapper draw replaces a main-loop draw while the
random value still agrees. The reference's next pair of wrapper draws comes
from the eye blink timer (`src/face.c`, 0x1626A0). The main loop calls rand
once per iteration (`src/cdfile.c`, 0x106950). V3 first differs in caller at
34051. In both comparisons the extra 16 renderer draws at the first unequal
value appear when the native scene has already started.

Before the first burst in V2, the battle overlay's 0x1F31770 returns drop
from 143 to 33, and 0x1F2FA88 and 0x1F2FAA8 each drop from 18 to 6.
Disassembly of PROG/BATTLE.BIN at base 0x1F00000 confirms all three call
the RNG wrapper. The first site conditionally appends to a list capped at
16 entries. The other two choose a list entry and test a random roll.
This accounts for the draw gap but does not establish why the lists or
the number of updates differ.

**Recompiled controls.** Two Vulkan runs with copied cards13 saves, the
recording and mods from `battle.sh`, native off, pad sync against V0/rand
and guest-visible pad recording. Both were forcibly stopped after about
35,000 logged draws (150 s hard limit). Only complete records count.
Evidence in `build/native-audit/` is local and ignored by git.

- `sync-ref/` matched V0 in caller, renderer count and value for all 35,097
  draws. The first two bursts also matched in VBlank.
- `shift3/` delayed every recorded transition at or after tick 3700 by three
  ticks before replay synchronization. The first caller changed at 31219.
  The first burst moved to **33407**, exactly V2's index. The gap from V0
  comprised 32 fewer main-loop draws and 132 fewer overlay draws. Values
  agreed with V2 until index 34711, where V2's second burst started. The
  shifted control's second burst started at 34719. Compare them with
  `tools/native_replay.py --bursts-from 30597 "$R/V2/rand" build/native-audit/shift3/rand`
  using Python.

Input timing alone can reproduce the first draw-index shift in recompiled
code. That index cannot identify a native bug by itself. The distribution of
calls differs, and neither control reached the battle outcome.

**Native input controls.** Compare the latest recorded pad state at the
VBlank of each main-loop RNG draw. The two logs cannot order events within
one VBlank. A matching sample does not guarantee the same input was consumed
by a particular task.

```sh
D=build/native-audit
.venv/bin/python tools/native_replay.py --bursts-from 30597 --pad-loops 3000 5800 \
    "$D/sync-ref/rand" "$D/assets/rand" "$D/battle5300/rand"
```

- `early3/` used the previous module from 3700 and advanced the recording
  by three ticks from tick 4000. The first burst moved to 33699. A fixed
  three-tick offset in either direction does not restore the reference.
- `assets/` used the new module from 3700 with original inputs. Of 2800
  samples, 19 differed, one in buttons. At loop 3354 the reference had
  pressed 0x20 in the high byte by VBlank 4068. Native reached that loop
  at 4058 and logged the press at 4059. All samples from 4500 through
  5799 matched, including the cable menu sequence.
- `battle5300/` used the new module after the early dialogue, starting
  at 5300. All 2800 samples matched. Caller and value agree through
  draw 33569. The overlay then calls 0x10CC00 with argument 3 at
  0x1F26E98, returning to 0x1F26EA0. Reference uses draw 33570 at tick
  6958. Native makes three extra main-loop draws first, using draw 33573
  at tick 6963. The first burst is at 33574, the second at 34316, and
  credits follow. The runner reached the 405-second limit. Capture was
  interrupted and resumed for the credits (`end-001.jpg`).

**Post-battle progression with native code from VBlank 11900.**
`build/native-audit/battle11900/` used V0 synchronization, the original
pad recording and copied cards. Recompiled code ran through the opening
attacks. The runner logged 3724 native functions enabled at 11900.
The battle overlay itself still runs as generated code.

- The next two renderer bursts began at the reference indices 38336 and
  38856, both two VBlanks later. The first different logged value was at
  index 40514. Frames 038–043 show reactivation, sync 100 and the Berserk
  message. The window capture then stayed on that image. The damage report
  and next episode have no reliable visual confirmation from this run.
- The trace shows a return to 0x1F760E0 at tick 23272, compared with
  23047 in V0 and no such return in V1–V3 or battle5300. In PROG/FREE.BIN,
  offset 0x760D8 calls the RNG wrapper at 0x10CC00. The corresponding bytes
  in BATTLE.BIN are text. The other three PROG files end before this offset.
  This identifies the transition into the free-roam overlay.
- The call report also records 2478 bridge entries to the character lookup
  0x1596F8 and 15312 to 0x1811F0, both absent in battle5300. The runner
  stopped on its 405-second timer. This verifies progression on a mixed run.
  It does not establish a win with native code enabled throughout.

#### Native from boot (2026-12-19)

The desktop Vulkan replay used the winning recording, copied cards13,
V0 synchronization, `PS2X_EVA2_NATIVE=all` and `PS2X_EVA2_NATIVE_FROM=0`.
The battle and free-roam overlays remain generated. No input offset or
outcome override was applied.

```sh
R=../PS2Recomp/out/native-live-01/boot/rep
D=build/native-audit
.venv/bin/python tools/native_replay.py --require-post-battle --bursts-from 30597 \
    "$R/V0/rand" "$D/boot01/rand" "$D/boot02/rand" "$D/battle11900/rand"
```

The check looks for wrapper calls from 0x1F31770 followed by 0x1F760E0
on this recording. It rejects the losing `battle5300` trace. Check the
window too, since a trace alone cannot validate the picture.

- `boot01` (3724 enabled) reached these markers at ticks 11907 and 23520.
  Frames 117, 130 and 135 show the hospital report, Episode 1 end save
  and the next scene. The runner stopped at 405 seconds. The first
  different random value from V0 was at index 28762, before battle.
  The first battle renderer burst started at 33334 versus 33571 in V0.
  Progression therefore does not require an identical draw sequence.

- `boot02` (3730 enabled) reached these markers at 11286 and 23353
  without calling 0x1F58EA8. The window capture froze during the opening,
  so only the trace establishes progression here. The runner completed
  405 seconds and recorded 1,073,225 bridge calls to the newly native
  DMA writer 0x1099D8.

**Dialogue and replay timing.** The player saw dialogue linger in boot02.
Berserk can win the battle automatically after enough damage, so a win
alone gives little information about input timing. Use the original
recording to compare guest-visible button presses.

```sh
PAD=../PS2Recomp/eva2_export/evidence/claude-vulkan-live-01/deck-return-13/raw/results/vulkan-vulkan-20261029-090743-76067.pad
.venv/bin/python tools/native_replay.py --buttons "$PAD" "$R/V0/rand" "$D/boot01/rand" "$D/boot02/rand"
```

Both runs match the first 76 Cross/Circle press identities. Press 17
moved from tick 6408 to 6409, then press 18 from 7593 to 7896. In boot02
the 303-tick delay persisted through the long pause from 14461 to 16557
(source 14158 to 16254). Boot01 drifted further to about 470 ticks.
V0 window samples 74–78 show the same line over 12 seconds and 81–90
over 27 seconds. Boot01 samples 75–83 are byte-identical map captures
and boot02 samples are stale. These logs cannot establish which
press each dialogue accepted or how long a particular line stayed up.
The replay clock follows draw count even after the values diverge.
At draw 33800 the boot02 tick trails V0 by 303, at 35000 it leads by
two. A fixed correction would misalign other scenes.

#### Save load verification

Capture RAM while the loading-complete dialog is visible, before resuming
simulation. Pass the original card pair, the replay's separate copies, the
dump and the source save path to the checker.

```sh
B=../PS2Recomp/out/native-live-01/boot
.venv/bin/python tools/native_load_check.py "$B/cardsA" "$B/rep/LA0" \
    "$B/dump/LA0/ram-1700.bin" mc0/BISLPS-25299-11/BISLPS-25299-11
```

The checker compares the entire save at D_00333A30 (0x66EE8 bytes in
`src/saveload.c`) and every file on both cards. LA0 and LA1 with cardsA
and LB0 and LB1 with cardsB all passed, including 50 unchanged files per
run. It rejected the early L2 dump with 143,281 differing bytes.

The current build passed on `build/native-audit/load02/ram-1771.bin`
with cardsA, l.pad, LA0 synchronization and 3727 native functions
(three further hooks). Frame 059 shows “Loading complete”. All 421,608
bytes matched and all 50 files were unchanged. The earlier `load01`
sample at 2110 followed the dismissal at tick 1871 and differed by 35
bytes. Keep the capture inside the dialog.

#### Next steps

1. Follow the loaded-save route into FREE.BIN. Start at 0x1F00000,
   inspect initialization at 0x1F1E5C0 and 0x1F1FA18 and identify
   dependencies before enabling the first world update. The entry checks
   previous mode at 0x1F00040. A load from title has previous mode 1.
   Keep the browser as a test fixture. Verify one real game-state change
   in a copied save and a clean return to the picker.
2. Trace the title options application at 0x1F0042C into option.c
   0x17C3F8 and connect supported settings to desktop services. Keep timer
   callbacks and other host pointers outside save data.
3. Exercise the build on real Windows and with physical controllers when
   available. Continue toward playable desktop scenes without requiring
   a specific recorded battle outcome.

#### Historical replay evidence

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
