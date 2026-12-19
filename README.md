# eva2-decomp

Matching decompilation of Shin Seiki Evangelion 2 (SLPS-25299), main ELF. Local only, never pushed.
The game ELF is symlinked as `eva2.elf` (gitignored); generated assembly (`asm/`) and all
toolchains (`tools/compilers`, `tools/bin`, `.venv`) are not committed.

## Native PC port

The [desktop roadmap](notes/NATIVE_PORT.md) targets standalone Windows and Linux
builds. The [standalone desktop](notes/NATIVE_PORT.md#standalone-desktop)
can browse a folder-format memory card, load a save, display portraits from
SAVE.HAR and run the clock in memory. Full gameplay still needs PS2Recomp.
On Linux, `make -f native/Makefile test` runs standalone tests of
task scheduling, keyboard and gamepad input, and money routines. Install
GCC, glibc, pkg-config, zlib and SDL3 development files or use the ps2dev container.
Try the standalone input monitor without a game image or PS2Recomp.

```sh
distrobox enter ps2dev -- make -f native/Makefile input-monitor
distrobox enter ps2dev -- build/native/input-monitor
```

F1 and F2 select ports. F3 opens the stick settings menu. Escape closes the window. See the
[control mappings](notes/NATIVE_PORT.md#desktop-input).

The full game currently runs inside PS2Recomp. `tools/native_build.py` builds
the game source as a native module and `tools/native_compare.py` checks it against the
recompiled game. `PS2X_EVA2_NATIVE=all` runs it in the live PS2Recomp game (off by default).

## Build

```sh
.venv/bin/python configure.py --split   # objcopy ROM image, splat split, write build.ninja
tools/ok.sh                             # rebuild and check the full ROM image, prints "BUILD OK"
.venv/bin/python tools/progress.py      # functions/bytes in C
```

`configure.py` without `--split` only regenerates `build.ninja`. After changing the TU map
(`config/c_files.txt`, `config/manual_tus.txt`), run `.venv/bin/python tools/split.py` followed by
`.venv/bin/python configure.py --split`.

## How the build works

| Piece | What it does |
|---|---|
| `eva2.yaml` | splat config; TU subsegments between `# BEGIN TU` markers are written by `tools/split.py` |
| `tools/split.py` | per-TU `.text`/`.rodata` split (see notes/BUILD.md); `--rescan` refreshes the cached function/ref scan |
| `config/c_files.txt` | TUs built from C. `name` = whole file in C; `name text` = mixed C + `INCLUDE_ASM` |
| `config/manual_tus.txt` | splits the automatic rules cannot see (e.g. Sony HiG library, other compiler) |
| `config/undefined_syms.txt` | symbols now emitted by C but still referenced by assembly |
| `tools/cc.sh` | original EE compiler + its own assembler; Shift-JIS escaping; original `__FILE__` paths |
| `tools/as.sh` | splat `.s` → Shift-JIS → modern decompals `as` |
| `tools/match.py` | single-function byte matcher with `NON_MATCHING` enabled |
| `tools/ok.sh` | removes the previous success marker and verifies the rebuilt ROM image before a commit |

## Converting a function

1. Add the TU to `config/c_files.txt` as `name text`, run `tools/split.py`, `configure.py --split`.
   splat writes `src/<name>.c` with one `INCLUDE_ASM` per function and migrates each function's
   rodata into its `.s`; `configure.py` drops the common-header block (it comes from `include/common.h`).
2. Replace the `INCLUDE_ASM(...)` line with C. Iterate with
   `.venv/bin/python tools/match.py src/<name>.c FUNC`. Keep a near-match in a
   `NON_MATCHING` guard with the original assembly fallback and a short note about the difference.
3. If the C emits string literals that other, still-assembly functions reference, remove their
   `INCLUDE_RODATA` lines and add the symbols to `config/undefined_syms.txt`.
4. Run `tools/ok.sh` and confirm it prints `BUILD OK` before committing.

Compilers: game code `ee-gcc2.96` (`-O2 -G0`); the Sony HiG library `ee-gcc2.9-991111-01`
(per-file override in `config/manual_tus.txt`).

See `notes/SPIKE.md` (compiler identification, matching sample) and `notes/BUILD.md` (layout findings).
