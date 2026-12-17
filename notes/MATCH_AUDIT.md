# Earlier game matches and modding

Reviewed the matching game source at `fd878e9` on 2026-12-16. This inventory
counts source sites once, including those in macros and inline helpers. It
excludes drafts with an `INCLUDE_ASM` fallback, startup assembly, hardware
instructions and file-scope assembler directives.

## EE compiler workarounds

The 21 files below have 36 register pins and 26 empty asm statements. No
literal inline `nop` appeared in this set. All 62 sites are conditional on
`__R5900__`. A build that leaves it undefined skips those statements.
On the EE, changing the surrounding C can conflict with a register pin or
change the instruction order around a barrier. Removing a constraint can
also remove an assignment. For example, the EE path in `func_0011A968`
initializes `step` through an asm operand. Keep the ordinary C initialization
when testing a replacement.

| Source under src | Pins | Empty asm | Function or helper |
| --- | ---: | ---: | --- |
| [hahig/hhfade.c](../src/hahig/hhfade.c) | 5 | 2 | `func_001379F8` |
| [hahig/hhfont.c](../src/hahig/hhfont.c) | 5 | 1 | `func_00116180`, `func_001176C0` |
| [hahig/hhobject.c](../src/hahig/hhobject.c) | 3 | 3 | `func_0011F858`, `func_00120E50`, `func_00122088`, `hhObjectNoteCurrentCountGet` |
| [hahig/hhobjmot.c](../src/hahig/hhobjmot.c) | 4 | 2 | `hh_object_motion_seek_cached`, `hhObjectMotionMarkerIndexGet` |
| [hahig/hhfile.c](../src/hahig/hhfile.c) | 3 | 2 | `func_001151E0` |
| [memcard.c](../src/memcard.c) | 1 | 4 | `MC_INFO_ASSERT`, `func_001410F0` |
| [unk_1f6ea0.c](../src/unk_1f6ea0.c) | 2 | 2 | `func_00103888` |
| [malloc.c](../src/malloc.c) | 3 | 0 | `func_0014A420` |
| [hahig/hhmodel.c](../src/hahig/hhmodel.c) | 0 | 2 | `func_0011A968` |
| [im.c](../src/im.c) | 2 | 0 | `func_00168CC8` |
| [kanoh.c](../src/kanoh.c) | 0 | 2 | `func_00104EB8` |
| [saveload.c](../src/saveload.c) | 1 | 1 | `func_0017E680` |
| [text.c](../src/text.c) | 1 | 1 | `func_001474A8`, `func_001477F8` |
| [unk_1f6410.c](../src/unk_1f6410.c) | 1 | 1 | `func_00100F48` |
| [unk_1f6ac0.c](../src/unk_1f6ac0.c) | 1 | 1 | `func_001018C8` |
| [cdqueue.c](../src/cdqueue.c) | 1 | 0 | `func_00107A30` |
| [cpget.c](../src/cpget.c) | 1 | 0 | `func_00156AB8` |
| [debug.c](../src/debug.c) | 1 | 0 | `func_00105930` |
| [faceplt.c](../src/faceplt.c) | 1 | 0 | `func_00163CE0` |
| [hahig/hhmem.c](../src/hahig/hhmem.c) | 0 | 1 | `hhMemPoolAlloc` |
| [unk_2043c0.c](../src/unk_2043c0.c) | 0 | 1 | `func_001443C0` |

For a cleanup pass, start with `hh_object_motion_seek_cached` because both
`func_00124128` and `func_00125760` use it. Check both callers after any edit.
The seven sites in `func_001379F8` are all in one fade track. The two glyph
functions in hhfont can be checked independently. `MC_INFO_ASSERT` expands
twice in the same memory card function.

## C constructs to review separately

These examples came from reviewing source comments about permuter results.
They are outside the asm count. The list is not exhaustive.

- [soundbgm.c](../src/soundbgm.c), [hhmem.c](../src/hahig/hhmem.c),
  [hhobject.c](../src/hahig/hhobject.c) and [unk_212260.c](../src/unk_212260.c)
  increment and immediately decrement `st`, `prev`, `first` and `c` respectively.
  Changing either half of a pair would change the pointer used afterward.
- In [unk_211668.c](../src/unk_211668.c), `func_00185038` tests `n` again
  inside its nonzero branch. Both paths assign the same input buffer and
  jump to `feed`.
- [evseq.c](../src/evseq.c) and [hhobject.c](../src/hahig/hhobject.c)
  assign `D_001DE41C` and `D_002BF2E8` to themselves. Review these before
  making either global volatile.

This audit leaves the earlier matches in place. Check proposed replacements
with the function matcher and a fresh `tools/ok.sh` build.
