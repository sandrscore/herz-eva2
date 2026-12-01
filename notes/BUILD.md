# Build and layout findings — 2026-11-30

Status: full relink is byte-identical (`sha1 c3c5b28e…`) with 17 functions compiled from C in
10 translation units (1 fully C: `cpmoney.c`; 9 mixed). `tools/progress.py`: 17/3908 functions
below 0x190000 (this count includes the Sony HiG library), 0/1116 above.

## Layout facts established

- **Common-header block.** Most TUs include a header defining unused `static inline` helpers;
  gcc 2.96 still emits their literals at the definition, so a TU's `.rodata` starts with
  `"[警告] イベント処理コールバックを上書きします。\n"` (+ the `hhModelUseTexWaitSet` assert strings
  when `hhmodel.h` is included). 152 copies below the SDK → 152 TU starts. Engine files like
  `hhfont.c` have the warning only (no `hhmodel.h`). Reproduced by `include/common.h`
  (placeholder bodies; only the literals matter).
- **Unity TU.** `cpget.c, cpparams.c, cprel.c, cpdesire.c, cpconst.c, gmchara.c` share one string
  pool and one shared literal (`cid >= PID_BEGIN && cid < PID_MAX`) → compiled as one TU
  (named `cpget` in the split). The linker does not merge strings (`"FALSE"` ×5, `"person"` ×10).
- **Sony HiG library** at text 0x189998..(SDK), rodata 0x2123c8: `"HiG : …"` errors, 16-byte
  callee-save slots, built with `ee-gcc 2.9-991111-01`. Previously mislabelled as part of
  `chara.c`; the engine name `hahig` likely means a wrapper over HiG.
- `__FILE__` paths: game files were compiled as `name.c`, engine files as `../hahig/name.c`
  (also `../game/`, `../ez/` occur) — reproduced in `tools/cc.sh`.
- Strings are Shift-JIS. splat writes UTF-8; both assemblers get Shift-JIS octal escapes.
- Original `.sbss` at 0x215800, `.bss` 0x215880..0x39ade0 (linker script is patched to match).
  The rebuilt ELF has one LOAD segment instead of the original two (loaded bytes identical).

## Toolchain facts

- C files must use the compiler's own 2000-era assembler: modern GAS expands `move`/`addu`
  differently (`or` vs `daddu`). The old assembler accepts splat's `INCLUDE_ASM` files when
  `named_regs_for_c_funcs: False` (numeric registers) and `.aent` is removed from `alabel`.
- gcc 2.96 driver has no `-MF`; C objects depend on all headers instead.

## Split quality / open items

- 167 rodata TUs + manual HiG; 132 text subsegments. 1960/1968 functions with rodata references
  are consistent with link order. 37 TUs have no text of their own found yet (their code is still
  attached to a neighbour); TUs with no rodata at all are invisible to this method.
- 0x206cd0 span holds a table of many file names (debug data) — treated as one TU, unverified.
- SDK region (≥ 0x190078 text, ≥ 0x2132a0 rodata) is one blob; libraries not yet identified.
- Disc overlays not handled yet.
