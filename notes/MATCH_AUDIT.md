# Earlier game matches and modding

## Cleanup on 2026-12-16

Removed all 36 register pins, 26 empty asm statements and seven C workarounds
listed below. The changes cover 35 game functions in 25 files. Four still
match in clean C, verified in the full build.

- `func_00105930` and `func_001474A8` needed only ordinary locals.
- `func_00120E50` saves the next sibling before reparenting each child.
- `hhObjectGroupMasterSet` walks the group ring with a separate cursor.

The other 31 functions keep their C implementations under `NON_MATCHING`
and use the original assembly by default. See “Audited game code cleanup”
in [BUILD.md](BUILD.md) for verification and linker details.

## Allowed exceptions

The no-hacks rule still holds. Inline asm, register pins, literal `nop`s and
code that only steers the compiler stay banned. A construct that would
otherwise count as dead or duplicated code is allowed only when all of these
hold:

1. The original binary shows evidence of the construct. Steering the
   compiler toward the right output is not enough.
2. The code is plainly equivalent: same behaviour on every path.
3. A comment at the site cites the evidence and points here.
4. It is listed in the table below.

An unused stack slot does not qualify. It shows that a variable existed, not
what the code did with it (unk_1f6ac0 `func_001018C8` stays guarded).

| Source | Function | Construct | Evidence in the original |
| --- | --- | --- | --- |
| [memcard.c](../src/memcard.c) | `func_001410F0` | `if (result2 >= 0) return result;` before `return result;` (equal arms), allowed 2026-12-17 | After the retry message the original loads `result2` (`lw v1,4(sp)`) and never uses it. Its extra blocks keep sched1 from hoisting the call arguments above the assert branches. gcc cross-jumps the two arms after register allocation and leaves both traces. Dead stores on one arm do not reproduce them. |

## Original inventory

Reviewed the matching game source at `fd878e9` on 2026-12-16. This inventory
counts source sites once, including those in macros and inline helpers. It
excludes drafts with an `INCLUDE_ASM` fallback, startup assembly, hardware
instructions and file-scope assembler directives.

## EE compiler workarounds

These 21 files contained 36 register pins and 26 empty asm statements.
All 62 sites were conditional on `__R5900__`. There were no literal inline
`nop` instructions in this inventory. In `func_0011A968` the asm operand
also initialized `step`. The cleaned code initializes it directly in C.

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

Both users of `hh_object_motion_seek_cached`, `func_00124128` and
`func_00125760`, needed guards. Both expansions of `MC_INFO_ASSERT`
belonged to `func_001410F0`.

## Seven additional C workarounds removed

| Source | Function | Removed code |
| --- | --- | --- |
| soundbgm.c | `func_00110B90` | Increment and decrement of `st` |
| hahig/hhmem.c | `func_00118D90` | Increment and decrement of `prev` |
| hahig/hhobject.c | `hhObjectGroupMasterSet` | Increment and decrement of `first` |
| unk_212260.c | `func_00189310` | Increment and decrement of `c` |
| unk_211668.c | `func_00185038` | Repeated test of `n` with identical branches |
| evseq.c | `func_00170390` | Self-assignment of `D_001DE41C` |
| hahig/hhobject.c | `func_001214E0` | Self-assignment of `D_002BF2E8` |
