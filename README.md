# eva2-decomp

Matching decompilation of Shin Seiki Evangelion 2 (SLPS-25299), main ELF. Local only, never pushed.
The game ELF is symlinked as `eva2.elf` (gitignored); generated assembly (`asm/`) and all
toolchains (`tools/compilers`, `tools/bin`, `.venv`) are not committed.

## Build

```sh
.venv/bin/python configure.py --split   # objcopy ROM image, splat split, write build.ninja
.venv/bin/ninja                         # build/eva2.elf -> build/eva2.z, prints "OK: matches"
.venv/bin/python tools/progress.py      # functions/bytes in C
```

`configure.py` without `--split` only regenerates `build.ninja`. After changing the TU map
(`config/c_files.txt`, `config/manual_tus.txt`) run `tools/split.py` and then `configure.py --split`.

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
| `tools/match.py` | single-function byte matcher, useful before wiring a function into the build |

## Converting a function

1. Add the TU to `config/c_files.txt` as `name text`, run `tools/split.py`, `configure.py --split`.
   splat writes `src/<name>.c` with one `INCLUDE_ASM` per function and migrates each function's
   rodata into its `.s`; `configure.py` drops the common-header block (it comes from `include/common.h`).
2. Replace the `INCLUDE_ASM(...)` line with C (`tools/match.py` helps iterate on one function).
3. If the C emits string literals that other, still-assembly functions reference, remove their
   `INCLUDE_RODATA` lines and add the symbols to `config/undefined_syms.txt`.
4. `.venv/bin/ninja` must print `OK: matches`.

Compilers: game code `ee-gcc2.96` (`-O2 -G0`); the Sony HiG library `ee-gcc2.9-991111-01`
(per-file override in `config/manual_tus.txt`).

See `notes/SPIKE.md` (compiler identification, matching sample) and `notes/BUILD.md` (layout findings).
