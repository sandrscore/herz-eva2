# eva2-decomp (spike)

Local decompilation spike for Shin Seiki Evangelion 2 (SLPS-25299) main ELF.
Not pushed anywhere. The game ELF is symlinked (`eva2.elf`, gitignored).

## Layout
- `tools/match.py FILE.c FUNC [--cc NAME] [--flags ...]` – strict matcher: compiles,
  relocates address-named symbols (`D_00xxxxxx`, `FUN_00xxxxxx`, `name_00xxxxxx`,
  or `config/symbols.txt`), compares bytes against the ELF. String literals /
  section-relative relocs are masked and reported as `fuzzy`.
- `tools/fn.py ADDR` – disassembly with resolved `%hi/%lo` pairs and strings;
  `--refs ADDR` callers; `--strings` function→string index.
- `notes/` – source-file map and function-string index harvested from assert strings.
- `config/symbols.txt` – names recovered from assert strings.

## Setup (tools are downloaded, not committed)
See `notes/SPIKE.md` for the exact downloads and toolchain findings.
