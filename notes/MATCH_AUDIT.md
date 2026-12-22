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

The owner approved exceptions to the no-hacks rule for exactly these three
functions on 2026-12-18. None changes behavior. The rule still
applies everywhere else, and only the owner can add to this table.

| Source | Function | What it contains |
| --- | --- | --- |
| [memcard.c](../src/memcard.c) | `func_001410F0` | `if (result2 >= 0) return result;` before `return result;` |
| [hahig/hhobject.c](../src/hahig/hhobject.c) | `func_001214E0` | `D_002BF2E8 = D_002BF2E8;` before the unlink |
| [hahig/hhmodel.c](../src/hahig/hhmodel.c) | `HahiGModelDraw` | `__asm__("" : "+r"(mats));` before the block texture loop |

See “Face plate task and archive long names” and “Model draw callback” in
[BUILD.md](BUILD.md). An earlier exception for `func_001410F0` was withdrawn
on 2026-12-17, before the owner approved this one.

### FREE overlay

On 2026-12-21 the owner allowed exceptions for twelve named FREE functions
where they are the best choice. The owner separately approved
`func_free_01F2B0E0` and one EE-only register pin in `func_free_01F53648`.

| Source | Function | What it contains |
| --- | --- | --- |
| dbgmenu.c | `func_free_01F25E48`, `func_free_01F265D0`, `func_free_01F2A4B8`, `func_free_01F2A808` | a 16-byte local that is never used (it only enlarges the frame) |
| fm3dctrl.c | `func_free_01F53648` | the vector operations read unset y and w components. On EE, `goalY` is bound to `$f1` to match the two goal loads and subtractions |
| fm3doff.c | `func_free_01F50640` | vector helpers read components that are never set |
| fvmaplgt.c | `func_free_01F5BD68` | `color.a` is passed to the light setter before it is set, and `dir.w` is never set |
| fvmaplgt.c | `func_free_01F5C890` | `origin` is never set, so the light it calls nearest depends on old stack contents (a bug in the game) |
| fvmape01.c | `func_free_01F60610` | `color[3]` is never set |
| fvchrjob.c | `func_free_01F63A38` | vector helpers read components that are never set |
| fvgmupd.c | `func_free_01F6BA30` | `base.w` is never set |
| fvchrmot.c | `func_free_01F66848` | inline asm copies the return address to an unused local |
| dbgmenu.c | `func_free_01F2B0E0` | `buf` is assigned `format` four times and never read; it only changes the registers |

The sources are in src/prog/free. The original instructions show the larger
frames, reads of unwritten stack slots and unused `move`. The register pin
and the assignments to `buf` in `func_free_01F2B0E0` reproduce the original
register choices. A native build must not depend on the unset values.

### BATTLE overlay

On 2026-12-22 the owner approved these five functions. The sources are in
src/prog/battle.

| Source | Function | What it contains |
| --- | --- | --- |
| btdemo.c | `func_battle_01F26C30` | a 16-byte local that is never used (it only enlarges the frame) |
| btmmdl.c | `func_battle_01F3F8E0` | an unused `char buf[16]`; the debug code around it is compiled out |
| btnpcmis.c | `func_battle_01F355D8` | `p = arg0->x3C;` written in both far branches |
| btmemory.c | `func_battle_01F29358` | the second parameter is reused to hold the constant 0x21 |
| btring.c | `func_battle_01F57E80` | the handwritten MMI colour multiply as inline assembly, with a C version for other targets |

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

On 2026-12-18 `func_001379F8`, `func_00125760` and `func_001018C8` matched in
clean C. `func_001018C8` has an unused local matrix, because the original
reserves its stack space. See “Plain source first” in [BUILD.md](BUILD.md).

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
