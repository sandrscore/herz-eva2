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

## Session 2 (2026-11-30): permuter + camera subsystem

### Workflow additions
- **decomp-permuter**: `tools/permute_setup.py SRC.c FUNC [--name-in-src N]` then
  `tools/permute.sh FUNC --stop-on-zero -j2`. Wins so far: soundse 0x10fb30, hhtext 0x132c20,
  hhcamera 0x112558. Read the winning diff for the *real* cause before copying it (soundse's
  `if (1)` was really memset's `void *` return type).
- **NON_MATCHING**: near-miss C stays in the file as `#ifdef NON_MATCHING … #else INCLUDE_ASM … #endif`;
  default build stays byte-identical, `tools/match.py` and the permuter compile the C side.
- **Section fix**: `include/eva2_asm.h` marks INCLUDE_* blocks; `tools/fix_sections.py` restores
  gcc's believed section after each (literals landed in .text otherwise).
- Splat only writes per-function asm for names an existing C file INCLUDE_ASMs: when a TU's text
  range grows, add the INCLUDE_ASM lines first, then re-split.

### Compiler/source facts learned
- Library prototypes matter: `memset` must return `void *`.
- Float constants: gcc 2.96 truncates decimal→float (0.1f = 0x3dcccccc, 0.001f = 0x3a83126e);
  π was written precisely (3.14159265f → 0x40490fda).
- Angles: the engine writes `((a + 0x8000) & 0xffff) - 0x8000` explicitly (a cast gives sll/sra).
- Raw Shift-JIS must reach the compiler (stringified asserts copy bytes verbatim); only chars with
  a 0x5C trail byte are octal-escaped.
- Switch case order in source = block order in the binary.

### hhcamera.c (0x1116e0..0x113490)
Matching in C: destroy cb, message handler, callback lookup, public wrappers, set/projection
(0x111c28 = what PS2Recomp's widescreen hook patches), viewport/FOV/dist/target/roll setters and
getters, six matrix getters, per-frame update, projection setup 0x112558, class init/exit.
NON_MATCHING: look-at 0x111dc0, world-view 0x1124e0, constructor 0x112b20, FOV keys 0x111740.
Asm: roll keys 0x111878, target tracker 0x111ee8 (381 insns), debug menu 0x113200.
Camera parameters are exactly sceVu0ViewScreenMatrix's (scrz ax ay cx cy zmin zmax nearz farz).

## Session 3 (2026-12-01): camera subsystem, inline helpers

### Key fact: the engine calls helpers through `static inline` functions
gcc 2.96 caches a stack address (`addiu sN,sp,K`) in a saved register when it is passed to several
calls; the original almost never does (11 of 852 game functions with stack addresses). The cause is
source shape, not compiler/flags (every 2.9x/3.2 build and ~25 flags were tried): the original wraps
library calls in `static inline` functions, and RTL inlining substitutes the invariant address per
call. hhcamera.c now has `hhVu0*` wrappers for every libvu0 call (names inferred). Same mechanism
explains extra `daddu` copies: an inline's return value is copied once (hhAngleToDeg, hhAngleDiff).
When a near-miss has unexplained register copies or recomputed addresses, try an inline helper.

### hhcamera.c status
Matching now also: world-view 0x1124e0, look-at matrix 0x111dc0, constructor 0x112b20 (field-init
order found by brute force: target, f432.., roll, dir, up, scr, clip; free_func before `w =`),
target tracker 0x111ee8 (pitch/yaw angle limit + debug readout; `Camera` literal now from C).
The 0x1d0..0x1d7 fields are the look-angle limit (centre, range; 0x8000 = unlimited), not a viewport.
NON_MATCHING: FOV/roll key evaluators 0x111740/0x111878 (one shared body; gcc keeps m->frame in a
register across the `*pkey` store, the original reloads it), debug overlay 0x113200 (same size and
shape; one block scheduled differently). tools/cc.sh runs the Windows 2.95.x compilers via wine
(inside the ps2dev distrobox).

### Rodata rules for converting functions (learned on hhmodel)
- gcc emits each string (including `__FUNCTION__`) at its first use in the TU, in evaluation order
  (an assert's expression string comes before `__FUNCTION__`); literals are merged TU-wide.
- A string shared by several functions belongs to its first user (file order). Until that user is C,
  later C users refer to it by symbol (`extern const char D_xxx[]`). When the first user becomes C,
  drop its INCLUDE_RODATA, switch the later users to the literal, and add the symbol to
  config/undefined_syms.txt if a still-asm function references it.
- Splat may place a shared string's INCLUDE_RODATA after a function that does not emit it; move the
  INCLUDE_RODATA lines so file order equals .rodata order before converting the next user.
- Splat shows end-of-TU alignment padding as `.asciz ""` inside the last function's data. Once that
  function is C, pad explicitly (hhmodel.c ends with `.balign 16` because hhobject's rodata starts
  16-aligned in the original).
- An assert macro call spanning two source lines reports the *last* line as __LINE__ (keep it on one).

### hhmodel.c status (2026-12-01)
Matching: 45 functions incl. the VU1 program selector, message handler, constructor, class init,
free callback, depth helper, accessors/setters (getters through hhModel*Get), alpha/material/UV/texture
setters, GS sprite packet. Mesh header names come from assert strings (materialcount, texturecount).
NON_MATCHING: light-slot ring setters 0x11e130/0x11e710/0x11e7c0, hhModelLightAssign (loop base),
mesh load 0x11c098 (original does not tail-call the packet builder; cause unknown).
Asm: track callbacks 0x11a4a8/0x11a660/0x11a800/0x11a968 (same key-seek shape as hhcamera's FOV/roll
evaluators; same unexplained m->frame reload), matrix inverse 0x11c440 / 0x11c590 (unrolled),
hhModelBoxCreate, hh_model_mesh_packet_create (420 insns), hh_model_mesh_block_packet_create (873),
HahiGModelDraw (1228). The shared assert strings (D_001FFFD8/D_00200030/D_002000B0) are first emitted by
hh_model_mesh_block_packet_create, so C refers to them by symbol until it is converted.

### Assembler bug (2.10-ee as bundled with ee-gcc 2.96)
In a large TU, after unaligned 16-byte struct copies (ldl/ldr/sdl/sdr), the assembler can later
mis-encode a `sw reg,sym(reg)` macro (the lui slot gets the sw opcode). Symptom: a function that
matches in tools/match.py fails in the full build. Fix: `__asm__(".align 3");` before the affected
function (a frag break; no layout change when the function is already 8-aligned). See hhmodel.c
func_0011F820. Other bundled assemblers (2.12-ee, 991111) lay out code differently; do not swap.

### Draw path status (2026-12-01)
- hh_model_mesh_packet_create (0x11ba08) matches: VU1 data header in PACKET_BUFFER (DMA/VIF tag, GIF
  tag at VU mem[24], mesh offset at mem[27], stream offsets mem[28..29], OFFSET/MSCAL setup), block
  packets twice (double buffer) via the block builder, buffer layout pktbuf[4] + chainA/chainB DMA call
  chains + blkofs/texofs. Key matching facts: size computed over separate statements; textured flag
  passed from an if/else of two calls; ofs[] assigned in order 6,0,1,2,3,5,4.
- hh_model_mesh_block_packet_create (0x11ac60): NON_MATCHING draft (808 vs 873 insns). Structure and
  constants transcribed from the asm (GIF tag bitfields, batches of ofs[6] vertices overlapping by 2,
  bone-matrix DMA refs, per-stream UNPACK by reference: colour V4-5 or V4-8, UV V4-16, normal V4-8,
  position V4-16, MSCNT). The original evaluates each stream's qword count twice (raw vs u16-masked
  start) and keeps three separate bone-upload copies; not reproduced yet. Not verified.
- Original names from asserts: md (work), mh (mesh header), dp, PACKET_BUFFER (D_002A92D8),
  PACKET_BUFFER_SIZE 0x16000, md->pktbuf[], mhself/mhsource, materialcount/texturecount.
- hhmodel.c should include hahig/hhmodel.h (its unused static inline emits D_001FFFD8/D_00200000/
  D_00200030); still done with INCLUDE_RODATA for now.
- HahiGModelDraw (0x11ca70): NON_MATCHING draft, 1222 of 1228 insns, all 106 calls in the original
  order. Flow: asserts; skip if no mesh or material alpha 0; optional bounding-sphere cull (object flag
  bit 1; radius = mesh scale x max |object scale| x 1.06, 512x448 screen); profile begin; morphing for
  mesh flag 0x40 (md->ext targets, md->morphscale/morphw[]) into md->ver; packet header (VU mem):
  world matrix mem[0..3], three lights (point: 0x118060/0x117ef8, directional: 0x117e30 + colour),
  rim vector mem[26] (mesh flag 4), transposed light matrix, ambient + alpha/128 mem[19], bones
  (0x135180), world->screen mem[8..11], world->clip mem[12..15] (inverse path for local meshes), camera
  matrix mem[20..23], mem[25], fog mem[30]; microprogram DMA ref (selector) after the header; per-block
  texture upload/TEX0/TEX1/UV offset; GS state, chain kick (chainA/chainB by md->i416), extra passes for
  md->i400 (offset k*f404/i400, alpha from i408 with random jitter). Remaining differences are register
  allocation that decides whether gcc merges branches (scale abs/max in the cull, morph loop, lights).
- Tools: scratchpad calldelta.sh idea = compare per-call addresses (orig vs mine) to find which region is
  long/short; align call sequences with difflib first (structure), then fine-tune.

### Engine files, session 4 (2026-12-01)
- hhscene.c: complete, all 17 functions match (one permuter-found form in the scene init, commented).
- hhlight.c: complete, all 19 match. The TU also holds memory debug code after the lights: summary
  printer, free-list insert, and the "HahiG Heap"/"HahiG MemPool" debug pages (func_001180E0).
- hhmem.c: 29 of 33 match. Names from asserts: adi, minad, fmb->hed == HHMM_BLOCK_HEADER ('HM'), mb,
  blk, obj, pool; structs sHMEMUSEBLK (64-byte header) and sHMEMFREEBLK (64 bytes). NON_MATCHING:
  hh_mem_alloc (low-end cut reads the block through a copy of minad: `daddu a0,s5` that nothing tried
  reproduces, incl. permuter), 0x118d90 compaction step (one register for prev->size), 0x119080 heap
  create (store schedule; keeps %hi(D_002A8FE0) in s0 across the call), hhMemReduce (*adi in a1 not v0),
  hhMemPoolAlloc. While hh_mem_alloc is asm, HHMM_ASSERT references the file string by symbol.
- Header: hed, comment[0x22], next (used list, address order), heap, size (incl. header), adi (owner
  pointer, updated on compaction), user (move callback: 1 free, 2 before move, 3 after), high.
  Heap: size, used sentinel, free head/tail sentinels, free bytes, bound (lowest high-end block).
- Constant-condition asserts (hhMemInit's sizeof checks) need a statement-form `if (!(e)) {...}`:
  the `?:` form folds at parse time and drops the strings (and __FUNCTION__) entirely.
- `*(int *)p = 0` / `*(int *)adi = (int)NULL` stores (the source treats adi as int*, see the
  "(*adi != (int)NULL)" assert) fix store scheduling in hhMemFree/hhMemFreePtr.
- printf float args make gcc call `fptodp`; config/undefined_syms.txt aliases it to 0x1b9d20.
- Pool layout: pool {nfree, heap, chunk, size, perchunk, ...}; 4 KB chunks {prev, next, nfree, freep,
  data[]}, 0xFE0/size elements threaded as a pointer free list.

### hhobject.c (session 5, 2026-12-01)
- Converted to a C TU; object struct (0x130) laid out from use: world/local matrices, pos, quat,
  scale, all-objects list (prev/next 0xB0/0xB4, next doubles as the pool free link), parent/child/
  sibling, group ring (0xC4), draw chain (0xC8, by drawprio desc), draw/free/note/update callbacks
  (0xD0/0xD4/0xD8/0xDC), work 0xE4, userparam 0xE8, id 0xEC, motion 0xF0, objtype 0xF4, prios
  0xF6/0xF7, update chain 0xF8 (updateprio asc), notemask 0xFC, notepend 0xFE, flags 0x104, name 0x110.
  Pool blocks of 64 (block header at 0x4C00); Work {freecount, block, root} at 0x2bf2e0.
- **A callee defined earlier in the same TU changes the caller's code** (reorg picks beq vs beql;
  any C definition, even an empty one, flips it). The mechanism (session 16): once gcc has
  compiled a function it marks it nothrow, and every later call to it gets a
  `REG_EH_REGION 0` note (visible in a `-dR` dump). That note changes reorg's delay-slot
  fill around the call. `__attribute__((const))` or `((pure))` has the same effect;
  `nothrow` is not an attribute in 2.96. match.py compiles with -DNON_MATCHING, so it
  sees every guarded draft as C; the default build sees asm. A caller can therefore MATCH in
  match.py and still fail the full build: func_00121DD0 matches only once hh_object_free is C.
  Always run the full build (rm build/eva2.ok first; a stale OK file hides failures).
- Implicit-int functions (no return type, no return statement) are common in the engine: they block
  tail calls and change epilogue scheduling (func_00121C08, hhObjectDrawPrioSet).
- Assert variants: HHOB_ASSERT_E uses #e; shared expression/message strings are emitted by their
  first C user (then undefined_syms entries for remaining asm users); func_00120E50 and
  hhObjectParentSet share the literal "hhObjectParentSet" (explicit function-name literal, not
  __FUNCTION__). cpp drops the space after '(' when stringizing a function-like macro call, so
  hhObjectIsDestroy must be a function for "!hhObjectIsDestroy( self )".
- Check a function's own strings (asm .s rodata) before writing asserts: fuzzy matches cannot see
  string contents ("idx<=64").
- The initial K&R draft of `func_00123030` accepted a third argument. The next session identified
  its use in `func_00123110` and added it to the prototype.
- Old-as bug again after an unaligned HHQuat copy (hhObjectQuatSet): `.align 3` before the next
  function with a %lo store macro (hhObjectUserParamFuncSet).

## Object and motion handoff (2026-12-02)

The checkpoint at `1f1037e` has 260/3773 matching game functions and 36644/556196 matching game
bytes. The five code commits from `a4e3e7b` through `1f1037e` each passed `tools/ok.sh`.
A fresh split and build also passed a direct comparison of `build/eva2.z` and `build/eva2.rom`.
Both images have SHA-1 `c3c5b28ed6d178ec0826fb84fbae9a3b0de38d50`. This batch used no permuter results.

### hhobject.c

- Eight more functions match in the full build. They are `hhObjectCreate`, `func_00122F50`
  (reset the callback tables), `func_001225F8` (draw all), `func_001239F8` (accumulate rotation
  and translation), `func_00123AB8` (project the object origin), `hhObjectNoteCurrentDataGet`,
  `func_00123E10` (debug list), and `hh_object_test_draw`.
- The draw pass reads a 64-bit word at object offset `+0x100`. Its comparison tests the
  `0x30` mask in the high word for `0x10`. Keep the `void func_0011F858(int)` declaration
  visible in both build modes. The implicit return type in the default build changed the
  loop registers even when `match.py` passed.
- For `hhObjectCreate`, loading the initial pool block inside each free-count branch gives the
  original entry registers. `func_00122F50` takes the three entry addresses before applying the
  stores for each slot. The self-test draw callback emits its own assert strings, and
  `config/symbol_addrs.txt` forces migration at `D_00200F60` to preserve the remaining self-test
  strings in their original position.
- `func_00123030` now declares and forwards its third argument to `func_00123110`. The original
  passed it through in `a2`. `func_00133318` converts a quaternion to Euler angles.
- `hh_object_get_by_handle` has a guarded C draft at 566 instructions versus 632 in the original.
  It reconstructs the 16-bit object offsets, property code and length pairs, registered class
  messages, and the deferred reference table for later objects. The original jump table
  `jtbl_002006D0` stays with the assembly fallback. The draft compiles. Its stack layout and
  switch code differ, and its runtime behavior is unverified. To generate an m2c draft with
  the jump table, pass both `hh_object_get_by_handle.s` and `jtbl_002006D0.s` from
  `asm/nonmatchings/hahig/hhobject/` to m2c.
- `hhObjectGroupMasterSet` was three instructions off in the group ring walk. `hh_object_free`
  differs in the assertion block for the pool search. Its conversion is a dependency of
  `func_00121DD0`. Six guarded motion callbacks share a key-seek helper that walks backward
  and then forward up to the next end marker. Loads after updating the cached cursor and
  delay-slot scheduling remain open.

### hhobjmot.c

- The split at `0x1264E8` now builds as a mixed C and assembly unit. It has 17 hand-converted
  matching functions, including the current frame and blend getters, speed and flag routines,
  marker-frame queries and wrappers, and `hhObjectMotionControlDataGet`. The progress tool
  also counts two generated stubs from the split.
- `include/hahig/hhobject.h` holds the object and motion layouts shared with `hhobject.c`.
  `HHMotionData` stores blend and blend step at `+0x80/+0x82`, frame advance at `+0x84`,
  and the 16.16 frame at `+0x88`. The clip at `+0x90` supplies track offsets relative to
  clip `+0x10`. Track types `0x13` and `0x14` identify markers and notes, respectively.
- `func_001277C8` has a guarded C draft with two register differences. The motion file loader
  `func_001264E8`, update `func_00126F88`, and marker index, ID, and current-index queries remain
  in assembly.
- The bundled assembler rejects `%gp_rel` in the generated fallback for `func_0012A5F0`.
  `tools/sjis_src.py` converts the annotated instruction to its original word only in the
  source mirror used by the old assembler. This preserves the GP-relative displacement for
  the fixed ROM layout and survives `configure.py --split`.

## Motion unit, pad wrappers and key builder (2026-12-02, session 2)

Progress: 292/3773 matching game functions, 41208 bytes (from 260 / 36644). Every commit passed
`tools/ok.sh`. Permuter results adopted (semantically identical, marked "permuter:" in the source):
`func_00129248` (an assignment-expression temporary for pos y) and `func_00129BB8` (1 held in a
local before the stack pop; `do { } while (0)` around the flag store and child loop). Best scores
still open: `func_00128FB0` 220, `func_00127BB0` 60, `func_00128038` and `func_00127828` no gain.

### hhobjmot.c layout (from use)
- The tail of the unit (0x129E10..0x12A5C8) is the HahiG pad layer. Per port, `D_002BFEE8[2]`
  holds five 0x54-byte `HHPadState` records: old, cur, trig (pressed), release, extra. Each
  record is {buttons, axis[16], stick[2] {angle, length}}. `D_002BFEE0[2]` holds the enabled
  button masks. `D_002C0230` is {frame, mask[2]}, and odd frames clear the masked buttons in
  the game pad module's held words. The button and stick queries read pad.c variables in the
  `D_00215800` sbss block. The new `config/undefined_syms.txt` aliases (`D_00215804`...) name them.
- The stick conversion (`func_00129ED0`) calls builtin `sqrtf` with errno semantics: `sqrt.s`,
  then a NaN check that calls 0x1B5390. It reads `axis[0]` for both sticks (original bug).
  The angle is `(u16)(int)(atan2 * 32768 / 3.1415926f)`. gcc 2.96 parses `3.1415925f` as
  0x40490FD9, so use `3.1415926f` to get the original 0x40490FDA.
- The scratchpad key builder at 0x70000000 is {count, type, maxframe, short *wp,
  offset[16], types[16], data at +0x90}. Writers open a new track when the type changes and
  then append the frame and values. The C uses `HHMOT_KEYBUF` absolute addresses (the
  original uses `lui`/`sw` macros, not a base register). The vec3 and quaternion copies
  are builtin `memcpy`: the original reloads `wp` after the copy, and a typed struct
  assignment lets gcc keep it (strict aliasing).
- `func_00129BB8` walks the hierarchy with a scratchpad stack of {object, dirty}
  (`D_00215834` moves down by 8 per level). The callback at object +0xE0 recomputes the
  matrix.

### Matching findings
- **Sibling-call blocker:** `func_0012A138` and `func_0012A200` end in a plain call that the
  original does not tail-call. Neither an implicit-int return nor an inline wrapper blocks
  it. Wrapping the last call in `do { ... } while (0)` does: gcc 2.96 refuses sibcalls inside
  any loop nest. The real source form is unknown.
- `.align 3` old-as workaround was needed again before `func_0012A508`, once the earlier
  pad code was C. Symptom: one `lui` of a `%hi/%lo` pair assembled as `lw`, and the full build
  was off by 2 bytes while `match.py` matched.
- An unfilled delay slot after an absolute-address store macro (`sw $2,0x7000000C`, then
  `beq`, `nop`) appears in four key writers (`func_00127BB0/127D08/127E10/128038`). Our
  build lets gas move the macro's `sw` into the slot. A source change has to alter what gcc
  emits around the store. Nothing tried so far changes it; the drafts are guarded.
- The motion marker index and current-index queries keep the first loop test's values in
  registers in this build. The original reloads the key pointer (a second induction
  variable over `tracks[i].key`) and the bound for the inner loop. These look like loads
  hoisted by loop.c that CSE never merged. No source form found yet.
- `hhObjectMotionMarkerIDGet` needs an `int` local for the key read (`lh`; the u16 return
  masks it). A u16 local produces `lhu`.

### Still assembly or guarded in hhobjmot.c
Loader `func_001264E8`, IP loader `func_00126E28`, update `func_00126F88`, the end-frame getter
`func_001277C8`, the group speed setter `func_00127828`, the frame setter `func_00127320`
(branch-likely fills), the key writers above, the draw-root placement
`func_00128FB0/129078`, the stick conversion,
`func_00128B08/128CD8` (marker-range motion blend), `func_00129380..129CA0` (draw-root
matrix builders), and `func_0012A5F0`, which belongs to hhprim (the only `%gp_rel` user).

### Draw-root matrix callbacks and pose blends (2026-12-02, session 2, later)

- Matched: the look-at callback `func_00129380` (target at +0x108, reference object at
  +0x10C), the default callback `func_00129598`, the billboards `func_00129738`/`func_001298D0`
  (they differ only in the up vector D_001D81D0/D_001D81E0), and the 2D callback `func_00129160`.
  Stack locals must be declared in slot order; the sign matrices need if/else, not `?:`.
- The static inline sceVu0 wrappers now sit at the top of hhobjmot.c. A wrapper used before its
  definition is emitted out of line and called, which costs a whole function's match.
- HHMotionData +0x40..+0x7F holds the blend start (pos, quat) and target (pos, quat).
- Open: the pose-blend functions `func_00126E28`, `func_00128B08` and `func_00128CD8` index the
  scratchpad save buffer (`(HHMotVec4 *)0x70000000)[n]`). The original computes each address
  as `sll; lui at,0x7000; addu` (an `la` with a large offset) inside the loop. Our builds hoist
  0x70000000 into an s-register. Tried without effect: volatile, a linker symbol (worse), integer
  and char* arithmetic, 2D array casts, direct calls instead of the wrapper, and a goto loop
  (that kills the other hoists the original keeps). Resetting a pointer variable inside the
  loop stops the hoist but keeps the constant in a register instead of folding it.
- Matched later: the callback chooser `func_00129A68` (permuter-assisted: OR `self->flags`
  at the end instead of caching it at entry; storing `self->iE0` in each branch lets
  cross-jumping put the value in v0) and the end-frame getter `func_001277C8` (early return
  with the motion in a local).
- Drafted (guarded): the HGMN loader `func_001264E8` (592 vs 594 instructions; the original
  spills most locals), the update `func_00126F88` (the track loop reloads `motion->clip` at the
  top in the original), and the IP loader `func_00126E28` (scratchpad hoist, above). The update
  calls `hhObjectMotionMarkerIDGet` without a prototype: the original masks the result.
- Key writers `func_00127BB0/127D08/127E10/128038`: gcc leaves the final `beq` unfilled
  (the candidate is a two-instruction macro store), so the old assembler fills the slot with the
  `sw` half of `sw $2,0x7000000C`. The original has a nop there. Assembler experiments show
  that only a label between that store and the branch reproduces this (`#APP` markers do not).
  Unused C labels and inline helpers (for the advance, the copy, or the max update) did not
  produce one.

### Scratchpad blends, font and text units (2026-12-02, session 3)

- **Scratchpad indexing solved:** hold the base in an `int` (`buf = 0x70000000;`) and index
  `((HHMotVec4 *)buf)[n++]`. gcc then folds the constant into each use (`lui at; addu`) as the
  original does. With it, the update `func_00126F88`, the IP loader `func_00126E28` and both
  pose blends match (all permuter-assisted, flagged in their commits). Other forms that mattered:
  - Read `self->motion` directly in the track-handler loop (the original reloads the clip on
    every pass).
  - Take the quaternion save slot into a pointer before `hhObjectQuatGet`.
  - Wrap the first loop's body in `do { } while (0)` (it only changes scheduling).
- **Calls with no arguments:** when the original calls a function without setting up `a0`..`a2`
  (the caller's own arguments pass through), declare the callee unprototyped and call it with
  no arguments: `func_00117E70()`, and `func_00127708()` in the update's blend path.
- **Varargs:** no `stdarg.h` ships with ee-gcc 2.96. Use `__builtin_va_list` and
  `__builtin_stdarg_start(ap, fmt)` (hhTextPrintf). `__builtin_saveregs` is not supported on
  this target, and `__builtin_next_arg` points at the incoming area, not the save block.
- **ctype:** index the table as `(D_00215280 + 1)[c]` to get the per-use `lui` with a `%lo`
  of `D_00215281`. The integer parser `func_00132288` then needs the `.align 3` old-as
  workaround: without it, the first lookup's `lui` is assembled as `lbu`, even in match.py.
- **hhfont:**
  - HHFontSet +0x18 is the cell count, +0x1C the glyph data after the code map.
  - HHFontChar is {u16 code, short refcount}.
  - The parser comments the info block, not the char buffer, as "Font Char Buffer".
  - The light handler `func_001176C0` (guarded) is 14 instructions off, all in the 8-bit
    colour case. It extracts green as `(rg << 16) >> 24` with floats ordered r, g, b; the colour
    track has the same sequence, so a shared helper is likely.
- **hhtext work block ("td"):** cols/rows (+4/+6), cursor (+8/+0xA), colour (+0x14),
  fput_max/fput_idx (+0x18/+0x1A, names from the asserts), drawn count (+0x1C), size (+0x1E),
  font, sprite primitive, owner, background object, and a per-row slot table (+0x38). The
  16-byte character records start at +0x3C: {x, y, cell, pad, tex flag, r, g, b, a, pad}.
  - With r/g/b/a as plain byte fields, gcc's own addressing gives the original's +0x30 loop
    base. An earlier workaround that indexed one record back is no longer needed.
  - The colour is written as `*(int *)&c->r`. An int store does not alias `self->work`, a byte
    store does, which decides whether the loops reload the work pointer.
- **Guarded in hhtext:**
  - hhTextPuts: the original duplicates the loop entry into both arms of the object check.
  - hhTextLinkTexAdd: 19 instructions of scheduling.

### Assembler emulation, texture, sprite, profiler and debug print units (2026-12-02, session 4)

- **The original assembler never filled a delay slot with:**
  - a volatile memory access. gcc brackets each one with `#.set volatile` / `#.set novolatile`
    (commented out for GNU as).
  - the last instruction of a multi-instruction macro: `la $r,sym` or `la $r,sym($r)`, or a
    load/store at a large constant address such as `sw $4,1879048204`.
  - `tools/fix_sections.py` now wraps both in `.set noreorder` / `.set reorder`, which stops our
    old gas from swapping them. The full build was unchanged by it, and it fixed the four
    hhobjmot key writers (`func_00127BB0/127D08/127E10/128038`), which had been guarded for this
    exact symptom. Hardware registers (`T0_COUNT`, `T0_MODE`, `D_STAT`) are therefore written as
    `volatile` pointers, as in Sony's eeregs.h.
- **Still unexplained:** an unsigned-to-float conversion leaves `cvt.s.w` out of the following
  `b` delay slot in the original (`func_0012E7B0`, guarded).
- **Float literals:** gcc 2.96 rounds decimal float literals imprecisely. `9179.686f` gives
  0x460F6EBE; the exact value `9179.6865234375f` gives the original 0x460F6EBF. Write the exact
  value printed from the bit pattern.
- **Builtins:** `strcpy` and `strcmp` are mapped in config/undefined_syms.txt. The builtin
  `strcpy` of a constant string is inlined (`ldl/ldr` + `sdl/sdr` + `lh/sh`), as in the profiler.
  `__builtin_abs` gives the original `bltzl; negu` (a plain `if (d < 0) d = -d` gives `movn`).
- **Copies that stay on the stack:** `float s[2] __attribute__((aligned(8)));` with
  `*(HHSpriteVec2 *)s = *(HHSpriteVec2 *)self->scale;` reproduces `ld; sd; lwc1 0(sp)`.
  A struct local is kept in registers instead.
- **TU boundaries:** the automatic split puts functions that reference no strings in the
  preceding unit. config/manual_tus.txt now starts hhsprite at 0x12f490 (refresh, draw, class
  callbacks). Splat only writes .s files for functions the C file includes, so add the
  INCLUDE_ASM lines first, then run `configure.py --split` again.
- **Header block padding:** a warning-only header block (`EVA2_NO_HHMODEL`) ends 4 bytes before
  an 8-byte boundary. When the next rodata is still INCLUDE_RODATA data, add
  `__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 8\n# EVA2-ASM-END\n");` (hhdprint),
  or convert that data to C (a local array initializer is emitted in place).
- **hhprofil.c** is Steve Rabin's Game Programming Gems profiler (ProfileBegin/End, dump,
  StoreProfileInHistory, GetProfileFromHistory) with 20 samples. The published code matches
  almost line for line; `assert(!"...")` explains the paired message and `!"..."` strings.
  The meter draw `func_0012EB78` is still assembly.
- **hhsprite work block (0x38):** material, origin u/v, create argument, cell, primitive and
  its draw callback, draw rectangle (+0x1C), flip flags (+0x24), and the cache the draw uses to
  skip rebuilding (+0x28 cell, +0x2C colour, +0x30 rectangle).
- **hhtex file:** 12-byte header {magic, header size, record count, cell count, named flag},
  then records {id, cell count, pad, optional 8-byte name} followed by their cells; ID -1 fills
  the texture's own cells, any other ID creates a sub-texture linked to it.
- **Still guarded:**
  - hhtex: the parser `func_0012FF90` (2 stores swapped) and `hhTextureLoadFromFile` (two
    constants in swapped s-registers). Permuter results that duplicated code under an
    always-true condition were rejected.
  - hhsprite: the class handler (2 instructions) and the two key-seek track handlers.
  - hhprofil: `func_0012E7B0` and the meter setup `func_0012E208` (3 instructions).

## Mesh, draw link, 3D primitive and fade units (2026-12-02, session 5)

- **Complete:** hhmesh.c (mesh table and the clip/fog getters), hhdrawlk.c (including the
  assert reporter `func_00134B58` and the unnamed debug printf at 0x134C00), and hhprim3d.c.
  hhfade.c has 34 of 38 functions in C.
- **hhmodel.h** now defines `hhObjectTypeGet` and the real `hhModelUseTexWaitSet` (work +0x1A0)
  and includes hhobject.h. Units that never call it still emit only its strings.
- **Constant-size `__builtin_memcpy`** is what the engine uses for packet and vertex copies.
  It gives alias set 0 (the original reloads `pd->vtx[0]` after every copy) and the minimum
  alignment of both pointers (`ldl/ldr` + `sdl/sdr` for a `u_int *` packet pointer).
- **GS macros:** PRIM is built with Sony's `SCE_GS_SET_PRIM` (u_long arithmetic). A plain
  `kind | 8 | (tex ? 0x50 : 0x40)` folds the OR into both arms.
- **`__FUNCTION__` names the function.** An assert inside an unnamed function stores its real
  name, so the rodata is wrong until the function has that name. Add it to
  config/symbol_addrs.txt (`hh_particle_mesh_packet_create`, from the assert).
- **Implicit-int callees:** declaring `func_001099D8` as returning `int` (the permuter found
  it) fixed a v0/v1 swap in HahiG3DPrimDraw. That is consistent with calling an undeclared
  function.
- **Byte-sized bitfields:** hhfade's flags and mode at +0x10 are `unsigned int flags : 8;
  int mode : 8;`. Byte access with no extra masking, and `flags = 1` is a single `sb`.
- **Store order:** when only the stores' scheduling or registers differ, a pairwise-swap search
  over the statement order (tryv.py with every swap of the best order so far) converges in a
  few rounds (hhmesh's clip/fog init, hhfade's controller create).
- **TU boundary:** config/manual_tus.txt starts hhfade at 0x137888. The eight functions from
  there call the fade controller and work functions; 0x1376e0 is the last user of hhtask's
  strings. 0x1388E0..0x138BA8 is a separate 'C' class built on hhscene (screen clear), left in
  hhfade.c.
- **Still open:**
  - The key-seek track loop: hhsprite 0x12F7D8/0x12F888, hhfade 0x1378F8/0x1379F8/0x138A18,
    and hhobject's seek inline. The original keeps the frame in one register for the backward
    loop, compares the `lh` key directly with the `lhu` clip end, and walks a second copy of
    the key pointer. Neither expression-only forms nor the permuter got close (best 1350).
  - The hhfade update `func_00137DB8`: the original computes the reached test in both arms and
    branches once; every form tried duplicates the done block.

## Task, file, particle, material, bone and sample units (2026-12-02, session 6)

- **New C units:** hhtask (MotionLink and the task manager), hhfile (64 of 65), hhpartic
  (accessors, the random number generator, the quad draw guarded), hhmater (material, complete),
  hhbone (bone binding and per-frame bone matrices, complete), and the five HahiG sample-program
  units after hhprim3d (menu and task samples complete; 3D-model, primitive and sprite samples
  partly guarded). The samples keep their unk_ names (no file-name strings).
- **TU boundaries (config/manual_tus.txt):** hhmater 0x133cd0 and hhbone 0x134c90 are named
  guesses. hhdrawlk starts at 0x134150 (its class handler, lookup and priority sort). hhtask
  starts at 0x1354B8: the MotionLink class callbacks are registered by `func_00135A90` and the
  "MotionLink" string opens hhtask's rodata. When a boundary moves, splat writes assembly only
  for functions the C file already names, so move the INCLUDE_ASM lines (and splat's empty C
  functions) by hand before re-running `configure.py --split`.
- **Unaligned macros:** a packed 64-bit field (`u_long v __attribute__((packed))`) makes gcc
  emit `uld`/`usd`. tools/fix_sections.py now keeps their last instruction out of delay slots,
  like `la` (hhmater's UV copy). ninja does not track tools/fix_sections.py; after changing it,
  delete build/src/**/*.o so every C object is rebuilt and checked.
- **No sibling calls in the sample units:** every sample function ends in a plain `jal`, so the
  last call goes in `do { } while (0)` (implicit int did not prevent it there).
- **Unnamed empty functions:** the `jr $31; nop` after the task sample's endless loop is a
  separate empty function at 0x13ED00 with no symbol. A unit whose text is 12 bytes short at
  the end is the hint.
- **memset by name:** gcc 2.96 clears a `= { 0 }` vector initializer with a call to `memset`,
  which config/undefined_syms.txt maps to `func_001BD148`.
- **Float literals:** gcc 2.96 rounds decimal literals down by one ulp at times. -PI as
  0xC0490FDA is `-3.1415926f` (`-3.1415925f` gives ...FD9); `0.1f` gives the original 0x3DCCCCCC.
- **One-bit flags:** the object scale flag (bit 21 of +0x104) is set as a bitfield, which
  gives the original and/shift/or; a plain expression folds to a constant select. The
  original's exact 0/1 branch shape (bc1f then bc1t) is still not reproduced.
- **Register shapes that mattered:** reusing one object variable for `self` and each bone puts
  the bones in s1 (hhbone `func_00135180`); `&w->bonemtx[nb * D_00215828]` (array index, not
  pointer + int) gave the original multiply order.
- **tools/tryv.py** now skips empty variants. Before, an empty variant file deleted the function.
- **Still open:** the key-seek track handlers (MotionLink `func_001354C0`/`func_001356C8`,
  hhpartic `func_00139AD8`), hhfile's unreduced index loops (`func_00113D48`, `func_00113DC0`),
  the sample units' prologue and register scheduling (`func_0013D958`, `func_0013DDC0`,
  `func_0013E780`).

## GS, USB, memory card, voice, display and network units (2026-12-03, session 7)

New C units, in address order: gsprim (GsRegPacket/GsLoopPacket), unk_2039a0 (2D object
samples), gsprim2, gsenv (GS environment registers and the BMP screenshot), unk_203c60 (debug
snapshot), eeusb, memcard (libmc wrappers), adpcm (voice streaming over RPC 0xA1FA0101),
unk_142090 (display packets, text only) and unk_2040b0 (debug network link and printf).

- **Text-only units:** config/manual_tus.txt accepts `-` as the rodata start (unk_142090).
  tools/split.py places such a unit in the text list by address. Its C file needs
  `#define EVA2_NO_HEADER_STRINGS` because it has no rodata for the header block.
- **tools/guard.py** matches only definitions: a definition starts in column 0 with no
  parentheses before the name. Before, `if (f(x)) {` inside another function could be wrapped.
- **Float literals truncate:** the compiler rounds decimal float literals toward zero, so the
  original's 0x3F4CCCCC is plainly `0.8f` (round-to-nearest would give ...CD). Read an odd
  constant in a draft (0.79999995f) as a round number first.
- **GS bitfields:** a GIF tag NLOOP set through a `u_long NLOOP:15` bitfield keeps the signed
  `lh`. Copy the tag template as `struct { unsigned int w[4]; } __attribute__((aligned(16)))`
  (no u_long aliasing) to move the mask load above the copy. A 14-bit XYZ2 X/Y bitfield (not a
  mask expression) keeps 0x3FFF in a register for the insert (the blur pass).
- **Struct members, not offsets:** a member at the right offset (`D_001D88D0[1].xy0.X`) gives
  `ld/sd off(base)`; a cast of `(char *)&pk + n*16` gives separate address registers. A packet
  copy `*p = p[-1]` (destination pointer) gives the original copy loop.
- **Store order:** write patch statements in the order of the original's stores (the display
  packets' Y patches). The exception is a store that ends up in a delay slot: the source order is
  then reversed. `tag[2] = 0; tag[3] = 0;` before a `jr` gives `sw 12` then `sw 8`.
- **Return shapes:** `if (r != 0) return -1; return size;` gives `xori r,r,0; movn`; `if (r == 0)
  return size; return -1;` gives `movz`. A ternary gives neither. The memcard wrappers and host
  requests match only with early returns.
- **Failure blocks:** a chain of `if (f() < 0) { cleanup(c); return 0; }` blocks (one per check)
  matches where `||` does not. Cross-jumping merges the calls but leaves an argument setup per
  check.
- **Separate failure returns:** `if (x) { a(); return 0; } b(); return 0;` gives a `v0 = 0` per
  branch (eeusb's overlay loader).
- **The permuter compiles without fix_sections.py:** a score of 0 is not a match. Run match.py
  on its source (the blur pass scored 0 and still differs in two registers). `timeout` kills
  only permute.sh, so stop the workers with `pkill -f decomp-permuter/permuter.py`.
- **Still open:** register-allocation near misses (gsprim `func_0013EF70`, eeusb
  `func_00140350`, memcard `func_001410F0`, adpcm `func_00141BA0`/`func_00141E98`/
  `func_00141F20`/`func_00141F98`, the display copy helpers, the network send and receive
  loops `func_00143210`/`func_001432F8`).

## Debug image, file and text units (2026-12-03, session 7, continued)

unk_204670 (image viewer), unk_204880 (debug primitives), unk_204950 (primitive control,
image table), bind, unk_204b60 (file access by device, keyed tables) and text (word
substitution, debug fonts, message words) are C. The next asm unit is code (0x1480A8).

- **Direct indexing:** this author writes `tbl[i]->field` and `fonts.slot[i].field` every time,
  never a local pointer. Repeated `D.slot[i]` gives the original `addiu base; addiu +4; addu`
  address in an s-register and the reloads after calls; a local pointer or `&D.slot[i]` folds
  the +4 into `%lo` or keeps the value. Try it first for any table code.
- **Inline helpers in the primitive builders:** coordinates and colours read through
  `static __inline__` helpers that take `int *` / `DbgColor *` give the original's
  `addiu a0,a1,8` style pointers. Colour packing is `a << 24 | b << 16 | g << 8 | r`.
- **Unit-end rodata padding:** when a unit's last string ends off a 16-byte boundary and the
  next unit's rodata starts 16-aligned, end the C file with
  `__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");`. A header
  block that ends 4 bytes before a jump table also needs one at the top (unk_204950).
- **__FILE__ strings:** splat leaves `INCLUDE_RODATA` for the file name string (D_00204B08,
  "bind.c"). Once an `ASSERT` in C emits it, delete that INCLUDE_RODATA and add the symbol to
  config/undefined_syms.txt if a guarded function still uses it.
- **Argument evaluation:** gcc evaluates call arguments left to right here; when the original
  calls the last argument's function first, compute it into a local before the call
  (bind `func_00146B30`). For a value from a call used in a store expression, a local for the
  whole expression (`a = v | (f() >> 24) << 24 | ...;`) moves the reloads after the call.
- **Dispatch by mode:** a switch with a result variable, cases in the original's code order
  (ALT, HOST, CD) and `do { } while (0)` around the one call that is not tail-called.
- **Dead loops:** `for (i = 0; i < n; i++) w = &tbl->words[i];` reproduces a loop whose
  debug body was compiled out (the address is computed and discarded each pass).
- **match.py and zero stores:** two `sw zero` stores in swapped order passed match.py and
  failed the full build (unk_204950 `func_001467F0`). Run the full build before committing.
- **Still open:** text `func_001474A8`/`func_001477F8` (address order, no strength reduction),
  `func_00147A20`/`func_00147B78` (`base+16` kept in a register), unk_204950 size lookups.

## Interpreter opcodes, malloc, sprite slots and sample tests (2026-12-03, session 7, continued)

Units converted: unk_204f00 (code opcodes), four header-only units unk_2050c8..unk_2052f0,
unk_2053a8 (sample tests), malloc, unk_14b218 (sprite slots). Progress 1084/3773 functions.

- **mflo/mfhi and delay slots (tools/fix_sections.py):** gcc writes the `mflo` that ends a
  division as its own instruction, and our assembler moves it into a following `jal` slot. The
  original binary never has an `mflo` in a delay slot (all 14 are outside), so fix_sections.py
  now wraps `mflo`/`mfhi` like the other macro tails. Every C object was rebuilt with it.
  ninja does not rebuild objects when fix_sections.py changes: delete `build/src/**/*.o`.
- **Caller address:** `__builtin_return_address(0)` reads the saved slot; the original copies
  `$31` at entry. Use `__asm__ __volatile__("move %0, $31" : "=r"(ra));` as the first
  statement (malloc's named variants).
- **Out-of-line inlines and rodata order:** a `static __inline__` function's strings are emitted
  where it is defined (code.c's trace helper, malloc's block print), so a string can precede
  the file name string. A varargs inline is never inlined and lands at the end of the file.
- **Volatile globals:** a global reloaded before each use across stores through pointers is
  volatile (malloc's frame counter D_001D3A38). Guarded code may still differ with volatile.
- **Text-only units:** a new unit without rodata needs `#define EVA2_NO_HEADER_STRINGS` before
  `#include "common.h"`, or the header block shifts every later string (unk_14b218).
- **Shared spans:** one `__FILE__` span can hold two units. malloc.c's rodata starts at its
  first string; the sample unit before it keeps the header block (manual_tus.txt).
- **Float literals:** the compiler truncates decimal float literals: `3.14159265f` gives
  0x40490FDA.
- **Range tests:** `if (sel >= 0) { if (sel < 15) { ...; continue; } } break;` keeps two
  signed tests; `sel >= 0 && sel < 15` becomes one unsigned compare.
- **Loops that count down with a separate value:** `for (yy = y - 0x100, i = 0x200; i >= 0;
  i--) f(yy++);` (the original's y and count registers).
- **Heap walks:** `for (b = my.heapadrs, b = NEXTBLK(b); ...)` gives the original's registers;
  `NEXTBLK(my.heapadrs)` does not.
- **Still open:** malloc `func_0014A420` (copy of `n`, bnel fill), heap init `func_0014A328`
  (store order), stats `func_0014A910`/`func_0014AF30` (registers), unk_2050c8/unk_205238
  table adds (`&D + 4` kept in a register).

## EzSprite, windows, text windows, menus and cursors (2026-12-03, session 7, continued)

Units: ezsprite (0x14b218, merged with the old unk_14b218), unk_205c98 (message windows,
0x14c008), unk_205d60 (text windows, 0x14ce48), choose (menus, 0x14d740), unk_205f70 (cursors,
0x14ec68). Progress 1196/3773 functions.

- **Unit boundaries from bss:** functions without rodata references belong to the unit whose
  bss table they use. Tables follow link order (D_002CB2D8 windows, D_002CB360 text windows,
  D_002CB660 menus, D_00314260 cursors, D_00314660 unk_206028). A header-only rodata block
  (unk_205d60, unk_205f70) marks the unit that starts at the first function using the next table.
  Set text starts in config/manual_tus.txt; for a C unit, move INCLUDE_ASM lines by hand.
- **match.py and large offsets:** `%hi(D_002CB660+0x48b80+...)` shows as `lui 0x32` in
  match.py where the linked build has 0x31 (one SHAPE diff per access). Trust the full build.
- **Old-as lui->lw bug** appeared in three places in unk_205d60 and in unk_205c98 once the
  file had header strings; `.align 3` before each affected function (all 8-aligned already).
- **Default draw priority:** the "-1 means 0x18" argument of window/text/menu/cursor creation is
  a draw priority. `if (prio < 0) prio = 0x18;` placed first inside `if (sno != -1)` matches
  (choose `func_0014DAB0`, cursor `func_0014EF40`); before the check or as a ternary it does not.
- **`while (1)` vs `for (;;)`:** the menu loop (choose `func_0014DDF8`) only lays out like the
  original with `while (1)`; `for (;;)` puts the body behind a jump.
- **Pad reads:** `static __inline__ unsigned short padheld(void) { return D_00215804; }` and
  the same for D_00215814 (repeat). A plain read in the expression allocates differently.
- **Others:** reuse a parameter instead of a new local (`sel = sel != 0;`); compute a clamped
  argument into a local before loading the object pointer; a ternary return gives the
  original's separate `li v0,-1`; `h / 2` written twice (CSE) instead of a `half` local.
- **Still open:** window resize `func_0014C408` (w/h register copies).

## Number input, utilities, yes/no, assert, sprintf, archives (2026-12-03, session 7, continued)

Units: unk_206028 (number input, 0x14f380), unk_2060e8 (utilities, 0x14faa0), unk_2061a0 (yes/no
prompt, 0x14fd68), unk_206268 (assert handler, 0x1501b0), unk_206338 (message buffer, 0x1502d8),
unk_2063f0 (sprintf, 0x150388), unk_2064a8 (archive slots, 0x1509a0). Progress 1236/3773.

- **Header-only units again:** the three header-only blocks after unk_206268 match the function
  groups split by bss (D_00314680 buffer, no bss for sprintf, D_00314E88 archives).
- **Empty functions:** splat writes a zero-body function as C (`void func_X(void) {\n}`) and
  can fold it into the previous asm function; when composing, drop the generated copy.
- **newlib ctype:** the ctype table is newlib's `_ctype_` at 0x215280 and the macros index
  `(_ctype_ + 1)[c]` (`D_00215280` in config/undefined_syms.txt). With `D_00215281[c]` gcc keeps
  the table address in a base register; with `(D_00215280 + 1)[c]` it forms it at each use, as
  the original does. This fixed code.c `func_00148668`.
- **varargs:** `typedef __builtin_va_list hh_va_list;`, `__builtin_stdarg_start(ap, last)` and
  `__builtin_va_arg(ap, type)` (8-byte slots) work in ee-gcc 2.96 (not in 2.9-991111). The assert
  handler `func_001501B0` uses `ap` on a path where it was never started; keep that.
- **Interpolators (unk_2060e8):** `if (t < n) { if (n > 0) return ...; return to; } return to;`
  gives the original's two returns (a single `&&` shares one `j $31` behind a label, and the
  assembler cannot fill its delay slot).
- **abs:** `a = v < 0 ? -v : v;` into a new local gives the branch form (`bgez`); `if (v < 0)
  v = -v;` gives `movn`. `if (v < 0) flags |= 1;` gives `slti`; `flags |= v < 0;` gives `srl`.
- **Reported matches:** batch_match.py reported func_00150308 as a match that was not one; the
  full build caught it. Check a unit's functions one by one with match.py when the build fails.
- **Permuter:** `pkill -f decomp-permuter/permuter.py` in the same command line kills that
  shell too; use `pkill -f "[d]ecomp-permuter/permuter.py"`. Adopted: unk_206028 `func_0014F9D8`
  reuses its `value` parameter for the result (same behaviour).
- **Still open:** number-input loop `func_0014F758` (registers of the cached fields), ease
  out/in `func_0014FAF8`/`func_0014FB68` (registers), string pad `func_001503D0` and the sprintf
  loop `func_001507C8` (default case store kept apart from the plain-character store).

## Game units: gmmemory, cpget, gmsave, gmdebug (2026-12-03, session 8)

Units: gmmemory (0x151380), unk_206778 (0x1523d8), cpget (0x152de0, a unity of cpget, cpparams,
cprel, cpdesire, cpconst and gmchara), gmsave (now 0x159d20) and fcimfunc (0x15b328; its own
`__FILE__` is "gmdebug.c"). Progress 1561/3773 (41.37%), 189124/556196 bytes.

- **Sibling calls.** gcc 2.96 expands a call in tail position twice (normal and sibcall) and
  `sibcall.c` can still reject it later. The two outcomes differ in more than `j` vs `jal`:
  - A rejected sibcall keeps the tail-call argument order (`lw a1` first, `lhu a0` in the jal
    delay slot). `do { call; } while (0)` stops the attempt at expand time instead, and gives
    the other order (`a0` first, often with an extra copy of the pointer).
  - Any address-of a local or parameter that reaches RTL sets `current_function_uses_addressof`,
    and sibcall.c then drops every sibling call in the function. `{ void *u = &param; }` does
    that without changing the code (`GM_NO_SIBCALL` in gmsave.c and fcimfunc.c). `(void)&p;` is
    folded away and does nothing.
  - `return f();` where f returns a narrower type than the caller (short, char, float into int)
    is also not a sibcall, with the tail-call argument order.
  - In a switch, `case: f(); return;` tail-calls but `case: f(); break;` does not.
  - Indirect calls through a table are never tail calls.
  Decide per function from the asm: the cpget parts, the gmsave chunk handlers and several
  gmdebug functions never tail-call; wrappers elsewhere do.
- **beq vs beql proves file order.** `if (...) f(x, "s");` with `ld ra` in the delay slot of a
  plain `beq` only comes out when f is defined earlier in the same file (reorg then knows f's
  register use); with f extern, reorg uses `beql`. gmsave's `func_0015A2D8` needed
  `func_00159D30`, which moved gmsave's start from 0x159da8 to 0x159d20
  (config/manual_tus.txt). Look for this when a lone `beql`/`beq` difference remains.
- **mflo1/mfhi1 never sit in a delay slot** in the original (0 of 39). tools/fix_sections.py's
  MACRO pattern now includes `(mflo|mfhi)1?`.
- **Block copies:** gcc 2.96 drops the runtime `(src|dst) & 7` test of a struct copy only when
  the type is 8-aligned; `typedef union { Chara c; long long align; } CharaSave;` gives the
  original's straight `ld`/`sd` copy (cpget `func_00159AD8`).
- **Unreferenced strings** that an asm function's rodata no longer carries can be kept in
  place with `__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.asciz \"...\"\n# EVA2-ASM-END\n");`.
- **Accumulated sums:** gmsave's date-to-minutes (`func_0015AEC0`) only matched written as
  `n = d->day - 1; n += tbl[m]; n += y * 365; n += y / 4; n -= y / 100; n += y / 400;`; one
  expression reassociates the constant.
- **Store order:** for a run of stores into a fresh struct, try all orders with tryv
  (gmsave timers: 120 variants, one matched).
- **String switches:** gmdebug's name functions are jump tables whose cases each return a
  string. The case order in the source is the order of the case bodies in the code, which is
  also the string order in rodata. `tools/gensw.py TU FUNC - ARG` writes such a function from
  the jump table, the case bodies and the rodata strings; then remove the INCLUDE_RODATA blocks
  the C now emits.
- **`ei`:** `__asm__ volatile("sync.l\n\tei")` at the end of a void function lets the assembler
  move `ei` into the `jr` delay slot; wrap it in `.set noreorder` / `.set reorder`.
- **Arraysize:** gmdebug's assert `ret<Arraysize(message)-1` compares signed (`slti`), so its
  Arraysize casts to int.
- **Permuter:** it cannot parse a base file with implicit-int definitions (gmsave); it exits
  at once.
- **Game bugs kept:** cpget `func_001569D8` passes `cid` where `id[i]` was meant;
  `func_001597E0`'s printf has one more %d than arguments; the gmmemory selections compare the
  candidate's own field.
- **Still open:** cpget's relation gatherer `func_00153F60` (572 insns) and `func_00154DA8` (566)
  are asm. Guarded drafts:
  - gmsave: the loader `func_00159DA8` (the original keeps the assert strings in the loop), the
    date chunk `func_0015A128` (one store's schedule), the date split `func_0015ACB0` and the
    one-shot timer `func_0015B208` (registers).
  - gmdebug: the number-change callback `func_0015C280`.
  - cpget: see the guard notes in src/cpget.c.

## gmmain, gmbattle, game setup (2026-12-03, session 8, continued)

Units: gmmain (0x15c348, the mode loop), gmbattle (0x15ccc0), unk_208a38 (0x15d960, game
setup/teardown). Progress 1652/3773 (43.78%), 194928/556196 bytes.

- **Large offsets from a base register are assembler macros.** gcc writes a field far into a
  big struct as `sd $3,330928($5)`; the assembler expands it to `lui $at; addu $at,$at,$5; sd`.
  The original never put that last store in a delay slot. tools/fix_sections.py now treats any
  load or store whose offset does not fit in 16 bits as a macro (the clean full build stayed
  byte-identical).
- **Loop test copied to the top or not.** gmmain's mode loop jumps to its test at the bottom.
  `while ((name = tbl[mode = cur]) != NULL)` and the for/while variants all had gcc copy the
  test to the top; writing the exit code inside the loop
  (`while (1) { ...; if (name == NULL) { exit code; break; } ... }`) gave the original layout.
- **Volatile per unit.** The frame counter D_001D3A38 is volatile in malloc.c but not in gmmain
  (its read sits in a jal delay slot there). Declare it per unit from the evidence.
- **One struct or separate globals.** Fields reached as `sym+const` from one base in a register
  (`lui 5; addu; lw 0x0C9C`) belong to one struct (gmmain's view of the game state at
  D_00333A30). A block addressed by several unrelated symbols (D_00384738, D_0038473C,
  D_00384B1C) was separate globals: with one struct gcc keeps a common base in a saved register.
- **A callee's return type changes register allocation.** A call whose int result is unused
  still ties up v0 in the caller's allocation: the compare before a loop branch moved between v0
  and v1 (bnel vs bne) depending on whether the debug print (gmbattle `func_0015D400`) or the
  texture release (unk_208a38 `func_0015DA08`) was declared int or void. Each unit declares
  them its own way.
- **Ranges:** `if (uid >= 6 || uid <= 0)` folds into one unsigned range test; the original's
  two separate compares came from `if (uid >= 6) goto bad; if (uid <= 0) { bad: ... }`
  (gmbattle `func_0015D338`).
- **Constant hoisting:** in gmbattle's slot reset the -1 is loaded before the loop counter;
  that needs a local assigned first (`int none = -1;`), a permuter result.
- **batch_match.py** reported gmbattle `func_0015D020` as matching when match.py said DIFF
  (second time, after session 7). Check new units with match.py per function and always run
  the full build.
- **Still open:** gmbattle's event-callback copy `func_0015D880` (the copy's last `sw` lands in
  the jr delay slot; the original assembler kept it out; no other evidence for a rule yet).

## memstr and memfind (session 8, continued)

- **Implicit int and the permuter.** The permuter cannot parse a definition with no return
  type. An explicit `int` with no `return` compiles to the same code, so write that before
  running permute_setup.py.
- **Default, then override** gives movn/movz: `cat = dflt; if (tbl) cat = x; if (c) cat = y;`
  (memstr word categories). if/else chains gave branches.
- **Old-as bug in a game unit:** memstr `func_0015E700` needed `__asm__(".align 3");` (a lui
  assembled as lb at 0x15E772, full build only).
- **Asserts stringize the whole expression.** `ASSERT((p = alloc())!=NULL)` matches in match.py
  (string addresses are masked) but emits a different string and shifts every later string in
  the unit; the original string "memlist!=NULL" means the assignment is a separate statement.
  Read the strings with tools/strs.sh and set `#line` so `__LINE__` falls on the assert.
- **Boolean returns:** `return !(a < b);` and `return (a < b) == 0;` gave `xori v0,v0,1`;
  the original's `sltiu v0,v0,1` came from `if (a < b) return 0; return 1;` (memfind
  predicates). A two-compare window needed the bounds in named locals in source order
  (`from = today - 1440; to = today - 1;`).
- **Switch predicates:** a `switch` whose out-of-range path returns 0 directly (`beq; nop` to a
  shared `jr ra; li v0,0`) wanted `default: return 0;` written first and no return after the
  switch.
- **Wrapper argument order:** the wrappers `func_0015F670`/`func_0015F688` showed which
  argument each inserts (a NULL out pointer last, a 0 `who` second) by the register moves.
- **Statement order shows in scheduling:** in the person ranking the `score[i] = rel[i] * r`
  store came before `order[i] = i` (the `i*4` was computed first); in the copy loop
  `for (j = 0, i = 1; ...)` versus `for (i = 1, j = 0; ...)` changed the init order.
- **Still open:** memstr `func_0015E260` (registers hold `&range[1]` and the table base) and
  `func_0015E7A8` (the word-index address is summed in a different order; a 10-minute permuter
  run got no closer than score 50).

## Card manager, message window, faces (session 8, continued)

- **Pad reads through a cast.** `D_00215800` declared as an array or a struct did not match the
  card check; only `((unsigned short *)&D_00215800)[n]` did (the `PAD_TRG`/`PAD_HOLD` macros in
  unk_209240.c and unk_209790.c).
- **Rodata padding at unit edges.** unk_209790 and face end their rodata on a 16-byte boundary,
  and face's first jump table (blink) starts on one too. A unit that comes up 8 bytes short
  (the next unit's `%lo` fields are off by 8) needs
  `__asm__("# EVA2-ASM-BEGIN\n.section .rodata\n.balign 16\n# EVA2-ASM-END\n");` at the end of
  the file, or before the function whose jump table starts late. splat shows such padding as
  `.asciz ""` entries after the header block.
- **A sibcall at the end of a guarded body:** `if (p != NULL) { ...; f(); }` tail-calls `f`
  where an early `return` before the body did not (unk_209790).
- **Compare chain vs jump table:** gcc used a jump table for a dense `switch` over `$a/$b/$c/$n/$m`
  name codes; the original compares one by one, so write an if/else chain.
- **Do/while(0) inside a switch case** stops the tail call of a case's last call (face blink),
  the same trick as at the end of a function.
- **Struct layout from the callback argument:** the per-frame task gets one pointer, and its
  callee reaches both animation tracks from it (`+0x0C`, `+0x28`), so the task id, parts sheet,
  flags and both tracks form one struct (`FaceParts`). With two separate structs the parts
  load and free kept an extra base register.
- **The permuter cannot set up files with Shift-JIS strings** (unk_209240: the generated
  prototypes are mangled). Its 15-minute run on unk_209790 `func_00162210` got to score 440;
  not used.
- **Still open:** unk_209240 `func_00161070`; unk_209790 `func_00161E10`, `func_00162210`;
  face `func_00163098` (the face address `&my.face[sno]` is summed as `(work + 0x14) + sno*0x54`
  in different registers; a local `faces = w->face` came closest at 3 instructions).

## faceplt (session 8, continued)

- **Strict aliasing shows in store order.** gcc 2.96 `-O2` uses type-based aliasing, so a load
  from one struct may move above a store to another only when the types differ. In the plate
  open, `self->kao` had to be `int` while `lpparam->kao` stays `enum FaceExp` (its asserts
  compare unsigned), and both `pos` fields had to be an enum: the original moved exactly those
  loads above `self->used = 1`. If a store refuses to move, look for a type that aliases it.
- **Unsigned compares from enums:** `sltiu` where `slti` was expected means an enum or unsigned
  field (`state` is `unsigned int`; an enum type broke the aliasing order above).
- **Switch shape from the index type:** an enum `pos` with cases 0..2 gives the compare chain
  `==1, ==0, ==2` with no range test; `case 0: default:` sharing one body placed `x = 0` in the
  right delay slot. A switch that the original compiles to a jump table over 0..6 needs every
  case listed (`case 0: case 1: case 5: case 6: break;`); the table's case blocks also reload
  fields that a compare chain would keep in registers.
- **Float conversion register:** `t = self->timer; t /= self->dur;` loads the timer straight into
  the saved register; `t = (float)a / (float)b` used a scratch register first.
- **A value computed before a call lands in its delay slot:** the zoom-in squares `t` before the
  sine call (`s = t * k; t = t * t; s = sinf(s);`).
- **Stack vectors that alias everything:** the shake loop's vector is a union
  (`union { float f[4]; int i[4]; }`) passed as `float *` to an inline helper
  (`hhObjectTransAdd`); only that combination ordered the `flags |= 0x440000` access between the
  float loads and stores like the original.
- **Hoisted column base:** `(shake + 1)[k]` gave the original's separate `shake + 1` base
  register; `shake[k + 1]` and `shake[i][1]` folded the 1 into the load offset.
- **Empty do/while after a call** also stops a tail call: `f(); do { } while (0);` (a permuter
  find for the flag counters, where wrapping the call itself put the argument moves in the
  wrong order).
- **Guarding a function that owns the file name:** the guarded per-frame task emits
  "faceplt.c"; in the default build its INCLUDE_RODATA blocks sit around its INCLUDE_ASM and the
  later asserts use `FP_ASSERT`, which passes the symbol instead of `__FILE__`. The key tables
  are non-static `const` so the assembly can use them.
- **Still open:** `func_00163CE0` (the zoom-in's 146.0f and 255.0f constants get $f3/$f2 swapped;
  statement order, variable reuse, inline helpers and a 25-minute permuter run did not move
  them) and `func_00164978` (one store pair).

## Session 9 (2026-12-08): cp* person units, im, soft doubles

- **Units converted:** cpskill, cpitem, cpstate, cpmyster, cpmess, cpflag, cpreport,
  unk_20c2e8 (salaries), unk_20c3e0 (game counters), unk_20c498 (person predicates), bumpu
  (weighted random pick), im (inner-monologue events) and unk_20c8b0 (memory strengths).
  Header-only rodata blocks gave the text starts for unk_20c3e0, unk_20c498 and bumpu
  (config/manual_tus.txt).
- **Soft-float doubles:** the EE has single-float hardware only; `double` arithmetic calls the
  r5900 libgcc helpers by their own names: `fptodp` (float to double), `litodp` (int to
  double), `dpmul`, `dpsub`, `dpcmp`, `dptoli` (double to int). `pow` is newlib's wrapper at
  0x1B5348. All are in config/undefined_syms.txt. Negation compiles to `dpsub(0, x)`, and
  `if (d < 0) d = -d;` gives the original's dpcmp/bgez/dpsub sequence. `li.d` places the
  constant in .rodata itself (the curve's 1000.0 at D_0020C968).
- **Moves before a branch (fix_sections.py):** gcc leaves a call or branch in reorder mode when
  the instruction before it reads the previous call's result or sets an argument. Our gas then
  moves a `move` into the slot; the original never did (every soft-double helper call is
  `jal; nop`). fix_sections.py wraps a `move` in a noreorder region only when the next
  instruction is a reorder-mode branch or jump. Wrapping every `move` broke cpget through the
  old-as lui bug (the extra regions shift the assembler's internal layout), so keep the rule
  narrow. This unguarded cpget's `func_00153CC8`, which then needed `.align 3` before
  `func_00159668`.
- **Old-as lui bug, more:** one fix tends to move the bug to the next function in a run of
  small table getters. Check with `cmp -l` after each `.align 3`; put it on the definition,
  not a prototype.
- **batch_match.py regex:** it skipped any function that followed an empty body (`{ }`); 64
  functions were never checked (all were fine). Fixed.
- **Unused static inline varargs:** a static inline that a file never calls still emits its
  strings (gcc compiles the body to RTL first). im.c's "%s(" and ")\n" come from the script
  trace helper every opcode file includes.
- **Two-case cross-jumping (unk_20c498 `func_001680F8`, guarded):** the last case's flag test
  becomes `sltu`; the original branches and shares case 13's `return 0`. A permuter run (best
  120) found nothing.
- **Store order from register choice:** when only the order of a run of stores differs,
  brute-force permutations with `tools/tryv.py` (window `func_0016B308`: 120 orders, one
  matched; evseq `func_00170318`: the byte store last among the -1 stores).
- **Char arrays initialised from a literal** (`char room[] = "Ａ";`) are copied where they are
  declared: declare them inside the `case` that uses them (evseq `func_0016F318`).
- **Short `strcpy` of a literal** (`__builtin_strcpy(buf, "a")`) becomes `lhu`/`sh` of the
  string; each such string sits 8-aligned in rodata.
- **Debug print stubs:** the original passes a string to an empty function. Written as
  `void f(const char *, ...) {}` the varargs prologue saves a1-a3 (+0x3C bytes, the full
  build fails); `void f() {}` (unprototyped) matches.
- **`x & 1` on an unsigned char field** gives `andi 1; andi 0xff` (evseq step flag); a
  `static inline unsigned char` getter gives the same in one function but changes register
  allocation in another, so write the test inline.
- **`(u8)` parameters:** a callee parameter declared `unsigned char` makes the caller mask;
  a caller parameter declared `unsigned short` is masked once on entry (evseq `func_0016F780`).
- **Strings an asm function still needs** after its first user became C: add
  `D_xxx = 0x...;` lines to config/undefined_syms.txt (evseq "a"/"e"/"n" for func_00170390).
- **Float constants:** gcc 2.96 rounds some decimal literals differently: `0.6666666f` gave
  0x3F2AAAA9; `0.66666666f` gives the original 0x3F2AAAAA.

## Session 10 (2026-12-09): sound tables, saveload, battle map, status bars, eye-catch, days

- **Units converted:** unk_20e900 (sound-effect tables, scene sound), unk_20f7f8 (shake, fades),
  unk_20f8d8 (now loading), unk_20fa10 (Angel arrival), saveload (all C or guarded), gmbtlmap,
  ending, cprecord, cpsatis, unk_210f00 (battle status bars), unk_2110a0 (tutorial window),
  unk_211220 (eye-catch, day step), gmaround, unk_211480 (bobbing sprites), daysdisp. The next
  asm unit is unk_211668 (0x183948, 51 functions, a stream player).
- **fix_sections.py, unaligned stores:** an `sdr` that follows `sdl` never sits in a `jr` delay
  slot in the original; the rule unguarded gmmemory's clock copies.
- **tools/cc.sh:** `KEEP_S=1 .venv/bin/ninja build/src/X.o` keeps the compiler output as
  build/src/X.o.raw.s (and the fixed copy) for reading.
- **tools/permute_setup.py:** escapes both bytes of each Shift-JIS character (lead byte
  0x81-0x9F or 0xE0-0xFC); the permuter's C parser broke on them before.
- **Open pattern, base plus offset at run time:** the original sometimes keeps a table's base
  address in a register and adds a field offset to it at run time (`&D + 4` then the slot
  offset in saveload's slot helpers; `i*4 + 0x180` then the base in unk_211480
  `func_001830A0`). gcc 2.96 folds the offset into the symbol (`%lo(D+0x180)`) for every source
  form tried so far: struct fields, a pointer local, casts. Permuter runs reached 415 and 310.
- **Field reads before stores:** gcc 2.96 at -O2 uses strict aliasing. A store through `int *`
  forces later `int` fields to be reloaded, but not pointer fields. When the original reuses
  an int field across such stores, read it into a local first (daysdisp `func_001838A0`,
  ending `func_0017FDA0`).
- **Argument order sets evaluation order:** the EABI puts float arguments in $f12/$f13 whatever
  their position. A helper declared `(float from, float to, int t, int n)` gives the original's
  order of setup at its call sites; the same helper declared `(int t, int n, float, float)`
  does not (unk_211220 `func_00182500`).
- **Helper return types:** declaring a copy helper `void` instead of `void *` fixed a caller's
  scheduling (saveload `func_0017F758`, a permuter result). An undeclared `hhTaskTrans` is
  implicit `int` and changes which register the following loop test uses. Declare it `void`.
- **Implicit-int and guarded callees:** a guarded (asm) callee changes the caller's beq/beql and
  switch layout. Guarded functions need prototypes, or their callers get implicit
  declarations.
- **`goto` loops** keep gcc from hoisting constants and strength-reducing (saveload card check).
- **Counted loops:** `for (; n != 0; n--) f();` gives the original's `beqz; addiu -1; jal;
  bnel n` loop. `while (n--)` compares against -1 instead.
- **`?:` with constants:** `x < 20 ? 17 : 13` and `x >= 20 ? 13 : 17` differ (movz vs movn).
  `if (n < 1) n = 1;` gave `slt 0<n; movn`, but `n > 0 ? n : 1` did not.
- **pi:** gcc 2.96 reads `3.1415925f` as 0x40490FD9. Write `3.1415926f` for the original's
  0x40490FDA.
- **Old-as lui bug:** it moves with the layout. After any change near a `.align 3`, check
  `cmp -l`; removing an old align is sometimes the fix (saveload). gmaround `func_00183020`
  needed a new one.
- **Asserts in game files:** `#include "game_assert.h"` and use `#line N` to set `__LINE__`.
  When the message is Shift-JIS or names an enum that cannot be spelled in C ("cid==chr_レイ"),
  write the statement form with the string.
- **Guarded this session:** saveload D388, D9C0, DEC8, DF38, DFB0, E028, E0D0, E160, E210,
  E680, EA40, EF98; gmbtlmap FC20 (switch range check after the 0x10 case); unk_20e900 one
  function (mode tests); unk_211480 `func_001830A0`; daysdisp `func_00183378`
  (the -1 fill value is loaded before the loop counter).

## Session 11 (2026-12-09): stream player, model and character viewers, sequence editor

- **Units converted:** unk_211668 (movie player, MPEG/IPU callbacks, CD/host file layer),
  unk_211b08 (model viewer, split out of unk_211668 with a config/manual_tus.txt line: its
  rodata is a header-only block), chara, unk_211d50 (character viewer: main loop, menus,
  info window, presets, guide grid), unk_212260 (motion sequence editor) and unk_212380 (one
  stage-table lookup). Every game unit from hahig onward is now C or mixed. Still assembly:
  the low engine block 0x1001d8..0x110d08 (unk_1f6300.., kanoh, debug, pad, cdfile, cddir,
  pcfile, hig, higdma, dbbuf, texture, gsmem, gsbuf, misc, sound, soundbgm, soundstr) and
  hhprim.
- **Compiler per function:** `lui; addiu %lo; addu idx; lw 0` table indexing is ee-gcc
  2.9-991111 output; gcc 2.96 always emits the `lw $3,D($4)` macro form (tested: arrays,
  pointer locals, casts, inline helpers). unk_212380 (`func_00189968` and its table) is such a
  unit between 2.96 code and lib/hig. match.py and batch_match.py now take the compiler from
  config/manual_tus.txt (`--cc` or EVA_CC still override).
- **loop.c hoisting decides register choice.** loop.c moves an invariant (constant, `%hi`,
  address) only when `threshold * savings * lifetime >= loop insns`; identical constants in
  the loop are merged and their lifetimes summed, and CSE sharing one constant between two
  uses lengthens its lifetime. Read the decisions with
  `KEEP_S=1 tools/cc.sh ee-gcc2.96 "-O2 -G0 -dL" src/X.c build/tmp.o`, then
  build/esc/src/X.c.09.loop ("moved to" / "not desirable" per insn; `-dG` gives the gcse dump).
  - A conditional assignment is not hoisted: `col = 0x20FF0000; if (i % 100 == 0) col =
    0x40FF0000;` reloads the constant inside the loop as the original does (guide grid).
  - `c++; c--;` in one switch case (a permuter find) makes `c` set in the loop, so the add
    case's `&c->i34` stays in the loop (unk_212260 `func_00189310`).
  - Unsolved: the free camera `func_00188A98` hoists the angle offset 0x8000 (shared by its
    sin and cos conversions) where the original hoists the format string's `%hi` instead.
- **Entry pointers:** `ViewSeq *s = &c->seq[i]; f(s->rate)` gives the original's `addu v0,
  s0, off` (base first); `c->seq[i].rate` gives `off + base` (info window, note callback).
  With the result in a local first it also stopped the format string load being hoisted above
  the branch.
- **Local aggregates:** an initialised local array is copied at its declaration. When the
  original copies the template after other code, declare it in an inner block there (free
  camera rectangle). A `static const` local is emitted in .rodata before the function's
  strings; float pool constants follow them.
- **Unreferenced strings from compiled-out prints:** `static inline void view_dprint(const
  char *fmt) {}` called with a literal keeps the literal in .rodata (the viewer entry's
  `"\n"`). gcc 2.96 emits a literal when it expands the call.
- **Float literals** are truncated, not rounded: five significant digits from the hex value
  reproduce the constant (light directions). The EE's largest float comes from
  `6.805647e38f` (0x7FFFFFFF).
- **Store order:** try every order with tryv (720 orders of six stores took ~18 minutes). The
  natural element-by-element order matched for the viewer entry and the light preset after
  chained-assignment orders failed.
- **Tail calls:** `GM_NO_SIBCALL(var)` (an address-of) kept the original argument order where
  `do { } while (0)` changed it (`func_001877B8`, `func_001884A8`).
- **Callbacks after an endless function:** an `alabel` that splat leaves inside the previous
  function needs a `type:func` line in config/symbol_addrs.txt *and* an INCLUDE_ASM line in
  the C file before splat writes its asm file (`func_00186BD8`).
- **printf:** common.h's `eva2_event_callback_warn` calls `printf`; config/undefined_syms.txt
  now binds it to `func_001433A8`. The note-callback setter is written as an inline around it
  (unk_212260 `view_note_set`).
- **Guarded this session:** unk_211668 `func_00184710` (GetPicture error block moved before the
  loop body), `func_00185038` (read buffer address rebuilt from `%hi` at each use);
  unk_211d50 `func_00186CE8`, `func_00186F40`, `func_00188A98`.
- **Permuter results adopted:** unk_211d50 `func_001884A8` (entry pointer and a local for the
  product), unk_212260 `func_00189310` (`c++; c--;`).

## Low engine block: entry, sample menu, debug programs, event tests (2026-12-09, session 12)

Converted unk_1f6300 (main, restart), unk_1f6410 (the sample/test menu), unk_1f6ac0 (debug
programs and the game's main task) and unk_1f6ea0 (event test menus).

- **Functions hidden after endless loops:** splat folds a function that follows an endless
  loop (`b .L; nop` with no `jr ra`) into the previous one. The debug program table
  D_001D2928 and the user-main table D_001D2780 point at several of them. Look for code after
  the final `b` of a function whose last block never returns, give each a `type:func` line in
  config/symbol_addrs.txt and an INCLUDE_ASM line, then split. Symptom when missed: the C
  unit is shorter than the original although match.py says MATCH.
- **Frame then tail call:** `addiu sp; sd ra; ld ra; j f; addiu sp` is just `void g(void) {
  f(); }` (gcc 2.96 sets up the frame before it turns the call into a sibcall).
- **No tail call into a noreturn function:** an empty `do { } while (0);` after the call
  (`longjmp` in the restart function).
- **Frame size from an unused local:** a function with a frame and no use for it had an
  unused `GmDate` local (copied from its neighbour; func_00101720).
- **Unaligned rodata tables:** a local copy of a `{const char *, int}[4]` or a `const char
  *[5]` template from .rodata is an `ldl/ldr/sdl/sdr` copy; keep the template as
  INCLUDE_RODATA and copy from an extern struct of the right size. A 16-byte-vector table
  needs `.balign 16` before its INCLUDE_RODATA.
- **Unit-end padding:** a jump table at the end of a unit followed by zero words needs the
  `.balign 16` asm block at the end of the C file.
- **Unreferenced string in the header block:** emit it from a top-level asm block
  (`.section .rodata`, `.align 3`, `.asciz "..."`) after the include. A file-scope `const
  char x[] = "..."` works only while every function is asm: gcc 2.96 writes it after the
  first C function's strings.
- **Unused static inline helpers** emit their string literals at the definition, as the
  common.h header block does. Delete a helper that no variant uses any more ("○"/"×" moved
  the whole unit's rodata by 0x10).
- **Data-table strings before a function's strings:** move the INCLUDE_RODATA block for
  strings referenced only from .data to just before the first C function whose own strings
  follow them in the original.
- **Switch body order:** gcc lays out case bodies in source order; read the jump table
  targets' addresses to get the original order (event test: 1, 2, 3, 4, 5, 8, 7, 6, 0).
- **`id == 7 || id == 8 || ...`:** gcc folds adjacent constants into a range test. Nest the
  rest (`id == 7 || (id == 8 || (id == 11 || id == 5))`) to keep a plain compare chain; a
  `switch` gives a decision tree instead.
- **Conditional keep:** `int p = ev.place; if (id == 2) p = 7; ev.place = p;` gives the
  original's `movz` on the loaded value; the ternary gives the inverted `movn`.
- **`while (1)` vs `for (;;)`:** the ending test only matched with `while (1)` (the `for` form
  rotated the loop).
- **One variable, two roles:** when two values share an s-register in the original
  (the event index and the number-input result), they were one variable.
- **Float literals (again):** an exact decimal expansion of the float can still come out one
  ulp low; a value a quarter of the way to the next float up always truncates to the right
  bits.
- **Spilled locals' stack slots** follow declaration order (`int a, b, saved, cid` put `a`
  first).
- **Guarded functions that use shared strings:** when a C function becomes the first user of
  a string that a later guarded function still references, bind the string in
  config/undefined_syms.txt; when the guarded function was the first user, keep its
  INCLUDE_RODATA and make the C users refer to the symbol (unk_1f6ea0 `D_001F7F70`, "%s").
- **Old-as lui/lw bug** hit a jump-table `lui` in unk_1f6ea0 `func_001026C8` (two bytes in the
  full build); `.align 3` before the function fixed it.
- **match.py on a copy:** `tools/match.py /path/to/copy/unk_X.c FUNC` works when the copy keeps
  the unit's file name, so variants can be tried while tryv.py edits the real file.
- **Guarded this session:** unk_1f6410 `func_00100F48` (permuter best 1010 of 1725),
  unk_1f6ac0 `func_001018C8`, unk_1f6ea0 `func_00102338`, `func_00102FF0`, `func_00103888`.
- **Permuter results adopted:** none.

## Low engine block, second part: kanoh through soundstr, and hhprim (2026-12-09, session 13)

Converted kanoh, debug, pad, cdfile, cddir, pcfile, hig, higdma, dbbuf, texture, gsmem,
gsbuf, misc, sound, soundbgm and soundstr, and started hhprim. No game unit is assembly any
more; what is left is guarded drafts and INCLUDE_ASM functions inside C units.
Progress: 2927/3773 game functions in C (77.58%), 362140/556196 bytes (65.11%).

- **List walks** need an explicit temporary (`tmp = prev->next; next = tmp; if (tmp == NULL)
  return NULL;`, or `next = prev->next; m = next; while (next != NULL)`).
- **Indexed loops** (`D_00282218[i].tex`) rather than pointer loops gave the original register
  order in gsmem; declaration order does not change register allocation in gcc 2.96.
- **A cosine through an inline** (`return isin(a + 0x400);`) gave the original register reuse.
- **One-element arrays** (`sceSifDmaData tfr[1];`) give "tfr->data" assert text without a
  pointer register.
- **Block-scoped locals** per case (`SdArg *p` in each case) keep them out of s-registers;
  one variable per allocation (soundstr's two `iop_addr` blocks) does the same.
- **libgcc helpers** `__divdi3` (0x1B8148) and `__fixunssfdi` (0x1B9A70) are in
  config/undefined_syms.txt.
- **16-byte rodata** (GIF tags, vectors): `__asm__(".section .rodata\n\t.align 4\n\t.previous");`
  before the INCLUDE_RODATA. When C now emits the string before a tag, the padding the asm
  block used to carry is gone and the tag needs the align (hhprim has 18 of them).
- **Switch decision trees:** gcc 2.96 picks the pivot from the case count. The original
  soundbgm trees test case 1 first; an explicit `case 0:` beside the `default:` (and `case 4:`
  with an empty body in the volume set) gives the same four-node tree. Read the tree before
  blaming the compiler: 2.9-991111 and 3.2 were both worse here.
- **Early return blocks sibling calls:** `if (x != 4) return;` before a tail call made gcc
  2.96 use `jal`; wrapping the body in `if (x == 4) { ... }` brought the `j` back.
- **Print arguments:** a nested call as a print argument (`printf("..%d", f(x))`) makes gcc
  hold the string address in an s-register across the call; the original computed the
  value into a temporary first. The print at 0x19BE00 is declared `void`.
- **Loops without alignment:** when the original loop has no `.p2align` padding and is not
  rotated, it was a `goto` loop (soundstr's stop wait and IOP retry). `KEEP_S=1 tools/cc.sh`
  keeps the compiler's `.s` (look for `.p2align 3` before the loop label).
- **Integer address arithmetic:** `(void *)(n * 4 + (uint32)p)` puts the scaled index first
  in the `addu`, as hhPrimAddPrim needs.
- **Strength reduction of a message pointer** went away when the message was indexed as a
  short array (`p[i * 2 + 5]`) instead of a struct.
- **Inline definitions emit their data:** gcc 2.96 writes a static inline's string literals and
  static locals where the inline is defined, and a non-static `inline` function's code at the
  end of the unit. That is why hhprim's rodata starts with every hl*.h writer's GIF tag and
  assert strings. Write each writer as a static inline with `#line N "../hahig/ps2/hlprim.h"`;
  the range check names the hh function with a literal, the other asserts use
  `__FUNCTION__`. A macro that forwards `e` to another macro expands MAXPRIMBUF before `#e`
  stringizes it: define such assert macros directly.
- **hhprim.c's own asserts name "hhprim.c"**: it was built from the hahig directory. It is a
  manual TU (config/manual_tus.txt) so that it lives in src/hahig.
- **Store order:** when a struct's last store is hoisted to second place, the source ends
  with the store the original shows second. `tools/movegen.py OUTDIR SRC FUNC "first line" N`
  writes every one- and two-line move of a block for `tools/tryv.py` (it found soundstr's and
  hhprim's store orders; thousands of variants take more than ten minutes).
- **Permuter setup:** permute_setup.py leaves `static inline` declarations and implicit-int
  prototypes that pycparser rejects. Delete the `static inline` lines and give implicit-int
  declarations an `int` in base.c before running.
- **Guarded:** cdfile 106950, 107300, 107A30; kanoh 1049A0, 104EB8, 104B30; debug 105930; hig
  108E58, 109490; higdma's nine chunk functions (the chunk reload pattern is unsolved);
  texture B6A0, BC68; gsbuf C8C8; sound DEC0, F278; soundbgm 110B90 (address registers);
  soundstr 111488 (return value in v1); hhprim hhPrimAddGRect (packet store scheduling).
- **Still assembly in hhprim:** the draw callback 12A8B8 and the other packet writers (FRect,
  FTri, the strips and fans, lines, TRect, GTRect, DivTRect twice, GTrifan) and 12D878.
- **Permuter result adopted:** soundstr `func_001110D0` (the pitch store moved after the
  volume stores; marked in the source).

## Sound effects, options and the event helpers (2026-12-09, session 14)

soundse (26 of 26), option (17 of 18) and restore (73 of 76) are C. The only all-assembly game
unit left is unk_20e0a0 (344 functions, 0x1713D8..0x178478): the event-script command
handlers built on restore's helpers (`D_001DE41C` is the script context, `EvCtx` in
src/restore.c).

- **Padding in rodata:** an `__asm__(".section .rodata\n.align 4")` raises the alignment of
  the unit's whole .rodata section, so the linker moves the unit. Pad with `.space N` instead.
  Wrap such statements in `# EVA2-ASM-BEGIN` / `# EVA2-ASM-END` markers: fix_sections.py takes
  an unmarked `.section` for gcc's own and puts the following functions in .rodata (soundse).
- **Guarded owner of the file name:** option's constructor stays assembly and owns
  "option.c"; keep `INCLUDE_RODATA(D_0020FC28)` with its INCLUDE_ASM and let the later asserts
  pass the symbol in the default build (`OPT_ASSERT`, as faceplt's `FP_ASSERT`).
- **Old-as lui/lw bug** again in option `func_0017C438` (an indirect call through a table):
  `.align 3` before the function.
- **Loops written upward:** restore's repair loops matched only as `for (i = 0; i < 5; i++)`;
  gcc reverses them into a down-counting pointer loop itself, and a source that already counts
  down gets other registers. A print loop over a global table matched only with the indexed
  form (the pointer form let CSE share the table address between two loops).
- **Shared tails:** a decision tree whose leaves all end in the same two stores
  (`func_0016DDA8`) matched with `*x = v; *y = 0; return;` written out in every leaf.
- **`A || B` layouts:** when the original runs the shared block first and the other branch at
  the end, `if (!a) goto shared; if (b) { f(); shared: g(); } else { h(); }` reproduced it
  (`func_0016EC40`); `if (a && b) { ... } else { ... }` put a -1 fallback at the end
  (`func_0016E120`).
- **Arguments passed through:** a wrapper that never sets $a0 before a call forwards its own
  arguments; the registers it picks for locals ($a2, $a3) show how many (`func_0016DEB0` takes
  two, `func_0016DF30` three).
- **Register choice from a missing local:** restore `func_0016ED58` matched once the cached
  `c = D_001DE41C` was dropped (the original reloads the global after each call); E280
  matched with a `MsgLines *l = &D_0031D708` local (the line address is computed from it).
- **Guarded:** option `func_0017B4C8` (two header stores), restore `func_0016EE90` (flag test
  layout before the fade loop), `func_0016F098` (one reload register), `func_0016E398`
  (epilogue order).
- No permuter results adopted.

### unk_20e0a0: the event-script commands (session 14, continued)

unk_20e0a0 is C except `func_00171438` and `func_001764D0` (both guarded). The shared types
(`EvCtx`, `EvObj`, `EvClass`, `EvResult`, `EvAlert`) are in include/game/evscript.h; the scene
sound manager `SndMgr` is in include/game/sndmgr.h.

- **ninja does not track headers:** after editing a header, `touch` every source that includes
  it before tools/ok.sh, or a stale object fails (or passes) the build. Check ok.sh's exit
  status; `tools/ok.sh | tail -1 && git commit` commits after a failure.
- **Strict aliasing:** gcc 2.96 -O2 lets stores to enum-typed fields move past `int` stores.
  The result record's `kind` and `f8` matched only as enums (store and constant order).
- **Argument counts from registers:** an argument register left unset forwards the caller's
  own argument (`cls->f24(a)`, `func_00180330(who, 1, v)`); a register holding a leftover
  value means the call has fewer arguments (`func_00176C20()`). A context value already in
  $a1 is passed. Wrappers that load more fields than the callee uses: give the callee unused
  parameters (`func_00176808(int v, int unused)`); its code does not change.
- **void callees:** declaring a callee whose result is unused `void` changes $v0/$v1 choice
  in the caller (and the reverse: `func_0017A2B8` returns int, `func_0017A300` is void).
- **VLAs:** `int k = 4; { int pick[k]; ... }` gives the sp adjustment and frame pointer of
  a block-scoped variable array. A row stride kept in a register means the row size is a
  variable too (`char name[k][len]` in `func_00176888`). Where the original restores sp tells
  where the block ends.
- **Function-static tables:** a `static const int` table inside a function is emitted right
  after that function's strings (`D_0020E768` in `func_00174E08`).
- **Sparse switches:** gcc builds a binary decision tree; the case order in the source picks
  the layout. `case 12: case 14: case 16: return 0; case 13: return f(who); } return 1;`
  matched `func_00176C78`; other orders put the leaves elsewhere.
- **Last call not a sibcall:** `do { f(); } while (0);` in one switch case kept its `jal`
  (`func_00176350`), as documented for the sample units.
- **Opcode wrappers:** 156 handlers of the form `f(c->a[0], c->a[1], ...)` on
  `func_0016DAA8()`'s command were generated from the asm (the load offsets, including the
  ones in the `jal` delay slot, give the arguments). A `+4` base register means a two-int
  struct (`EvXY`) or the message header.
- Permuter result adopted: `func_001713D8` (unk_20e0a0, session 14). Not adopted:
  `func_001764D0` (best 5, only by adding a temporary).

### Session 14, third part: inflate, matrix inverses, permuter lanes

- **hhtask's inflate** (func_00135D28..func_00136EB0) is gzip's inflate.c: `inflate_dynamic`
  with the block header inlined (func_00135E80), `huft_build` (func_00136410) and
  `inflate_codes` (func_00136A40). Changes from gzip: 16-bit NEEDBITS, no error returns, tables
  from a bump heap (D_002C105C), `v[]` as a global, output written linearly with a 32K flush
  that moves the output pointer. Two static inlines were needed in huft_build: a zeroing loop
  with its own counter (`memzero`) and an allocator taking an entry count (`huft_alloc(z + 1)`:
  the original computes `(z + 1) * 8`, not `z * 8 + 8`). inflate_codes' copy is a byte loop
  `while (n) { *d++ = *s++; n--; }` (not `while (n--)`, which compares with -1).
- **Matrix inverse** (hhmodel func_0011C440 "MatrixInv", func_0011C590): Gauss-Jordan without
  pivoting. The unrolled one matched when written on `m[i][j]` directly: flow deletes the
  overwritten stores, which is why every element is stored once.
- **Rodata after a new C string:** a GIF tag after "MatrixInv" needs the 16-byte align line.
- **Permuter limits:** the permuter ignores branch targets (a removed `return` scored 0 in
  restore func_0016E398, the real fix was `goto end`), and its base file lacks the earlier C
  definitions of the unit (unk_142090 func_001426F8 scored 0 but does not match in the file).
  Always confirm with match.py, and look at the whole-file token diff: a 0 can come from a
  declaration (restore func_0016F098 and unk_2040b0 func_00142C08: a callee returns `int`).
- **String order is source order:** cdfile func_00107300 matched in match.py with a barrier,
  but the full build had its two print strings swapped. The success print is inside the retry
  loop (`while (1) { id = load(); if (id >= 0) { print; break; } ... }`), which matches with
  no barrier.
- **Return through goto:** an early `*d = 0; return;` whose branch jumps to the shared
  `end: *d = 0;` with the store in the delay slot was a `goto end` (epilogue order changes
  otherwise).
- **A second pointer for floats:** stores through `p + 1` computed before a call (hhpartic
  func_0013B1D8, func_0013B450) came from a separate `float *f = (float *)p; *f++ = ...;`.
- **Indexed vs pointer stores:** separate pointer registers for `p`, `p + 1`, `p + 2` in a loop
  mean the source indexed the array (`nor[i * 4 + 1]`); one pointer with offsets means
  `p[1]` on an incremented pointer.
- **Permuter results adopted:** hhsprite `func_0012F700` (pointer copies give the load order),
  hhobject `hhObjectGroupMasterSet` (`first++; first--;`), hhmem `func_00118D90` (heap
  compaction: `prev++; prev--;` after the user callback). Rejected: face `func_00163098`
  (stores an uninitialized pointer), text `func_00147E38` (64-bit locals change the frame).
- **Permuter lanes:** `tools/permlanes.sh LIST SECONDS` runs the permuter over a list of guarded
  functions in turn (run two at once; each uses -j2). Results are leads only (limits above).
- **Key-seek aliasing (hhobject track handlers):** the unit is built with strict aliasing
  (hhobject batch: 80 matches, 76 with `-fno-strict-aliasing`), yet the original reloads
  `clip->end` after every cursor store. gcc 2.96 gives an access made directly through a union
  member alias set 0, so the cursor is stored through `union HHKeyCursor`. The second frame
  read is spelled `((short *)&motion->frame)[1]`: written like the first, gcse merges it into
  the branch delay slot (`lhu` + `sll`/`sra`), which the original does not do. Together these
  cut the seek users from 37/54/50/53 to 20/34/30/46 aligned differences. Writing the forward
  loop as an inline function (`key = seek_fwd(cursor, key, f, clip)`, loop body
  `k = key; key = k + 1;`) brings the parameter copies the original has before that loop
  (hhobject total 154 to 137; hhfont func_001172E8 43 to 24). What remains: the original
  fills the seek-back branch's delay slot from the fall-through (predicted not taken).
- **Probe compiler flags:** `match.py --flags "-O2 -G0 -fno-strict-aliasing"` on a stuck
  function shows whether the original's extra reloads are aliasing; then check the whole unit
  with `EVA_CFLAGS=... tools/batch_match.py` before believing a flag change.
- **Unaligned floats through the stack (hhobject float tracks):** the original copies each
  unaligned key float (`lwl`/`lwr`, `swl`/`swr`) into its own 4-byte stack slot and loads it
  with `lwc1`. `__builtin_memcpy(&a, &key->v.x, 4)` into separate `float` locals gives the same
  slots and order (func_00125760 94 to 61, func_00125A28 154 to 88). Plain packed-struct
  reads give `lwl`/`lwr` + `mtc1`; packed-struct locals or by-value arguments get 16-byte
  aligned slots; a union with a float gives the slots but an extra copy.

## Session 16

- **hhprim draw callback (func_0012A8B8) matches.** Its steps were function-scope `w` and `r`
  (the original keeps them in f20/f21 across every branch), block-local radius in the 2D
  branch, `if (x < 0) r = -x; else r = x;` then the explicit max, the 2D offsets as
  `unsigned short` locals, a single temporary in the colour-scale loop (gcc separates
  `c->r`/`c->g` by base+offset, so no locals), `if (blend == 2) goto add; if (blend == 3)
  { add: ... }` (no range fold), and, from the permuter, the DMA send `func_001095A8`
  declared as returning `int` (as texture.c has it).
- **hhprim packet writers:** FTri, TRect, GTRect and DivTRect are hl* inlines in C (each emits
  its GIF tag and two names, so the asm callers use config/undefined_syms.txt); the wrappers
  are guarded drafts (packet store scheduling).
- **Branch prediction comes from REG_BR_PROB notes.** This gcc runs predict.c's heuristics:
  `-db`/`-dR`/`-dd` dumps (`KEEP_S=1 tools/cc.sh ee-gcc2.96 "-O2 -G0 -DNON_MATCHING -dR -dd"
  src/X.c build/tmp.o`, output in build/esc/src/) show 3999 for EQ jumps, 6001 for NE, 5000
  for compares of two non-constants. Reorg's mostly_true_jump reads the note: 5000 or more
  counts as likely, so it tries to fill the delay slot from the target first (`beql`). The
  key-seek's seek-back skip is a GE compare, so it gets 5000 and `beql`, while the original
  filled from the fall-through (`beq` with `k = key` in the slot), as if its note were below
  5000. `if (back)` on a flag, `key[0] > frame` and `key[0] - frame > 0` all fold to the same
  compare. A `beql` can also come from a fall-through that cannot be moved, so check which
  side the original's slot came from before blaming the prediction.
- **Key seek, frame copy:** reading the frame inside the back loop's test
  (`while (motion->frame.part.whole < p[0])`) lets loop.c hoist it into a copied register,
  as in the original (hhmodel func_0011A800 28 to 25).
- **hhpartic updates:** an emitter is velocity, eight trail points (a 4-byte-aligned 16-byte
  struct, so the shift copies with `ldl`/`ldr`), the vertex pointers for each frame buffer,
  valid flags and life. Random ranges use soft doubles (`1.0 - f + n * f / 1000.0f`, with
  fptodp, dpsub, dpadd, dpmul, dptoli, dptofp and dpdiv in libgcc). The spawn adds
  `vel[0] * t * speed` to all three coordinates; that is the original's behaviour, so keep it.
  Both updates are left at register allocation (the original keeps a second copy of the
  emitter pointer, from `e = &pd->emit[i]` after the free test).
- **hhobject func_00121888 (no tail call to func_00133318):** solved in session 16. Taking an
  address inside the `hhQuatToEuler` wrapper (`{ void *no_sibcall_ = &angles; }`, the
  GM_NO_SIBCALL idiom) turns the sibling call off; callee return types, renamed declarations
  and implicit-int callers had not.
- **Near misses tried without success:** text `func_00147A20` (permuter best 20), unk_209790
  `func_00162210` (the loop test reads the `lbu` copy; permuter best 260), unk_20c498
  `func_001680F8` (shared `return 0`).
- **match.py artifact:** cpget `func_001576A8` shows a `lui` assembled as `lw` in match.py
  only; it is C and matches in the full build.
- **Switch trees with range checks:** gcc 2.96 omits the `index < low` test before a node's
  single right child (emit_case_nodes, "costs too much space"). When the original tests
  `c < 0x11` after `c == 0x10`, or `c < 81` after `c == 0x50`, it had more case labels on the
  empty arm: gmbtlmap `func_0017FC20` lists all eight values of `c & 0x70` (0x00, 0x10, 0x60
  and 0x70 just `break`).
- **Return delay slot left empty:** a used label right before the closing `return;`
  (`if (x != T) goto end; ...; end: return;`) keeps reorg from moving the last store into the
  `jr ra` slot (hhmodel light setters `func_0011E710`/`func_0011E7C0`). Reorg will not fill a
  slot from a thread that starts with a label shared by other jumps.
- **An argument register set but never read:** if the original loads a 4th argument before a
  call (unk_20e0a0 `func_00171438` passing `text` to `func_001715D8`), the callee took that
  parameter and ignored it. Adding it does not change the callee's code.
- **Smaller patterns this round:** a bitfield flag read once into an `unsigned int` local and
  stored back from it (hhfade `func_00137DB8`); a computed temporary assigned inside the
  `if` condition (`(pad = width - len) > 0`, unk_2063f0 `func_001503D0`); an inline that
  takes `&global` directly instead of a local pointer to it (gsprim `func_0013EF70`).
- **Constants gcc does not fold (`long` locals):** CSE does not fold the truncation of a
  `long` local, so `long zero = 0; ... if (r > (int)zero)` keeps the zero in a saved register
  as cpget `func_00156560` does (a permuter find). The same trick in the key seek
  (`long one = 1; p = q - (int)one;`) produces the original's `addiu t2,zero,6` / `subu` back
  step with the 6-byte stride in a register (hhtask `func_001356C8`), and storing `w->id` after
  the loop from a local lets loop.c hoist the frame like the original. The `-1` the original
  copies into a register inside the back loop is still unexplained (loop.c moves the local's
  invariant set out of the loop).
- **Key-seek back loop = loop.c `load_mems`.** The original's back loop keeps `-1` in a
  register, copies it into another register each iteration, and stores `cursor` and `w->id`
  after the loop. That is gcc 2.96 `load_mems` shadowing loop-invariant MEMs in registers
  (stores emitted after the loop, in reverse order of discovery). It fires in hhtask
  `func_001356C8` when the loop stores through the plain cursor (`*keyp = k;`, not the union)
  and `w->id = -1;`, and the loop test reads the frame as `((short *)&m->frame)[1]` (an `int`
  store may alias the `frame` union, which blocks it). Best so far (42):
  `if (F < k->frame) { long one = 1; do { k -= (int)one; *keyp = k; w->id = -1; } while
  (F < k->frame); }` with F that short read. Still different: the original stores the cursor
  first (so `w->id` must be found first), yet when `w->id = -1` comes first in the body the
  `-1` copy leaves the loop; the original also keeps `p`/`q` as two registers and loads the
  cursor before `m`.
- **Unfolded field address (`sym+16` in a register):** when the original adds the scaled
  index to `&table[0].field` held in a register instead of folding the field offset into the
  load, read the field through its neighbour: `(&fonts.slot[i].cw)[1]` for `ch` (text
  `func_00147A20`, `func_00147B78`; the accessor `func_001479F8` returns `&slot.cw` as a size
  pair). `(&fonts.slot[0].ch)[i * 6]` also matches but is less plausible.
- **Once-only loop around final stores:** `int z = 0; do { r->w = w; r->h = h; } while (z);`
  (a permuter find) keeps the stores after `ra`'s restore (text `func_00147E38`); a literal
  `while (0)` is folded too early.
- **Shared `return 1` label (no store-flag):** `case 15: if (f()) return 1; return 0;` becomes
  an `sltu`. When the original branches (`bne v0` with `v0 = 1` in the slot), put a label on
  the switch's `return 1` and `goto` it from the flag cases (unk_20c498 `func_001680F8`).
- **Constant reused as the return value:** when `type != 2` returns 1 and `format == 0`
  returns 2 with the 2 still in v0 (bnel/beql), nest the tests:
  `if (type == 2) { if (format == 0) return 2; if (format == 1) { ... } } return 1;`
  (saveload `func_0017D9C0`).
- **Free-list loops:** `for (i = 0; i < N; i++) { t = &tbl[i]; t->next = head; head = t; }`
  matched where `t++` in the for header swapped the registers (hhtask `func_001375A0`).
- **Loop test copied to the top (the other direction):** when the original has `blez n`
  before a rotated loop and gcc jumps to the bottom test instead, write a guarded do-while
  with the counter set before the guard: `i = 1; if (n > 0) { k = 0xA0; do { ... } while
  (i <= n); }` (restore `func_0016EE90`).
- **Byte store from a word load:** gcc narrows `pk[195] = -0x80 - fade` to `lbu`; reading
  `fade` into an `int` local first and taking the packet into a pointer local keeps the
  `lw` and the base register (unk_142090 `func_00142608`, in a `do { } while (0)` for the
  missing tail call).
- **Leftover registers are not arguments:** evseq `func_00170F30`/`func_00171020` seemed to
  pass a2 = 1 and a3 = 4 to func_0016DB08; those were the switch's case constants, which gcc
  happened to put in a2/a3. The call takes no arguments (`func_0016DB08()`), and then both
  match. When a guard reloads an argument register that the original leaves alone, try
  dropping that argument.
- The permuter cannot parse files with implicit-int declarations (soundstr).
- **TU boundaries from nothrow calls:** evseq `func_00170680` (a bltzl that should be a bltz
  right before a call to func_0016DB68) matched only with func_0016DB68 compiled earlier in the
  file. A `pure` declaration also matched it, but broke callers in unk_20e0a0 and unk_20f7f8,
  so the original had the definition. The string-less functions 0x16D9A8..0x16F318 (load
  counter, script helpers) moved from restore.c to the top of evseq.c (config/manual_tus.txt).
  The bss D_0031D700, D_0031D708 and D_0031E710 is contiguous, which supports the move. The
  rodata between them (unk_20daf0) holds only a header block: a unit with no text. When a
  lone beq/beql or delay-slot difference sits right before a call, test a stub definition of
  the callee earlier in the file; if it fixes the caller, look for a TU boundary that is in
  the wrong place.
- **No tail call without loop notes:** `do { f(); } while (0)` stops a sibling call but also
  changes scheduling around it (loop notes). Taking an address instead
  (`{ void *no_sibcall_ = &local; }`, GM_NO_SIBCALL) stops the sibling call and leaves the
  rest alone: hhprofil `func_0012E208` and hhobject `func_00121888` matched that way. Try it
  wherever a guard says "not a tail call".
- **Unused callee results:** soundstr `func_00111488` matched once the host file read
  `func_00147058` was declared `void` there: an `int` result kept v0 live across the next
  load and moved it to v1. Worth a try where one register in a function's middle differs
  just after a call whose result is ignored. The reverse also happens: hig `func_00108E58`
  (func_00191D20), unk_142090 `func_001426F8` (func_00190950) and unk_20e0a0
  `func_001764D0` (memset, `void *` as everywhere else) matched once a callee declared
  `void` returned `int`. A `void` callee frees v0, which changes register choice and even
  the order of argument setup (the stack argument). Flipping each callee's declared return
  type one at a time over all guards found these; prefer the type the callee really has
  (the SDK's, or what other files declare).
- **Indexed pointers in counting loops:** evseq `func_0016F780` copied its `dst` argument
  into a saved register only after the `n > 0` test. That is loop strength reduction giving
  `&dst[i]` a preheader copy: write `for (i = 0; i < n; i++) ... dst[i]` rather than
  `dst++`, and `return i + 1` for the early exit.
- **One statement per step:** adpcm `func_00141E98` matched once
  `ret = (ret - ret / 16 * 2) * 4 / 1470;` became `ret -= ret / 16 * 2; ret *= 4;
  ret /= 1470;` (the original keeps the value in one register through the rounding).
- **Work inside its branch:** adpcm `func_00141F98` computed `(size + 15) / 16` up front in
  the draft; the original does the shift and the `* 16` in the branch that uses it (the
  rounding itself is still hoisted by the scheduler). The two assignments in that branch
  also had to swap.
- **The `&sym + N` base split (open):** several guards (saveload's slot helpers,
  unk_2050c8 `func_00148D98`, unk_205238 `func_00148FD0`, unk_204670) keep `&sym + 4` or
  `+ 8` in a register and index from it, where our build folds `%lo(sym+8)`. Experiments:
  extern vs static vs array, 16-byte alignment, inlines and the other compilers all fold.
  It does appear when the struct's address comes from a pointer local set after a call
  (`m = &my; t = &m->tbl; cb = &t->cb[i];`, unk_2050c8 then differs only in register
  order) and in a `goto` loop that loop.c does not optimize (unk_205238: `&my.ent` + 4 is
  kept and `used[i]` is addressed as ent + 128 + i * 4). The original unk_205238 loop is also
  neither strength-reduced nor hoisted, but is laid out as a rotated loop entered in the
  middle; no source shape for that yet.
  Solved for unk_2050c8 `func_00148D98` (a permuter find): every field written as
  `(&my.tbl.cb[i])->field` instead of `my.tbl.cb[i].field` (a slot macro in the original,
  probably). The ADDR_EXPR-then-INDIRECT_REF form keeps `&my.tbl` in a register with the
  scaled index added to it. The same spelling changes nothing in unk_205238's loop or in
  saveload `func_0017DEC8`. That one splits `&D_0031E7C0 + 1236` (the slot's `frame`) into
  a kept `+ 4` and offsets from 1232.
- **A global read through a union (higdma, nine functions):** the original reloads
  `D_00231BB8` only after the whole chunk-closing tag. Under ee-gcc's type-based aliasing
  our `PktBuf *` load passed the tag's pointer and short stores and was scheduled early.
  Unions on the tag's own stores each fixed one thing and broke another. What matched all nine:
  declare the chain pointers as `union { PktBuf *p; }` and read `D_00231BB8.p`. A
  COMPONENT_REF through a union gets alias set 0, so the load conflicts with every store
  while the stores keep their own sets and still reorder among themselves. Worth trying
  wherever a global's load sits later in the original than in ours, with only stores of
  other types in between. A function that loads the pointer once (func_00109DA8) reads it
  into a local.
- **More slot writes:** face `func_00163098` and unk_204670 `func_00145498` matched with
  the `(&my.face[sno])->field` spelling (no pointer locals). unk_211480 `func_001830A0`
  matched once the pointer locals were dropped too, with every field written as
  `D_0031F6A8.used[i]->field` and the position stored before the count (a field-order sweep;
  the order picks the parameters' saved registers). Pointer locals to `&global.array[i]`
  in a draft are a sign to try both spellings.
- **Address sums in their own statement:** memstr `func_0015E7A8` reads a word offset from
  `data + index + off`. Written inline as `*(int *)(d->data + e->off + d->index + idx * 4)`,
  gcc summed it in another order. `s = d->data + d->index + e->off;` and then
  `*(int *)(s + idx * 4)` matched (operand order matters: `+ e->off + d->index` did not).
- **Strings from drafts:** a draft's string is only checked once its function matches and
  the string is emitted from C. face's message had `\\n` (a literal backslash) where the
  original has a newline; the full build caught it (`cmp -l build/eva2.rom build/eva2.z`).
- **A scan loop loop.c leaves alone:** hhfile's extension scans (`func_00113D48`,
  `func_00113DC0`) index `name + i` on every pass in the original. A `for` loop with the
  dot test inside is strength-reduced; `while (1) { if (s[i] == 0) return ...; if (s[i] ==
  '.') break; i++; }` is not, and is laid out as the original (first test peeled). Then
  `i++;` and `s[i]`, not `s[i + 1]`, for the read after the dot. Tried without effect on
  text `func_001477F8`, unk_204950 `func_00146628` and hhobject `func_0011F858`; those
  loops have a single exit, and the `while (1)` form still becomes an ordinary loop.
- **An index read into a variable:** cpget `func_001559A0` matched with `k = id[0];
  r->p0[k] = ...;` for each of its three stores (permuter, for two of them). That swaps
  which of v0/v1 holds the table address.
- **One constant, two functions:** gcc 2.96 never shares an anonymous aggregate initializer
  (`sceVu0FVECTOR v = { ... }` makes a new `$LC` per use, even in identical functions). When
  two functions in the original load the same rodata address for a local initializer, they
  copy from one named constant: unk_203360 `func_0013DBF8`/`func_0013DDC0` use
  `static const sceVu0FVECTOR D_00203490` and `HHSampleVecA campos = *(HHSampleVecA
  *)D_00203490;` (a 16-byte aligned struct, or the copy becomes ldl/ldr). match.py masks the
  address, so this shows only in the full build, as later strings shifted by 16 bytes.
- **Increment in its own statement:** unk_206560 `func_001511F0`: `d = f->count++ % 40;
  d = table[d];` stores the count before the table read, as the original does (gcc 2.x
  queues a post-increment's store to the end of the full expression).
- **Comparing with a zero variable:** unk_2043c0's result select becomes `xori v1,s3,0`
  with `int zero = 0; if (cancel != zero)`, as in the original.
- **Counters and register swaps:** two guards whose only difference was a pair of swapped
  registers matched by changing how a counter is written. hhtex `func_00130518` copies with
  its own counter `k` instead of reusing the scan's `i`; unk_1f6ea0 `func_00102338` counts
  `for (i = 0; i < 16; i++)` and passes `i + 1` instead of incrementing at the top of the
  body. Did not help: gsbuf `func_0010C8C8`, hhprofil `func_0012EB78`.
- **A union field read through a cast:** hhtext `hhTextLinkTexAdd` matched with
  `*(int *)&c->r = *(int *)&td->col;` instead of `= td->col.i14;` (`col` is a union). The
  int-typed read changes its alias set, and the record stores around it are scheduled as in
  the original (permuter, as a pointer local). Worth trying where a guard's note says
  "stores scheduled differently" around a union member read.
- **Parameter copies from an inline:** unk_2060e8's ease-in/out (`func_0014FB68`,
  `func_0014FAF8`) copy `to` and `from` into t0/t1 at entry. Writing the body as a
  `static inline` called with the arguments gives those copies (24 and 9 to 6); the result
  still goes through v1.
- **Key-seek back loop, closer (hhtask `func_001356C8`, 43 to 35 aligned):** read the
  cursor before `m` (`HHLinkKey *k = cursor->k;` declared first); test with the short read
  `((short *)&m->frame)[1]` in both the `if` and the loop, and read `f` after the loop
  through the union (`m->frame.part.whole`): the original reloads it with `lh` after the
  shadow stores, which a union read (alias set 0) forces. The loop as a top-tested
  `while (F < q->frame) { p = q - (int)one; q = p; *keyp = p; w->id = -1; }` (with
  `long one = 1;`) gives load_mems' stores after the loop in the original order (cursor,
  then id) and keeps the 6 in a register. Still different: the original keeps p and q in
  two registers (`daddu a1,v1` in the delay slot) and copies `-1` into the id shadow inside
  the loop (ours does it after the loop). With a do-while and the cursor store first the
  copy stays inside but the stores come out reversed.
- **Key-seek back branch solved (it was never the prediction):** the original's `beq` slot
  holds `q = k`, an instruction from before the branch that fill_simple_delay_slots moved in,
  not one taken from the fall-through. Write the copy before the test:
  `q = k; if (frame < k->frame) { do { p = q - 1; q = p; } while (frame < p->frame); k = p;
  cursor->k = k; }`. hhfont `func_001172E8`'s back part then matches exactly, as does
  hhtask `func_001356C8`'s (both the `q = k` and the in-loop `-1` copy). Prediction notes
  are added in the life pass (`-da`, 13.life) by predict.c; `get_condition` looks through
  the `slt`, so `if (a < b)` is always GE of two registers (5000, likely), whatever the
  spelling. `__builtin_expect(c, 1)` changes the prediction but adds a `dsll32` (its
  argument is `long`).
- **Key-seek forward loop:** the original copies the key before the `f >= next` test (the
  `bne` slot again) and copies `f` and `clip` into fresh registers after both tests. Those
  copies are loop.c hoisting the loop test's loads (`((short *)&m->frame)[1]`, the clip
  pointer); cse2 turns each hoisted load into a register copy. That needs a plain cursor
  store (`*keyp = p`, not the union) so the loads are invariant. hhfont:
  `q = k; ... do { next = q[2].frame; p = q + 1; q = p; *keyp = p; } while
  (((short *)&m->frame)[1] >= next && next != clip->end); k = p;` (30 to 16 in match.py).
  Still open: with `clip->end` the end value is hoisted (the original reloads it each pass
  through a copied clip pointer); with `m->clip->end` it reloads but global alloc then
  honours both copy preferences and the copies vanish.
- **hhobject's shared seek inline** (`hh_object_motion_seek`) with both fixes: the key copy
  before the back test, the back loop testing `motion->frame.part.whole` (a fresh load each
  pass, hoisted with a copy, the original's `daddu` of the frame), and the plain-store
  forward loop. The guarded track handlers total 2399 to 1957 in batch_match (e.g.
  func_00125760 165 to 38, func_001254D8 87 to 19, func_00125D90 78 to 16, func_00126110
  128 to 55). func_00124128 alone prefers the forward test on `f` (33 to 16 there, but
  2337 in total). Reading the back test through `((short *)&motion->frame)[1]` is much
  worse (2935): that test wants the union read.
- **hhmodel's seek inline** takes the same fixes, with the forward test reading
  `motion->clip->end` (the original's per-pass `clip->end` reload through a copied clip
  pointer; loop.c moves the `motion->clip` load but not the load that depends on it). The
  four guards go from 132 to 112 aligned. In hhobject that form is worse (2464 against 1957).

### Session 16, late: the key seek solved; hhobjmot's real start; cse's symbol hash

- **Key seek (matching form).** hhfont, hhsprite, hhfade, hhobject, hhmodel, hhtask and
  hhpartic now match with one shape (see `hh_object_motion_seek` in hhobjmot.c):
  `q = key; if (frame < key[0]) { do { p = q - N; q = p; } while
  (motion->frame.part.whole < p[0]); cursor->s = p; key = p; }`, then a block with the
  forward loop's own key copy made before the tests: `{ short *s = key, *t; next =
  key[N]; f = ((short *)&motion->frame)[1]; if (f >= next) { if (next !=
  motion->clip->end) { do { nx = s[2 * N]; do { next = nx; t = s + N; } while (0); s = t;
  *cur = t; } while (((short *)&motion->frame)[1] >= next && next != motion->clip->end);
  key = t; } } }`. The pieces: `motion->clip->end` in both tests (the per-pass end reload
  through a copied clip pointer); the next frame read into a `short nx` first; the
  `do { } while (0)` (a permuter result on hhfont) orders the key copy before the cursor
  store. Where the original keeps the stride in a register (hhtask's MotionLink, hhpartic),
  use `long one = N; t = s + (int)one; nx = t[(int)one];` and put the cursor store alone in
  a `do { } while (0)`. hhtask `func_001354C0` (the original copies `frame` for the back
  loop: test the local `frame`) and hhmodel `func_0011A968` (a stride the original negates
  once) are still guarded.
- **A translation-unit boundary from nothrow.** The motion track handlers 0x124120..0x1264E8
  sat at the end of hhobject.c, and three of them (func_00125390, func_001254D8,
  func_00126350) differed only by a `beq` where the original has `beql` on the seek's end
  test. Calling their hhobject.c callees through asm-label aliases
  (`extern HHObject *f_x(HHObject *) __asm__("func_001234C8");`) made them match: in the
  original the callees were not defined earlier in the same file. The handlers now open
  hhobjmot.c (config/manual_tus.txt; they use no rodata). The alias trick is a quick test
  for any lone branch-likely difference after calls.
- **gcc 2.96's cse hashes a symbol by the address of its name string** (`canon_hash` adds
  `XSTR (x, 0)`). Where a global's name is first seen in the file decides the hash, and
  so, through cse's equivalence chains, whether a later function keeps an address in the
  assembler's macro form (`sw $5,D_002BFEE0($4)`) or splits it into `lui`/`addiu`. Any
  earlier change (one more INCLUDE_ASM string; a literal asm string did not) can flip it.
  Fix: declare such globals at the top of the file, before the code that changes. That
  fixed func_0012A340 after the handler move and let hhobjmot `func_00127320` (which used
  to split D_002C0230 in func_0012A508) leave its guard. Worth trying wherever the full
  build loses an unsplit absolute address that match.py keeps.
- **Smaller:** hhfont `func_001173B8` passes the red/green pair by value to an inline
  (`HHColRG`, one `lhu`); only the green extraction (`andi`/`srl` against `sll`/`srl`)
  differs. hhpartic `func_00139AD8`: two separate tail calls at the end, and `moved = 1`
  inside the back loop. hhtext `func_00133898`: the first tangent difference computed
  first, in its own variable (permuter).

### Session 16, end: hhobjmot's handlers and callbacks

- **Read the first call's argument registers.** hhobjmot `func_00128FB0`/`func_00129078`
  were drafted with `func_00121C00(sc->root)` for the first matrix; the original's first
  `jal` leaves a0 untouched, so the argument is `self`. A draft that is wrong this way scores
  in the 40s and no amount of register shuffling helps: check each call's argument setup
  first. With that, `x *= ...` (the product kept in x's register) and a separate pointer
  for the second root matrix matched both.
- **Reloads inside a loop are loop.c hoisting memory reads.** When the original reloads a
  pointer just before an inner loop (motion->clip, tracks[i].key, the frame) that cse could
  have reused, the source reads it from memory in the loop test: hhObjectMotionMarker-
  CurrentIndexGet matched with `while (((short *)self->motion->tracks[i].key)[n * 2] <=
  self->motion->frame.part.whole)`. The `self->motion` spelling matters: gcse replaces
  `self->motion` with the motion register but leaves the second-level loads, which loop.c
  then hoists. When every path returns a variable (`daddu v0,t5` at the exit) rather than
  a constant, end the inner block with `break` and `return n` once.
- **A store's type decides what a later load can reuse.** In func_00127920 the original
  reuses the track count read by the loop test; storing the handler as `int`
  (`tracks[i].i0`) kills it, as an `int` store aliases the `int` count. Storing it through
  `*(void (**)())&...` keeps it (85 to 42). Moving the key store before the track-offset
  store gave the original's reload of `track_offset[i]` (42 to 24).
- **Handlers:** func_00125F08 and func_00125760 read their first component through the
  seek's returned key (the rest through the cursor), and the flags update follows the
  last component. func_00125A28 takes the two key positions through pointers that also feed
  the linear branch. func_00124128 has the older forward seek loop (no `short` temporary, no
  empty do-while) and needed a `void` prototype for func_00122C40 (it was implicitly
  declared; `-Wimplicit` lists such calls, few are left).
- **A union store kills every load, including `self->motion`.** The shared key seek wrote
  the seek-back cursor through `HHKeyCursor` (alias set 0). Handlers that end in
  `self->motion->clip->...` then reloaded `self->motion`; the original keeps the motion
  register and reloads only `clip` (gcse replaces the first level and leaves the second).
  With a plain `*cur = p;` func_00124298, func_00124458 and func_00124518 match, and no
  other seek user changes. (The same edit in hhmodel's seek breaks func_0011F820; hhfont's
  changes nothing.)
- **Code after a `while (1)` that ends in `return` is still inside the loop for loop.c.**
  kanoh func_00104B30's face display ran inside the menu loop and ended with `return;`;
  loop.c split its assert strings' `%hi` parts into separate registers. Ending the menu loop
  with `break` and moving the display after it matched. A `%hi` in an odd register near
  a call is worth checking for this.

### Session 16, later: alias sets, loop weights, field offsets

- **Same pointer type = the load waits.** hhmodel hhModelLightAssign copies three arrays per
  light slot. The original walks from `lightw` (offsets -16, 0, +80) and loads `lightx`
  only after the `light` and `lightw` stores. Writing the loop through a `float *` at
  `&lightw[i]` and copying both other slots as `void *` matched: the `void *` load and
  store share an alias set, so the scheduler cannot hoist the load. Look for this whenever
  the original's load sits after stores of an apparently unrelated type.
- **`do { } while (0)` weights the register allocator.** It emits loop notes, and flow.c
  counts references inside them with the loop depth, so a constant used inside one wins
  global allocation's priority (hhtex hhTextureLoadFromFile: 'm' takes s5 ahead of 'p').
  The extra loop is needed there for an earlier `-1` placement. What matched (a permuter
  find, once its base kept the inline strlen wrapper): the assert's line number set in a
  variable after the third open, before the last test (`line = 503; if (fh == -1) {...
  D_00215840 = line ...}`). `-dg` lists the allocation order and each pseudo's register.
- **Field offsets come in 16-byte units on the EE.** gcc keeps DECL_FIELD_OFFSET in units of
  BIGGEST_ALIGNMENT (128 bits), so `D_0031E7C0.slot[i].frame` (byte 0x4D4) expands as
  `(i * 100 + 0x4D0) + (&D_0031E7C0 + 4)`. This is the source of the `&sym + 4` registers
  ("`&sym + N` base split" above). The original then shares `&sym + 4` across statements and
  folds 1232 into each load; ours shares `i * 100 + 1232` and folds the 4. No source
  spelling found yet (saveload's slot helpers).
- **permute_setup.py kept no inline bodies** before this session's fix (strip_other_fns made
  every `static inline` a prototype, so base.c compiled wrappers such as hhStrlen or
  dbgRgba as calls). Permuter runs on functions with inline helpers before 8fced7c searched
  the wrong code and are worth repeating.

### Session 16, later: argument copies, rectangle pointers

- **A load lands in the wrong register: read it through a copy of the argument.** hhmem
  hhMemReduce reads `*adi` twice (the assert and the block address); the original's load
  lands in v0, ours in a1. Renaming the parameter and starting with `int *adi = adi_;`
  matched (permuter); the rename keeps the assert's text. The same family: im
  func_001691E0 (the quotient in its own variable, assigned to the result in each branch)
  and hhfile func_001143F0. A plain copy of a local (`q = p;`) is merged by cse and changes
  nothing (hhprim func_0012C9F8, hh_mem_alloc's blk/minad).
- **Pointers into a loop's struct set the strength-reduction base.** unk_2040b0
  func_00142A80 stores twelve halves per packet; the original addresses them from a
  register at q[27] (negative offsets). Taking `q20 = &p->q[20]` and `last =
  (GsXy16 *)&p->q[27]` inside the loop (one store through each) matched (permuter). Writing
  the repeated x1 inline at each use gave the original's register order first.
- **hhcamera had its own key seek.** The FOV and roll evaluators match with hhobjmot's seek
  shape once hhcamera's motion uses the same `int`/`part` frame union: with separate
  `frac`/`frame` shorts, `((short *)&m->frac)[1]` was read with lhu and a sign extension.
- **No alias between the frame and an argument pointer.** gcc's base-address check knows an
  incoming argument cannot point into the current frame, so stores to a local struct never
  wait for loads through an argument, whatever their alias sets (gmsave func_0015A128's
  early `d.wday` store is not that).
- **Pointers stored as `int` alias every `int` load.** evseq func_00170390 stored its
  arguments as `EVSEQ->unk4 = (int)b;`, an `int` store that may alias `ev->type`, so the
  type was read after the stores; the original reads it first. Declaring the fields `void *`
  (stores of another alias set) let the scheduler hoist the load as in the original. Look
  for `= (int)ptr` stores in a guard when the original loads earlier than ours.
- **A no-op global store moves cross-jumping and register choice (permuter, twice).**
  `D_001DE41C = D_001DE41C;` after case 9's call made case 9 the shared tail of the other
  cases' calls (evseq func_00170390); `D_002BF2E8 = D_002BF2E8;` picked the original's
  register in hhobject func_001214E0. gcc deletes the store, but it splits a block first.
- **Where the `&sym + 4` register comes from.** The `.00.rtl` dump (`tools/cc.sh ee-gcc2.96
  "-O2 -G0 -DNON_MATCHING -dr" src/F.c build/x.o`, dump in build/esc/src) shows expand
  putting `&sym + 4` in its own pseudo and adding `i * 100 + 1232` to it, as the original
  does. Our cse then folds the 4 into the loads and shares `i * 100 + 1232`; the
  original kept the sum. So the split is a cse address choice, not the expansion (saveload
  slot helpers; no source lever found yet).
- **Matching in match.py, failing in the full build: strings.** hhobject func_001214E0
  matched in match.py but broke the build: its assert strings are first used by
  `hh_object_free` and func_00120E50, which are still asm with INCLUDE_RODATA. The asserts
  now name the strings by symbol (`D_00200900` for the function name).
- **A store through a union member has alias set 0.** gcc 2.96's C front end gives any
  access made directly through a union (`m->u.b.tag`, `td->col.i14`) alias set 0, so it
  conflicts with every other memory access and stays in source order. When the original
  moves such a store past others, store through a typed pointer instead:
  `*(unsigned short *)&m->u.b.tag = tag;` (gmmemory func_00151380), `*(int *)&td->col =
  0x80FFFFFF;` (hhtext func_00131858, as hhTextLinkTexAdd). The other way round, an `int`
  store of a pointer (`*(int *)&blk->free = ...`) keeps it behind the pointer stores
  (hhobject func_00122088).
- **`*(T *)&p->x` also changes plain struct stores.** Without any union, the cast form
  drops the memory's in-struct flag (MEM_IN_STRUCT_P); gcc 2.96's alias check
  (fixed_scalar_and_varying_struct_p) then lets other accesses move past it. It took malloc
  func_0014A328 from 32 to 22 (four stores, a lead rather than the source) and finished
  hhobjmot func_00127920's frame clear (24 to 5, there as `((short *)&m->frame)[1] = 0;`).
  A scratch sweep (one store at a time, `*(__typeof__(lhs) *)&(lhs) = rhs;`) finds these.
- **Loops the original leaves unreduced.** In four guards the original's loop recomputes
  `i * size + base` on every pass: text func_001477F8 (outer loop), unk_205238
  func_00148FD0, unk_204950 func_00146628 and unk_1f6ac0 func_001018C8. Sibling loops in
  the same files are strength-reduced, so it is not a file-wide flag in the first three.
  What is known:
  - A `goto` loop (`i = 0; loop: ... if (++i < 16) goto loop;`) has no loop notes, so
    loop.c skips it: no strength reduction, but also no hoisting. unk_1f6ac0 goes from 53
    to 29 aligned that way. Its original still hoists `sp+4` and `sp+8`, so loop.c did run
    there and only declined to reduce.
  - `-fno-strength-reduce` takes unk_1f6ac0 func_001018C8 from 80 to 27, and that unit's
    other ten functions still match with the flag. A per-unit flag is possible but
    unproven; what is left differs in which addresses get hoisted.
  - For unk_205238, a goto layout gives the original's block order (entry test, slot
    fill, loop with `i < 16` at the top), but no natural form does. A `break` exit copies
    the original's first test to the entry, but the loop is still rotated and reduced.
  - text's inner loop (`for (...) if (a && b) break;`) already comes out like the
    original: expand_end_loop moves everything up to the last jump to the loop exit
    within 30 insns to the end, and jump.c copies it to the entry.
- **loop.c hoists a load past calls that only lie on exit paths.** In hhobject
  hhObjectNoteCurrentCountGet, `clip = motion->clip` at the loop top is moved out of the
  loop (the `-dL` dump says "moved") although the loop contains two calls, both on paths
  that return. The original reloads it on every pass. Reading through a differently typed
  pointer, or testing `clip->track_count`, does not stop it.
- **`a + -b` always folds back to `a - b`.** hhmodel func_0011A968's original negates the
  stride once (`negu`) and adds it. Every spelling tried (`i += -(int)two`, a negated
  temporary inside or outside the loop, `long`) comes out as `subu`, or as a folded
  constant. The original's `li 2` in two delay slots is reorg copying the preheader's
  load.
- **Leads, not matched.** unk_211d50 func_00186CE8: `r = mag;` as its own statement, with
  `r * (1.0f / 128.0f) / 30.0f` written inside each product, puts the scaling after the
  cosf call as in the original (43 to 36 aligned, but 77 to 81 in match.py). Our
  `0x8000 - ang` is folded and computed before the call. With ANG2RAD moved into a
  `static inline float` function as well, every angle instruction matches (see the next
  item), but the original keeps `mag` in s0 and `ang` in s2 (ours a0/s1), and the counts
  get worse (46 aligned, 95). hhfont func_00116068: a
  separate pointer for the code compares, with `map[i].index` read on the found path,
  gives the original's found code, and `goto range` helps (75 to 51 aligned). cse folds
  the first `r < D_001D7DB0 + 5` test, which the original runs.
- **An inline function keeps each `+ 0x8000` as the original's `la`.** The original's
  `ori $1,$0,0x8000; addu $2,$1,$2` is the assembler's expansion of `la $2,32768($2)`.
  gcc emits that when combine folds a single-use 0x8000 into the add. Written inline in
  an expression, cse shares one 0x8000 register between the uses (`li $17,32768`), and a
  `(unsigned short)` cast folds the add to -32768. Written as `static inline float
  hh_angle_rad(int a)`, each expansion keeps its own constant, which combine then folds.
  `-x + 0x8000` written directly folds to `0x8000 - x` (`li; subu`); through the inline it
  stays `negu; la` as in the original. This matched hhobjmot func_00124F50, together with
  reading the first angle through `key` (the seek just stored it to `*cursor`; later reads
  come after calls and reload `*cursor`). Test such forms by compiling a scratch file
  directly to assembly (`COMPILER_PATH=tools/compilers/ee-gcc2.96/ee/bin
  tools/compilers/ee-gcc2.96/bin/ee-gcc -S -O2 -G0 t.c`).
- **A second loop that continues the first one's index wants its own variable.** hhfile
  func_00114050 (8.3 name copy): `for (; i < 8; i++)` after a copy loop lets gcc reuse the
  copy loop's `i < 8` flag at the exit; the original recomputes it from a copy, which is
  `for (j = i; j < 8; j++)`. Matched from 37 aligned at once.
- **An address taken before a call, stored through after it.** hhfile func_00114C88
  computes `&D_0032F958[i]` before the debug print and stores `buf` through it after:
  `p = &D_0032F958[i]; func_001433A8(...); *p = buf;`. Look for this when the original
  has an address add in a call's delay slot and our build computes it after the call.
- **Block order from gotos.** hhfile func_00115370 places the archive lookup (the second
  half of an `||` test) after the hash code: `if (!A) goto arc; hash: ...; goto done; arc:
  e = B(); if (e == NULL) goto hash; ...`. hhfont func_00116068 likewise puts both loops'
  return paths after the loops (`goto found;` / `goto range;`, labels at the end), which
  matched its range loop (75 to 26 aligned). The base-name choice in func_00115370 needed
  `if (p != NULL) p++; else p = name;` (one variable for both, as the original's
  registers show).
- **Per-case local pointers leave a loop unreduced.** unk_204950 func_00146628 (a permuter
  lead, written naturally): each switch case reads its size array through a local
  pointer (`s = &h->size` for bytes, `hw = h->size.h`, `ww = h->size.w`). The byte loop's
  index then stays unreduced and the other loops get the original's copies.
- **Leads.** unk_205238 func_00148FD0: a `break` out of the loop (found code after it)
  gives the original's copied first test at the entry and the `i * 4` reuse, but the loop
  is still strength-reduced. hhfile func_001151E0: the original reloads `*pp` after the
  search loop; our cse reuses the search's register however the search is spelled.
  im func_00168CC8: the original keeps only `%hi(D_0031C420)` across the calls and adds
  the `%lo` at each use; ours keeps the full address (no spelling of the second use or
  early return changed it). The `-fno-gcse` and `-fno-schedule-insns` flags do not
  explain it.
- **Missing wrappers, again.** hhobject func_00123110 matched once sceVu0ApplyMatrix went
  through `static inline hhVu0ApplyMatrix` (35 to 11 aligned at once), the quaternion matrix
  was a direct `func_00133068` call (not the hhQuatToMatrix inline) and `euler[3] = 0` was
  stored last. The same wrapper took unk_1f6ac0 func_001018C8 from 53 to 38. A quick
  sweep that wraps each direct library call in its own inline, alone and in combination,
  finds these.
- **memstr func_0015E260** (permuter, after the range bounds were taken into locals): the
  age table read into its own local (`tbl = D_001DCB08; h = D_001DCC30; for (i = 0, w =
  tbl; ...)`) fixed the last register naming.
- **The or-chain range fold, inside a condition:** hhtext hhTextPuts's Shift-JIS lead test
  `c >= 0x80 && (c < 0xA0 || c >= 0xE0)` folds to `(c - 0xA0) < 64`; `if (c < 0xA0) goto
  lead; if (c >= 0xE0) { lead: ... }` keeps both compares (25 to 18). What is left there:
  the original copies the loop's hoisted `lui` of the jump table and its first load into
  both arms of the object check; no loop or assert form tried reproduces it.
- **Leads.** text func_001474A8 (21 aligned): the original adds the `[1]` slots' 4 to the
  index (`i * 16 + 4`, shared by `str[1]` and `len[1]`) instead of the displacement; no
  spelling of the second slot changed it. unk_204670 func_00144D08: the original computes
  `99 * 4` at run time from a register holding 99. text func_001477F8: the original's
  inner loop has its first pass peeled (with `e + 0` folded) and the bound test at the top.
  unk_1f6410 func_00100F48: the original hoists 0x66EE8 into s6 before the loops; a local
  (`int size = 0x66EE8;`) does not.
- **A hoisted value copied into both predecessors of a loop is gcse's PRE: the original
  loop was a goto loop.** hhtext hhTextPuts duplicates the jump table's `lui` into both arms
  of the object check (and reorg steals the loop's first load into the assert arm's `b`).
  With `for (;;)` loop.c hoists the `lui` once into the preheader; with `next: c = *s++;
  switch (c) { ... } goto next;` there are no loop notes, loop.c leaves it, and gcse's PRE
  inserts it at the end of each predecessor. That matched. The C jump table then needs its
  `INCLUDE_RODATA` removed, and a string the function uses first moves into it as a literal
  (`HHTX_ASSERT_OBJ_MSG(self, "...")`; later users get config/undefined_syms.txt entries).
- **No strength reduction, no hoisting, rotated: a goto loop with the test at the bottom.**
  `k = 0; if (k < n) { top: ...; k++; if (k < n) goto top; }` keeps the index multiplied each
  pass (text func_001477F8's outer loop, unk_205238 func_00148FD0: 35 to 7, written in the
  original's block order, entered at its first slot test, with the loaded slot pointer
  carried into the compare). Where the original hoists other invariants of the same loop
  it is not a goto loop (hhpartic func_00139280, unk_1f6ac0 func_001018C8 and hhobject
  func_0011F858 got worse).
- **A peeled first pass with the index folded to 0 is jump.c copying a compound loop exit
  test.** text func_001477F8's inner search: `for (j = 0; j < k && (key != e[j].key ||
  off != e[j].off); j++) ;` gives the original's copy of the whole comparison ahead of the
  loop; `for (...) { if (match) break; }` copies only `j < k`.
- **Re-test "matches in match.py" guards in the full build now and then.** hhprofil
  func_0012E7B0's guard blamed a delay-slot detail; unguarded, the default build matched
  (something fixed it since). The others (hhobject func_00121DD0; saveload func_0017E160,
  func_0017E210, func_0017EA40, func_0017EF98) still fail as their notes say.
- **An `extern inline` copy of a callee does not stand in for its definition.** To give
  hhobject func_00121DD0 the nothrow call to hh_object_free without emitting it, a gnu89
  `extern inline` copy of the draft was placed first: gcc inlined it into the caller.
- **Remaining work (2026-12-11).** 114 real game functions (about 82 KB); the rest of
  progress.py's 122 are crt0 stubs, the task switcher's setjmp/longjmp (hand-written) and
  two memfind switch-case labels the scan takes for functions. By aligned diff: 5 already
  match but wait on a callee (hh_object_free; saveload's slot helpers, which are the
  `&sym + 4` split; func_0017D388), 28 at 1-10, 27 at 11-30, 28 at 31-80, 26 above 80 (39 KB,
  half the bytes: hhmodel's draw and mesh packet, the object loader, the particle
  draws, cpget's rule sets). The SDK blob (239 KB) is libpad, libcdvd, libgraph, libdma,
  libkernl, libmc, libsdr, newlib and libgcc, none identified or named yet.

## Session 17 (2026-12-11): the `&sym + 4` split, a call audit, SDK names

- **The `&sym + 4` split is an array in the original.** gcc 2.96 lays out each field as a
  byte offset in 16-byte units (`DECL_FIELD_OFFSET`) plus a bit remainder
  (`DECL_FIELD_BIT_OFFSET`). get_inner_reference adds the units, and every constant array
  index, to the variable offset; the remainders become a constant that expand_expr folds
  into the base. So a run of named fields starting 4 bytes into a unit is addressed as
  `x + field` displacements, while the same bytes as an array (`int spr[3]`, indexed by a
  constant) give the original's base register `&sym + 4` with the elements as
  displacements. saveload's slot sprites (`int spr[3]` with `SL_SPR_*` indices, seven
  functions) and unk_205238's poll entry (`int v[2]`, `POLL_ID`/`POLL_STATUS`) matched that
  way. Look for it wherever the original keeps `sym + 4/8/0xC` in a register and adds the
  index to it, and name the indices with an enum.
- **hhobject hh_object_free calls its assert reporter as a `void` function.** The header
  declares func_00134B58 as `int`; with that the line store stays after the others. A
  `void` asm-label alias (`extern void hh_assert_v(const char *, ...)
  __asm__("func_00134B58");`) used in that function's asserts matched it (a permuter find:
  it redeclared the reporter `void`). A sweep of the same alias over every other guarded
  function that asserts changed nothing. func_00121DD0 then matched too: calls to a
  function compiled earlier are nothrow.
- **An `extern inline` copy cannot make calls nothrow.** With a variable-size
  `__builtin_alloca` in it, gcc 2.96 neither inlines an `extern inline` function nor emits
  it (a constant-size alloca is folded and the body is inlined). But it never compiles such
  a body, so calls to it are not nothrow: saveload func_0017EA40 still gets its one
  `bltzl` after the memcard call. 2.96 ignores both `noinline` and `nothrow` attributes.
  saveload func_0017EA40 and func_0017EF98 wait for func_0017D388.
- **tools/audit_calls.py** compiles every guarded draft and compares its call sequence
  (targets resolved to addresses through the map, undefined_syms and symbol_addrs) and
  its constant call arguments with the original. Its first run found:
  - cpget func_00155C10: `500 - (a() + b() + c() + d() + e())`. gcc evaluates the five
    calls out of order; the original adds them one statement at a time (`v = a(); v +=
    b(); ...`).
  - hhobject hh_object_get_by_handle: cases 23 and 24 call func_0013BB10/func_001234C8 in
    each arm of a test where the draft called them once (cross-jumping merged only the
    tails). Case 24 is a lookup in each arm and one func_001214A8 call after.
  - saveload func_0017D388: the directory list is indexed (`list[i].name`, which loop.c
    strength-reduces into the original's pointer), not walked with `ent++` (139 to 119).
    Setting `press` in each arm of the opening test, without an initializer, gave the
    original's delay-slot fill.
  The audit is clean for the rest apart from block placement (unk_211668 func_00184710).
  The `a0`-`a3` constant check reports unk_1f6ea0 func_00103888, where `a1` is a temporary
  for stack stores (a false positive).
- **SDK names.** config/symbol_addrs.txt names 155 SDK functions from the game's extern
  comments (libpad, libcdvd, libgraph, libvu0, libdma, the kernel, libsif, libmpeg, libmc,
  newlib), and the eight soft-double helpers gcc calls by name (`fptodp`, `dpadd`, `dpsub`,
  `dpmul`, `dpdiv`, `litodp`, `dptoli`, `dptofp`). sinf and cosf are told apart by the
  kernel each calls first (`__kernel_sinf` at 0x1B79D0, `__kernel_cosf` at 0x1B7018). C
  calls the non-builtin ones by name. libc names stay `func_` names in C, because gcc
  2.96 treats `memset`, `strlen`, `sinf` and others as builtins, which changes code;
  config/undefined_syms.txt aliases them (`func_001BD148 = memset;`). The two network
  libraries share several names (send, recv, terminate) and stay unnamed. Renaming
  symbols does not change the ROM: the check compares a raw binary.
- **Tried without success:** text func_001474A8's Word layout (wrapping `str` or `len`
  in a struct, `aligned(8)`) and every spelling of the `len` stores. With the stores
  plain and the `len[0]` address taken before the call, everything matches except `len`,
  which our build addresses as `(q + i*16) + 16` and the original as `(q + 16) + i*16`.
  hhmodel func_0011E130 (a local work pointer, a shared inline: 9 to 8 at best).
  Permuter result rejected: unk_209790 func_00162210 (it sets `who = 'm'` before the `$m`
  test, which changes `who` for other escapes).

### Session 17, later: goto loops, case nodes, exit blocks, hand-written asm

- **An unaligned loop top means no loop notes.** gcc 2.96 aligns a loop's top label
  (`.p2align 3`, one `nop` when needed). sound func_0010DEC0's original loop starts at an
  unaligned `jal` with the semaphore's `lui` in both predecessors (gcse PRE), so the
  original was a goto loop (`top: ... goto top;`), not `for (;;)`. Look for a missing
  pad nop at a loop top as evidence.
- **Two case values tested apart but sharing a body.** gcc groups consecutive case
  values into one range node only when their labels lead to the same insn at expansion
  time. The original tests sound's core value 0 and 1 apart (a four-node tree rooted at
  1) and branches both to one body: case 0 held a statement that existed at expansion
  and was deleted later. Any dead store gives it (`case 0: ret = 0; case 1: ...`). Two
  copies of the body (`case 0: X; break; case 1: X; break;`) give the tree but are not
  cross-jumped.
- **Exit blocks moved before the loop.** unk_211668 func_00184710's original places the
  GetPicture error block (print, then hang) between the loop's entry jump and its top.
  That is loop.c `find_and_verify_loops`: it moves a block that is the target of a
  conditional jump and ends in a jump out of the loop to a barrier near the jump's
  target. Ours is the fall-through of the `if` and ends in its own loop, so it stays.
  Tried: `goto fail` to a block at the loop end, a hang at the end of the function,
  `hang: goto hang;`, `while (1)` (42 at best, the unchanged draft).
- **Equal-priority constants.** faceplt func_00163CE0's two float constants (146.0f,
  255.0f) live four insns each; local-alloc breaks the tie by quantity order, which
  follows the first scheduling pass. No source order changes it (the `-da` dump,
  build/esc/src/faceplt.c.19.lreg).
- **Hand-written routines.** hhpartic's task context switch (func_0013C0D4/func_0013C18C:
  `sq` of the saved GPRs, `swc1` of all 32 FPU registers, setjmp/longjmp for hhtask) is
  written out in a top-level `__asm__` with the EVA2-ASM markers. tools/progress.py counts
  functions defined by `.globl NAME` in such a block, and skips the two memfind switch
  cases the scan lists as functions (jlabel): 3663/3771.
- Also: option func_0017B4C8 4 to 2 (best of all 720 orders of its six header stores;
  the `items` store still comes first), saveload func_0017D388 119 to 89 (the broken-slot
  code repeated at both of its sites, `info` computed after the first sprintf).
- **An argument copied into a local.** The original's prologue copies an argument
  through v0/v1 (`daddu v0,a0,zero` ... `daddu s0,v0,zero`) when the function works on a
  local copy made later (`SaveChunk *chank; ... chank = data;` after the first call).
  With the copy, gcse also hoisted only the table's `%hi` out of gmsave func_00159DA8's
  goto loop, as the original does (matched). Grep the originals' first 40 instructions
  for `daddu $2, $4, $0` to find candidates.
- **Test order inside a loop.** kanoh func_001049A0 matched after a sweep of all 120
  orders of its five pad tests (the exit test first). Moving a test past a `break` is
  safe when what it updates is dead after the loop; check that before adopting an order.
- **A result variable for one arm.** unk_2060e8's ease functions get every register with
  `if (t < n) { int r = to; if (n > 0) r = ...; return r; } return to;` (9 and 6 to 2).
  The original's last difference: the computed path returns at once and the default
  `return to` is a block of its own after it (reorg copies `to` into both delay slots and
  a pad nop aligns the second `jr ra`).
- **Tried without success:** hhmem hhMemPoolAlloc's second search loop (every rotated
  spelling compiles the same; the original keeps a separate first test), debug
  func_00105930's id switch (the original emits the case-4 node as if it were not a
  single value), cpget func_00156ED8's argument order (inline wrappers), hhmodel
  func_0011E130 (work pointers, address pointers, an inline setter; the `(&w->light[i])[0]`
  form gives 7 but drops the original's +8 split), hhtex func_0012FF90 (all 720 orders of
  six stores with `rec->id` stored directly: 35 at best, worse than the draft).

## Session 18 (2026-12-12)

- **Motion key builder.** hhobjmot `func_00127920` matched by including the track base
  calculation in a sweep of the initialisation order. Keep the clip store first (the
  session 17 permuter result), compute the base, clear the high and low frame halves
  separately, then set blend, step and blend_step. The motion loader's guard also hid
  the allocator prototypes, comment string and track table needed in the default build.
- **Primitive bounds.** The only float in `.lit4` is sqrt(2) (0x3FB504F3). The radius
  is half the diagonal of the square enclosing the primitive, in pixels. Both the depth
  bias and bounds helpers now use HHPrim in hhprim.c, starting at 0x12A5C8. Assemble
  this unit with `-Wa,-G,4` and compile it with `-G0`. The assembler expands the
  `li.s` for sqrt(2) to a GP-relative load with an R_MIPS_LITERAL relocation. The other
  constants only need the upper halfword. The linker map shows hhprim.o contributing
  exactly four bytes at 0x215780. The splat segment is now `.lit4, hahig/hhprim` and
  the source mirror no longer substitutes an instruction word for the old asm fallback.
- **Easing.** The boundary of an inline matters. In both `func_0014FAF8` and
  `func_0014FB68` keep `if (t < n)` in the caller and return an inline helper that
  checks `n > 0`, evaluates the curve or returns the destination. Putting both tests
  inside the inline lost the register assignment. The result temporary merged the exits.
- **8-bit light colour.** For hhfont `func_001173B8`, take the address of the colour
  within the key first. Load the red/green pair as unsigned short and pass it to a
  signed short inline parameter. Converting the upper byte with `(unsigned char)(x >> 8)`
  now produces the original sll 16 / srl 24. In `func_001176C0` the same helper fixes
  the extraction. The remaining differences are registers in case 0x23.
- The full call audit still reports the two known session 17 differences in
  `func_00103888` and `func_00184710`. Store order sweeps including the descriptor
  initialisation in option, the ID load in hhtex and the tag writes in hhprim
  `func_0012C318` did not produce matches. No new decomp-permuter results adopted.

## Session 19 (2026-12-12)

- **Movie playback.** In unk_211668 `func_00184710`, put `goto decode;` first inside
  the while loop, followed by the failure label, print and infinite loop. Start the
  usual body at `decode:` and branch back to the failure label on a negative
  `sceMpegGetPicture` result. gcc drops the initial goto and puts the failure block
  between the loop entry jump and the first decode instruction.
- **Counting loops.** In unk_204670 `func_00144D08`, increment i from zero to n - 2
  and copy sprite n - i - 2 to n - i - 1. This keeps 99 in s2. In gsbuf
  `func_0010C8C8`, reuse size for slots still needed during eviction and cnt for the
  final unlock loop. This fixed the count, run and start registers. Store the
  residency bit before the slot pointer. A void pointer for TexInfo.slot gives
  the right order and keeps the pointer width on the native side.
- **Texture parser.** In hhtex `func_0012FF90`, the old i18 field is the allocation
  that the sub-textures share. Declaring cellBuffer as void * lets the allocator
  and free routine take its address directly. Store the sub-texture ID before the
  cell pointer. The C parser now owns its file name, assertion and allocation
  strings. It retains the earlier permuter-derived local for rec->id.
- **Enum fields.** With ee-gcc 2.96 an enum can distinguish two word accesses for
  scheduling even where changing signedness does nothing. For a quick test, vary
  one field's type at a time in a scratch copy, along with the order of nearby
  stores. Check the real field declaration in the full build to catch other users.
  The types below are inferred from the use sites and generated code.
  - faceplt `func_00164978` uses the existing FacePltState enum for the state field
    and local. Set the old plate's timer, duration, shake and state in that order.
  - option `func_0017B4C8` uses an enum for the selection cached by the help display,
    with -1 for no selection. Set items first. The constructor emits the file name
    so later functions can use ASSERT directly.
  - unk_204880 `func_00145C78` and `func_00145E00` load the draw priority before
    storing the first colour when the descriptor's priority is an enum. The other
    shapes also match with this declaration.
- **Still guarded.** hhmodel `func_0011E130` uses a work pointer and a shared return
  label as in `func_0011E710`. Only the stores at 0x11E1B0 and 0x11E1B4 are reversed.
  Pointer and index variants still gave two differences. The full call audit reports
  only unk_1f6ea0 `func_00103888` using a1 as a temporary before `func_00101B80(void)`.
  No new decomp-permuter results adopted.

## Session 20 (2026-12-12)

- **ADPCM playback.** In `func_00141BA0`, send disabled playback and the upper index
  bound to the failure label inside the final validation check. Keep the direct
  return for an invalid descriptor or nonpositive index. Take the Adpcm pointer in
  case 2. Together these keep state in s0 and reuse s1 for the state address.
- **Main loop.** cdfile `func_00106950` calls rand with no arguments. The frame
  counter's address happens to be in a0. Removing that argument lets gcc hoist the
  high half of the Game string instead. Decrement n after the optional callback.
- **Signatures.** Texture upload `func_0010A5A8` tail-calls `func_0010C010(info, 1)`.
  The model draw checks v0. Return the slot status in C and share the single-argument
  prototype and TexInfo layout through game/texture.h. HahiGModelDraw stays guarded.
- **Memory card test.** In `func_00100F48`, keep the length for the comparison in a
  local set before the file loop. Repeat the buffer + 0x14 expression at each access
  and increment no after sleeping. The assembly indexes the run counts at i * 16
  + j * 4 bytes, so use a flat table for its overlapping passes. The third output
  of `func_001410F0` is the format flag. The original reads into D_00333A30 and
  accumulates from the separately allocated buffer. This unusual behaviour is
  preserved. Only the ori and addiu at 0x1010D8 and 0x1010DC are swapped.
- For batched source experiments insert the variants at the function's position.
  Appending them after all callees changes delay slot scheduling in cpget.
  No decomp-permuter results adopted.

## Session 21 (2026-12-12)

- **Stick movement** in unk_211d50 `func_00186CE8` repeats the entire magnitude
  expression inside each product and uses view_ang2rad for both angles. Avoid
  even a local float for the converted magnitude. This keeps mag in s0, ang in
  s2 and the scaling after cosf while converting mag before the call.
- **Character reset** in `func_00186F40` reads the transform flags before copying
  the position. Store the updated flags with a four-byte __builtin_memcpy before
  the unaligned position copy. This gave the original store order and freed v1
  for the second half of the copy. The same technique did not resolve the last
  stores in hhmodel `func_0011E130` or the weekday store in gmsave.
- **Free camera** in `func_00188A98` uses an inline degree conversion for all three
  rotation arguments to hhTextPrintf. This also hoists the high half of the format
  address into s6. The rectangle and home position constants now come from C.
- **Fade track** in hhfade `func_001379F8` now has the original 92 instructions
  and 48-byte frame. A long byte stride, a byte pointer for stepping and the
  separate short view of the frame in the forward test bring the raw difference
  count from 80 to 33. The original keeps the key in a3, copies it to a0 and
  reloads it earlier after the backward step. Still guarded.
- The memory card test remains two instructions off after trying inline helpers
  for the flag loop. No decomp-permuter results adopted.

## Session 22 (2026-12-12)

Seven hhprim functions added 4048 bytes, reaching 3690/3771 and 489760/556108.
The flat fan, triangles and lines (func_0012C318, func_0012C7E8, hhPrimAddFLines)
use a local HLTagWord. Copy the tag word to p[4], update the local 15-bit nloop,
then write it back. GCC removes the first store but it affects scheduling. Direct
bitfield writes through the packet pointer and explicit masks gave different code.

The Gouraud strip, lines and fan (func_0012C528, func_0012C9F8, hhPrimAddGTrifan)
also need p[6 + i * 2] and p[7 + i * 2]. Strength reduction makes the extra copy
of the packet pointer and fixes register allocation even in the preceding assert.

For hhPrimAddFTri, read giftag[0] and giftag[1] into locals before either store.
This also leaves only five reordered instructions at 0x12BEE4 in hhPrimAddFRect
and 0x12CF80 in hhPrimAddFLine. Moving the loads among coordinate temporaries
and permuting all six packet stores in FRect did not close the gap. Both stay
guarded. The call audit still flags only the unused a1 at func_00103888 call 39.
No decomp-permuter results adopted.

## Session 23 (2026-12-12)

All six remaining hhprim packet writers matched, adding 4872 bytes. Game
progress is 3696/3771 functions and 494632/556108 bytes.

- FRect and FLine match with unsigned long long for the static GIF tag array
  and unsigned long for the packet. GCC schedules the loads differently with
  those distinct types. FTri also matches with the same type and direct writes.
- GRect reads Y as unsigned and X as signed. Separate the colors from the
  positions and write position slots in the order 4, 6, 10, 8. Moving the Z
  calculation and primitive code assignment fixed the last register rotation.
- TRect and GTRect write positions before calculating UVs. GTRect clears slot
  15 first and writes colors last. This removes two stack spills.
- DivTRect (func_0012D878) also writes positions before calculating UVs. Load
  x0, x1, y0, y1 into locals in that order before loading Z. Moving UV writes
  alone reached 35 differences. The local coordinate loads closed the gap.

No decomp-permuter results adopted.

## Session 25 (2026-12-12)

`func_00153148` in cpget matches, adding 1960 bytes. Read the age table selector
before entering the rank loop. Write the score and capture the running total.
Write the list pointer, load the kind weight and increment the count in separate
statements. Multiply into the score temporary again before adding it to the
captured total. This gives the same register and store order in all eight copies.

The remaining assembly from cpget covers 8484 bytes. In the relation gatherer
`func_00153F60`, the original keeps the outer limit at sp+32 and uses a separate
pointer at sp+36 to address the inner loop's counts from the third field of each
record. Factoring the byte stride and taking the three counts into locals did
not reproduce the 128-byte frame. The draft stays guarded. No decomp-permuter
results adopted.

## Session 26 (2026-12-12)

Two functions added 1188 matching bytes, reaching 3699/3771 and 497780/556108.

- evseq `func_00170390` computes the first step pointer before the final state
  writes. The debug print takes "Create" alone. The pointer happens to remain
  in a1 at the call. Use D_0020DC80 and D_0020DC88 for "event/" and ".EVS".
  New literals for those strings shifted the jump table and following data.
- unk_209790 `func_00162210` uses two unsigned char locals for the loop test.
  The assignment through the first local gives the original initial register
  copy. Use the test value for the dollar-sign comparison and keep the
  guarded draft's permuter-derived reread for the byte copied to the output.
  No new permuter result was used.

The face plate draw still differs by four instructions around the two zoom
constants after trying separate float intermediates and reordering their
assignments. In the save directory scan, a strided view starting at the first
name improved the aligned comparison slightly. It left the branch layout and
scratch register differences open. Both drafts keep their assembly fallbacks.

## Session 27 (2026-12-12)

- hhobject `func_00120E50` now has the original 105 instructions. Fetch the
  first child's sibling before entering the loop. Move to the saved sibling
  before the reparent call and fetch the next sibling in the loop condition.
  Only the argument copy and root load at 0x120F08 and 0x120F0C are swapped.
  The function stays guarded.
- In saveload `func_0017D388`, the original uses the existing D_0031E7E0 symbol
  for the first directory name. A strided name array at that symbol and offsets
  +0x2A0 for the file directory and +0x460 for slot info align the pointer setup
  and calls through the first file listing. The name pointer and slot base
  swap registers. The error branches and successful slot writes still differ.
  The scratch candidate is 0x30C bytes against the original 0x318.
- Moving the poll to the bottom of the slot picker `func_0017E680` improves the
  loop comparison and restores the 80-byte stack frame. The cursor selection
  and register allocation still differ. No permuter results adopted.

## Session 28 (2026-12-12)

- The guarded saveload `func_0017D388` draft now uses SaveNameView at
  D_0031E7E0. The name rows have the size of a directory entry. The work
  view starts with the first name and places the file directory and slot
  array at +0x2A0 and +0x460. This gives 195 instructions and 112 raw
  differences in match.py, down from 203 instructions and 152 differences.
  The original has 198 instructions. Grouping the slot status fields in an
  array gave no further improvement.
- Tested `func_0017EA40` in the default build with its filename emitted by
  C and a temporary linker symbol for the assembly users. The sole ROM
  difference was bltzl instead of bltz at 0x17EB94. Changing the return
  structure and prediction expressions did not resolve it. The writer and
  the temporary symbol were restored to their previous state.
- No permuter results adopted. The call audit still reports just the
  documented unused argument register in `func_00103888`.

## Session 31 (2026-12-13)

The number-input loop `func_0014F758` matched, adding 524 bytes. Load
`my.slot` into a local base, set `redraw = 1`, then calculate `base + i`
and read the slot. Splitting the address gives the original v1 address and
v0 editor pointer. Assigning redraw there also restores the prologue's save
order. The final match has no unused offset temporary.

The note key seek `func_00124128` still has ten register differences after
trying a local clip pointer, narrower frame values and separate cursor
stores. No permuter results adopted.

## Session 32 (2026-12-13)

The choice dialog initializer `func_00161070` matched, adding 260 bytes.
Declare the slot state field as `ChoiceSlotState`. In the initialization loop,
read `choice.cur` into a local, write `CHOICE_SLOT_EMPTY`, then read the arrow
sprite. Keep the reloads of `choice.cur` after calls.

Changing the order of the six event assignments in the battle sync run case
reduces `func_00103888` from 14 to nine differences in match.py. Assign `partner`
before loading the time of day. The original still reads the spilled character
ID earlier and stores it in the call delay slot. The function stays guarded.
No decomp-permuter results adopted.

## Session 33 (2026-12-13)

In cpget `func_00153F60`, take separate bases for the count and limit tables.
For each person, advance a pointer through each three-field record and count
down from two. Reload the count after the clamp call, as the original does.
This reduces the raw differences in match.py from 533 to 484. The draft is 568
instructions and the original is 572. The outer bound and index still use
different registers and stack slots. Store order sweeps and alternate forms
of the gather loop gave no further improvement.

The memory card test, face plate draw, model light assignment and object
reparent loop retain their previous differences. No decomp-permuter results
adopted. The cpget call audit passed.

## Session 34 (2026-12-13)

The memory sorter `func_001527F8` now has the original 165 instructions and
differs by 44 in match.py, down from 154. The two callers pass `Mem **` for
the values. Use that type, put the stack-pop block before the partition,
and compute the two partition lengths before testing them. The remaining
differences are register allocation and instruction order. The compiled
draft and original routine returned identical key and value order in 153
cases run through an instruction interpreter in the build scratch directory.

The save directory scan's combined error branch and the float position
track's typed key walk did not improve their comparisons. No decomp-permuter
results adopted.

## Session 35 (2026-12-13)

Reordered the heap header stores in `func_0014A328` and accessed the small
list head's size and frame through a union word view. The initializer has the
original 61 instructions and differs by 12 in match.py, down from 32. The
compiled and original routines produced identical header and heap state in
24 instruction-interpreter cases, covering both heap modes.

In the CD read state machine `func_00107A30`, write the read call in the head,
body and tail cases. GCC still joins them into one `sceCdRead` call. The draft
grew from 148 to 154 instructions against the original 156. The aligned
comparison improved from 74 differences to 62, while the raw comparison
went from 119 to 121. The current-request address and branch layout still
differ. The heap initializer and CD read state machine stay guarded. Both
units passed the call audit. No decomp-permuter results adopted.

## Session 36 (2026-12-13)

The model light slot setter `func_0011E130` matched, adding 144 bytes.
Declare `HHModelWork.lightx` as an array of `HHModelLightMode` unions. The
integer member gives the compiler the aliasing it needs to keep the pointer
store before the parameter store in the single-model path. Casting the stores
alone did not give the same result. `-fno-strict-aliasing` and
`-fno-schedule-insns2` each matched the setter in isolation and changed other
model functions. The union matches with the standard build flags and the full
ROM build passed. No decomp-permuter results adopted.

## Session 37 (2026-12-13)

The profiler meter `func_0012EB78` now has the original 391 instructions
and differs by 36 in match.py, down from 282. The extra-frame boxes use a
descending count with a separate ascending position index. Increment the
position index before calling `hhPrimAddFRect`. The tick constant now emits
0x460F6EBF, the same value used by the profiler text dump and the original
meter. The floating-point scheduling and the GPU bar's quotient and call
setup still differ. No decomp-permuter results adopted.

## Session 38 (2026-12-13)

The profiler meter `func_0012EB78` matched, adding 1564 bytes. Reuse a single
`elapsed` local for the two sample differences. Compute the frame span from
`PROFILE_FRAME_TICKS` and the start time after the first sample difference.
Use a separate local for the GPU frame count across the filled rectangle call,
then assign it to the extra-frame box counter. This reproduces the floating
point schedule and GPU rectangle delay slot. The full ROM comparison passed.
No decomp-permuter results adopted.

## Session 39 (2026-12-13)

In `func_0015A128`, assign `d.wday` after reading the year and month. The
candidate has the original 54 instructions. The weekday clear is now the
only instruction out of order, down from three differences in the aligned
comparison. The raw comparison still reports 24 differences because the
clear moves past the input loads and part of the date arithmetic. The draft
stays guarded.

`match.py` now checks the original function length against the all-assembly
scan. Missing or extra instructions produce a diff even when the overlapping
bytes match. With the profiler meter as a baseline, the matcher rejected a
candidate shortened by two instructions and one extended by an instruction.
No decomp-permuter results adopted.

## Session 40 (2026-12-13)

In `hh_particle_line_packet_create`, read the trail size once before the
vertex loop in each block. The raw comparison falls from 159 to 148
differences. The draft is 271 instructions against the original 270. The
original keeps the high half of the first GIF tag address across the frame
loop. Explicit tag pointers, packed struct copies and different footer
branches did not reproduce that schedule.

The emitter's vertex pointers now use `points[2][8]` with a frame buffer
index and a trail point index. The other three guarded particle functions
kept their previous diff counts. The instruction interpreter compared the
packet, GIF tag and emitter bytes with the original in 112 cases, including
both buffers, trail lengths 0 through 7 and packets spanning multiple blocks.
The draft stays guarded. No decomp-permuter results adopted.

## Session 41 (2026-12-13)

In the fade track `func_001379F8`, keep the byte cursor from the backward
seek for the first forward step. Give the first lookahead its own local.
The candidate is down from 33 to 22 raw differences, with the original 92
instructions. The backward reloads and first forward test still differ.
An instruction-interpreter check compared calls, final cursor and start frame
with the original in 567 cases, including frame changes during the seek.

In the object initializer `func_00122088`, assign the tail's work pointer
first, set the table index before the second global reset, and give the note
table's empty value a local. Raw differences fall from 14 to nine. The
ordering table setup still has two switched base registers and different
store scheduling.

The heap initializer `func_0014A328` drops from 12 to ten differences. Use the
union view for the small-head caller and final header size, and clear the
final link last. The original and compiled draft produced the same heap state
in the 24-case instruction-interpreter check. All three drafts stay guarded.
No decomp-permuter results adopted.

## Session 42 (2026-12-13)

The display packet initializer `func_00142210` matched, adding 424 bytes.
For the last two blur packet copies, take the destination address into `b`,
copy it to `dst`, and use `dst` for both operands of the struct assignment.
The compiler emits the original 106 instructions with the expected address
registers. The full ROM comparison passed.

Different frame-halfword reads and backward-loop store orders gave no further
improvement for `func_001379F8`. Explicit entry pointers in the MotionLink
dispatch did not reduce its aligned differences. No decomp-permuter results
adopted.

## Session 43 (2026-12-13)

In `hh_mem_alloc`, copy the selected block before reading its size and
subtract the request in its own statement. The draft retains the original
270 instructions and drops from 45 to 41 raw differences. The remaining
differences are in the low-end cut, remainder registers, and used-list
insertion. The original and compiled draft agreed on return pointers,
helper calls and heap state in 192 valid allocation cases. These cover
both allocation directions, whole blocks, splits, and owner pointers.
The draft stays guarded.

Outer archive loop changes did not lower the aligned count in
`func_001151E0`. Explicit word and length offset locals did not help
`func_001474A8`. No decomp-permuter results adopted.

## Session 44 (2026-12-13)

In the CD read state machine `func_00107A30`, route head and tail reads
through the same scratch-buffer setup and issue all reads at one call site.
After copying the head sector, load the current request and calculate its
next LSN, remaining byte count, buffer and state before storing them. Take
the body sector count into its own local. The raw comparison drops from
123 to 102 differences with the current matcher. The draft is 152
instructions against the original 156.

The instruction interpreter compared call arguments, queue and request
fields, and copied bytes in 3,248 state updates, covering both queue slots,
read submissions, completion, retries and wraparound. The draft stays
guarded. Slot view and error branch changes did not improve the save
directory scan. No decomp-permuter results adopted.

## Session 45 (2026-12-13)

The save-date handler `func_0015A128` matched, adding 216 bytes. Read the
five signed halfwords through the `GmSavedDateChunk` layout and clear
`d.wday` before loading those fields. The typed input emits the original
early clear and keeps the calendar arithmetic intact.

In `hh_model_mesh_block_packet_create`, keep the first vertex index as an
`int` for the DMA reference and pass it as an unsigned halfword to the VIF
unpack skip calculation. This preserves more of the original separate count
computations. The candidate grew from 808 to 846 instructions against the
original 873. Raw differences fell from 788 to 763 with the current matcher.
The instruction interpreter compared written packet bytes, GIF tags and
block sizes in 3,840 cases spanning vertex offsets and batch counts, stream
formats, skinning, texturing and both buffer passes. The builder stays guarded.
No decomp-permuter results adopted.

## Session 46 (2026-12-13)

In the glyph rasterizer `func_00116180`, test the width before entering
the pixel loop and use a bottom test for subsequent pairs. Initialize
the low nibble to `0xF` and clear it if the corresponding bit is unset.
This puts the literal back inside the loop. The draft compiles to 181
instructions, equal to the original size, and the raw difference count
falls from 79 to 44. The original hoists the pitch sooner, keeps different
registers for the loop-carried values and has an additional `xori` in the
second mask test. The draft stays guarded.

The instruction interpreter agreed on texture bytes, call arguments and
dirty flags in 302 cases spanning glyph sizes, cells, glyph indices,
both texture buffers and full texture copies. Pitch and mask spelling
variants did not lower the difference count further. No decomp-permuter
results adopted.

## Session 47 (2026-12-13)

In the sound command dispatcher `func_0010DEC0`, give the write semaphore
its own C identifier with the existing linker symbol. The compiler then
assigns the semaphore and status buffer to the original saved registers.
For command 1, capture the first seven signed bytes before reusing the
address temporary to hold the eighth byte. The ninth call argument then
uses the original register without relying on argument evaluation order.

The dispatcher's matcher count drops from nine differences to three. A
trial build with the C function linked differs in six ROM bytes. It swaps
`s7` and `s8` for the jump table and the ring limit at `0x10DEFC`,
`0x10DF04`, `0x10DF28`, and `0x10E4D8`. The trial ROM matches everywhere
else, including the jump table itself. The dispatcher stays guarded.
The ring-limit variants and scheduling sweeps for the host transfer,
desire adjustment and font colour functions gave no further improvement.
No decomp-permuter results adopted.

## Session 48 (2026-12-13)

The model mesh loader `func_0011C098` matched, adding 604 bytes. Use a
separate local for the start of the material table and assign it to the
cursor immediately before the loop. Share one local for the material
allocation across both mesh paths. In the skinned path, store the material
pointer before computing and storing the bone matrix pointer. The shared
`ModelMaterial` comment stays at `D_00200160`. The full ROM comparison passed.

The object reparent loop and object initializer kept their instruction
counts after testing typed work pointers and ordering table aliases.
No decomp-permuter results adopted.

## Session 49 (2026-12-13)

In `hh_model_mesh_block_packet_create`, calculate each VIF unpack count
in an unsigned local before writing its stream's DMA reference. Keep the
DMA reference count as a separate expression. The draft grows from 846
to 854 instructions against the original 873. The raw matcher count
falls from 763 to 762. Aligning the disassembly by instruction text gives
378 differences, down from 413. Bone upload scheduling and register
allocation still differ. The draft stays guarded.

The original and compiled draft wrote identical packet bytes, GIF tags
and block sizes in 3,840 instruction-interpreter cases covering stream
formats, skinning, texturing and both buffer passes. The negative stride
variants for `func_0011A968` did not reproduce the original operand setup.
No decomp-permuter results adopted.

## Session 50 (2026-12-13)

In the save directory scan `func_0017D388`, capture the directory name
after the wildcard path is formatted and reuse it for both components of
the save file path. Set the successful slot's file index through the
`SaveNameView` at `D_0031E7E0`. The draft now has the original 197
instructions, up from 195. The raw matcher count falls from 114 to 72
and the aligned disassembly count falls from 57 to 50. Address registers
and the corrupt-save branch still differ. The draft stays guarded.

The original and compiled draft agreed on calls, paths, slot state and
return values in 2,190 cases, including directory and file errors,
bad headers, valid saves and the three save mode values tested. With the
directory scan in assembly, the save writer still selects a branch-likely
instruction at `0x17EB94`. The exception, scheduling and block layout
flags tested did not resolve it. No decomp-permuter results adopted.

## Memory card test trial link

Linking the existing C draft of `func_00100F48` into the ROM differed at
exactly eight bytes. The `ori` and `addiu` at `0x1010D8` and `0x1010DC`
are swapped. The rest of the ROM matches, including the strings and
callers. Passing the flag buffer bases and offset through an inline
helper changed the loop shape without reproducing the instruction order.
The assembly fallback remains in place.

Addressing the save directory status fields from the caption field did
not improve `func_0017D388`. Copying the value-array argument and taking
local pointers to the two saved partition bounds did not improve
`func_001527F8`. No decomp-permuter results adopted.

The `-dS` dump for `func_00100F48` places the swap in GCC's first
scheduling pass, before reload. Both instructions are ready in the same
cycle. GCC schedules the destination `%lo` add before the offset `ori`,
and the raw assembly preserves that order. Wider integer offset locals
and single-byte copy variants gave worse matches. In the battle-sync
test `func_00103888`, capturing the pilot ID in a local or using a union
view for the event stores left the nine instruction differences intact.

## Fade track and heap initializer trial link

Linking `func_001379F8` and `func_0014A328` together as C changes 73 bytes
in the fade track's 22 differing instructions and 21 bytes in the heap
initializer's ten differing instructions. The rest of the ROM compares
byte for byte. Both drafts retain their assembly fallbacks.

For the fade track, computing the backward-loop condition before saving
the initial frame and spelling out the signed division correction did
not improve the match. For the heap initializer, the tested union views
for the size and link stores and the chained header clears did not
improve the match. No decomp-permuter results adopted.

## Marker index lookup

In `hhObjectMotionMarkerIndexGet`, walk the track records with a pointer.
Test the first key against the cached clip end, then reload the key pointer
and clip end before advancing by marker pairs. The draft now compiles to
the original 79 instructions, down from 81. The matcher reports 29
differences, down from 49. Track and key pointer registers still differ.
The instruction interpreter agreed on 1,024 lookups, including empty
tracks, duplicate IDs and clip end boundaries. The draft remains guarded.

Swapping the forward-seek read and store order did not improve the note
handler `func_00124128`. No decomp-permuter results adopted.

## Sound command dispatcher (2026-12-14)

Matched all 411 instructions of `func_0010DEC0` in sound.c. Cases 12, 13
and 16 each collect the nested switch result in a local and copy it to
`ret` at the join. Keep case 17 writing directly to `ret`. The three
copies disappear in the final code but lengthen the live ranges in the
compiler's local allocation dump. This puts the jump table in s7 and
the ring limit in s8.

The GCC GCSE dump shows that the symbol spelling affects the order of
the hoisted expressions. Naming the write semaphore `sdcom_write_done`
at 0x287BE0 puts its address in s5 and the status buffer in s6. Keep
`sema_sdcom_write` as a macro so the assertion text stays intact.
A fresh full ROM comparison passed. No permuter results adopted.

## Character accessors and desire updates (2026-12-14)

Matched `func_00156ED8` and `func_00156FD8` for 612 bytes. The compiler
dump shows the argument copies in the expected order until the delay-slot
pass. The call after each conditional adjustment is `func_00152BC8`.
Compiling that getter earlier in the same file lets GCC put the first
argument in each branch slot. A diagnostic pure declaration had the same
effect, but the getter calls `func_001596F8`, which writes the character's
memory pointer and can report assertions. Keep the real definition.

The cpget translation unit now starts at 0x152BC8. Its seven character
accessors share the existing Chara layout. Copy the desire array using
its own size in `func_00152D08`. A union view changed the load order in
`func_00157140`. The old assembler needed alignment before `func_00155680`
to keep the lui at 0x1556B0. Both individual matches and the full ROM
comparison passed. No permuter results adopted.

## Face plate animation (2026-12-14)

Matched all 431 instructions of `func_00163CE0` (1,724 bytes). EE GCC
gives the zoom height and alpha constants equal allocation priority.
A local register declaration binds the height to `$f3` on R5900, with an
ordinary float elsewhere. All arithmetic remains in C. The plain float
path also compiled with EE GCC using `-U__R5900__`.

Declare the shake table in the expression-specific block that reads it.
This places the assertion strings before the table at 0x209C40. All
assertions can now use the shared ASSERT macro. The full ROM matched.

In `func_00120E50`, the second scheduling pass moves the root load ahead
of the child copy. Separating those statements with a do-while moves the
load into the call delay slot. The assembly fallback stays in place.
No permuter results adopted.

## Light message handler (2026-12-14)

Matched the 114 instructions of hhfont `func_001176C0` (456 bytes).
For message 0x23, load the red and green pair as a signed short after the
unsigned halfword read. Keep the blue byte, divisor and red conversion in
a3, f3 and f0 on R5900. Removing any one of these local register bindings
changed the output. A shared inline normalization helper shortened the
handler by two instructions, so the motion track keeps its existing helper.

In the guarded note track `func_00124128`, reusing the cached frame in a3
in the forward loop left five differences. The cursor store used a1 and
the comparison and increment temporaries were swapped. The experiment
was left out of the source. No permuter results adopted.

## Object destruction and IP address editing (2026-12-14)

Matched func_00120E50 and func_001443C0, adding 1,164 bytes. The child
loop loads the root into a local, keeps the child as a register input
before advancing the sibling cursor, then calls the parent setter.
Both functions that report a broken link now share the text in C.

In the IP editor, select NULL or the formatted buffer address in a local.
A read/write register constraint keeps the select separate from the return
copy. The empty R5900 constraints in both functions emit no instructions.
The full ROM matched. No permuter results adopted.

## Host transfers (2026-12-14)

Matched func_00143210 and func_001432F8 (404 bytes together). Copy the
incoming length into the remaining byte count inside the connection test.
Wrapping just that copy in a do-while (0) moves it into the branch delay
slot without advancing the s0 save ahead of the host address calculation.
Both individual checks and the full ROM passed. No permuter results adopted.

## Material texture keys (2026-12-14)

Matched hhmodel `func_0011A968` (292 bytes). A backward goto avoids
strength reduction of the two indices. Keep the key and width together
at the seek exit using an empty R5900 constraint with the literal width
tied to the output. A second empty constraint keeps the negation before
the index clears. Both need volatile for this schedule. Constraining
just the width leaves one branch going through an extra key copy.
The function matcher and fresh full build passed. No permuter result used.

## Note and float position tracks (2026-12-14)

Matched hhobjmot `func_00124128` and `func_00125760` (1,080 bytes).
Both copy the current key inside the loop. Group the advance, cursor
store and forward pointer copy in a do-while-zero block. An empty
R5900 input constraint after the loop keeps the advance pointer live.
The note track caches the frame in a3. The float position track needs
the short temporary for the next key and the repeated frame expression.
Simplifying either difference failed the full build. Both function
checks and the fresh ROM comparison passed with the shared helper.
No permuter results adopted.

## Rotation key handler (2026-12-14)

Matched `func_001248F8` (808 bytes). Use different locals for the key
before seeking and the one read after updating spline points. In the
forward loop set moved immediately after computing the next pointer,
write the cursor and then read the following frame into a short.
The full build resolved the function matcher's one fuzzy field.
No permuter results adopted.

## IM message display (2026-12-14)

Matched im `func_00168CC8` (208 bytes). Bind the text handle to s2
and the first expansion buffer argument to a2 on R5900. This keeps
only the high half of the buffer address live across calls. Set the
default face slot after expansion. The second call uses the buffer
directly. Both match.py and the fresh ROM comparison passed.
No permuter results adopted.

## Character value adjustment (2026-12-14)

Matched cpget `func_00156AB8` (184 bytes). Keep the character ID in
the first argument register after the second test, restoring it in a
do-while-zero block if the adjustment call runs. This gives the original
delay slot and the alignment of the multiplication loop. Checked both
the individual function and the full ROM. No permuter results adopted.

The first batch of ten totals 4,140 bytes. In hhobject `func_00122088`,
writing the tail work pointer as an int, clearing the draw table first
and using a draw pointer in a2 for the sentinel stores reduced a trial
to two swapped low address additions. See build/m61/ob9 for the trial.
Keep the assembly fallback. No change to the other guarded drafts.

## Memory card information retry (2026-12-14)

Matched memcard `func_001410F0` (264 bytes). Keep the initial return
value in s1 and handle asynchronous mode first. Both assertions prepare
the strings before the line argument. Empty R5900 constraints keep the
operands live, separate the retry path and preserve the reload of the
second result after the print. The game returns the first result even
after a retry. The full build verified all twelve fuzzy relocations.
No permuter result adopted.

## Current motion note count (2026-12-14)

Matched hhobject `hhObjectNoteCurrentCountGet` (352 bytes). Use a
separate key pointer for each read across the frame calls. Test the
track count through self->motion, keep the original motion for the
first key and read the motion again after the call. Bind the frame to
s0 on R5900. The function check and fresh full build passed.
No permuter results adopted.

## Word substitution table (2026-12-14)

Matched text `func_001474A8` (448 bytes). Compute the word offset in v1,
then keep separate string and length bases, lengths first. Take the
first length address before the replacement pointer store. The two
replacement offsets coincide on EE and use the respective element
sizes in portable builds. The ROM comparison passed with all eight
fuzzy relocations resolved. No permuter result adopted.

## Text event callbacks (2026-12-14)

Matched `func_001477F8` (360 bytes). Use the same entry pointer for the
outer lookup, each duplicate test and the callback fields. Compare
offsets through e[k] and the inner entry. A do-while loop and a separate
copy of the table slot held across callbacks restore the loop alignment.
The R5900 constraint keeps the initial pointer distinct. The function
and full ROM comparisons passed. No new permuter result adopted.

## Heap block allocation (2026-12-14)

Matched malloc func_0014A420 (268 bytes). Keep the incoming request in t1,
copy to t2 after saving the return address and use v1 for the remainder.
Read the first frame in each arm through an unsigned pointer. This frees
the whole-block load to fill the bnel delay slot. Preserve the separate
volatile read for the allocated block on the split path. Removing volatile
from the global declaration changes allocation throughout the loop.

## Save slot picker (2026-12-14)

Matched saveload func_0017E680 (716 bytes). Select the load cursor first,
hold the cursor in v0 and constrain the port immediately before comparing
it. This prevents the port spill without moving the poll. Restore top
before row and write the saved row last.

## Sprite scale samples (2026-12-14)

Matched unk_203548 func_0013E3A0 and func_0013E8D0 (1,672 bytes).
Use a three-axis inline called by the uniform scale helper. Checking each
axis against 1.0f gives the bc1f/bc1t pair after inlining. Save the dirty
flags in a local and clear bit 21 there before testing the axes, then OR
the shifted result into the masked word. The batch checker lists the three
inlined helpers as ERROR because they have no standalone symbols. All six
game functions in the file match and the fresh ROM comparison passes.

## Camera debug rectangle (2026-12-14)

Matched hhcamera func_00113200 (584 bytes). Apply the three-axis scale
helper from the sprite samples, writing scale in x, y, z order here.
An integer position inline calls the two float setters. This reproduces
both position conversions and the repeated transform flag updates.

## Archive filename lookup (2026-12-14)

Matched hhfile func_001151E0 (396 bytes). Skip null archives immediately.
Constrain the masked ID before the loop and the archive cursor before
reloading the selected archive. Walk the offset field of each debug hash
entry with a separate loop counter. The EE-only constraints emit no
instructions. No decomp-permuter results adopted in these two batches.

This completes two batches of ten since the light message handler, adding
4,140 and 5,060 bytes respectively. Forty game functions remain.

## Fade track playback (2026-12-15)

Matched hhfade func_001379F8 (368 bytes). The backward loop reloads the
motion and key, divides the returned frame by 65536, then reads the whole
frame before the next key time. Constrain that whole frame and keep the
cursor live before storing the new start. Give the forward loop its own
cursor and integer stride. The EE adds the stride before the key address.

## Pool chunk search (2026-12-15)

Matched hhMemPoolAlloc (396 bytes). Test the first chunk before the
do-while search and constrain blk at the entry to that search. This keeps
GCC from folding the two tests into one. The default HHMM_ASSERT macro
also matches, including all the assertion strings.

## Motion marker lookup (2026-12-15)

Matched hhObjectMotionMarkerIndexGet (316 bytes). Use an explicit offset
cursor, keep separate track cursors for testing and walking the marker
keys and copy the count into the loop limit. Assign HHMOT_TRACK_MARKER
before taking the offset pointer to preserve the three setup instructions.

## Debug pad controller phases (2026-12-15)

Matched debug func_00105930 (760 bytes). Cases 2, 3/5 and 6/0x100/0x300
each go to phase 99, as does the default. Keeping those three groups
distinct gives GCC the original switch tree. Keep state in s1 and use
different locals for the mode ID, actuator alignment index and pad read.

## Debug map model points (2026-12-15)

Matched func_001018C8 in unk_1f6ac0. Compute the x address before
constraining the byte offset with the y and z bases. Initializing the
index before those bases matches the matrix setup.

The split assembly and the compiled function both span 0x1018C8 through
0x101AC7 (512 bytes). All 128 instructions match after relocation.
The all-assembly scan includes func_00101AC8, the already matched 96-byte
main task, in this entry. match.py consequently reports 24 missing words
starting at 0x101AC8 and progress.py credits 608 bytes. The fresh ROM
comparison passes. Count 512 newly matched bytes in the batch.

## Draw chain depth sort (2026-12-15)

Matched hhobject func_0011F858 (656 bytes). Take the sort entry pointer
once and increment n in each path. The inline for the left entry keeps
the scratchpad base separate in the inner comparison. Save the new head
only when another priority exists and reload it after relinking.

## Pad stick calculation (2026-12-15)

Matched hhobjmot func_00129ED0 (404 bytes). Initialize the byte offset,
the countdown and then the first current-state address outside the loop.
Use the offset as the left operand on EE. Both sticks still read axis[0],
as they do in the original.

## Text formatter (2026-12-15)

The 984-byte func_00132330 matches with hhtext starting at 0x131018.
Defining the string writer in the same file changes delay slot scheduling.
Inline the byte writer for control codes and plain text. Keep the width
loads word-sized and take the promoted character argument into an int.

## Memory card flag accumulation (2026-12-15)

The 608-byte func_00100F48 matches. Give the byte index its own a3
register and keep the offset of DbgGameData.flag live with an empty
constraint inside the loop. GCC hoists the offset and schedules its ori
before the destination addiu at 0x1010D8. A constraint before the loop
changed strength reduction. The fresh build also checks all 12 relocations.

## Object ordering table initialization (2026-12-15)

Matched func_00122088 (572 bytes). Clear draw before update, then
assign the sentinel table pointers in that same order. Keeping update[0]
live through the subsequent clear loop with a memory input selects the
original high address registers without swapping the low additions. Take
the created object into a local with a register constraint before storing
it. HH_INIT_PTR uses word stores on EE and typed pointers elsewhere.

This batch from 2589749 adds ten matches and 5,576 bytes of new C.
The progress scan adds 5,672 bytes including the 96 bytes of the already
matched task after func_001018C8. No permuter results adopted.

## Memory key sort (2026-12-15)

The 660-byte func_001527F8 matches. Pop the lower bound first and use
pivot for the insertion key as well as the partition pivot. The exchange
temporary stays separate. These two changes reproduce all the registers
without any register bindings. The fresh ROM comparison passed.

## CD request dispatch (2026-12-15)

Matched the 624-byte func_00107A30. Use separate read calls for whole
sectors and the scratch buffer, separate request pointers for copying,
advancing and finishing a request, and v1 for the scratch path on EE.
GCC merges the two calls while keeping separate argument setup.

The switch raises the alignment of the entire read-only section to 16.
The preceding data starts at 0x1FC7A8. Splitting cdqueue at 0x107A30
with the table at 0x1FCC50 keeps both in place. This is a build boundary
inferred from alignment. The full byte comparison passed.

## Battle synchronization test (2026-12-15)

Matched func_00103888 (1,120 bytes). The two saved character IDs are
volatile locals. Capture the pilot in v0 and the event type in a1 after
closing the menu. Keep the type live through the time lookup and the
event ID through its store. The pilot store now fills the delay slot of
func_00101B80. The fresh ROM build verified all 24 fuzzy relocations.

## Font glyph expansion (2026-12-15)

Matched func_00116180 (724 bytes). When the second source bit is clear,
narrow the low nibble result to an unsigned byte. The explicit two-arm
assignment produces the xori before the conditional move. Keep the pixel
pair in a0 and the row dimensions in a3. Reload width from info and
height from its copy before advancing the row. The EE constraint keeps
the width read separate from the pixel loop test. All 181 instructions
and the full ROM match.

## AT adjustment event kind (2026-12-15)

- Matched kanoh `func_00104EB8` (196 bytes). Keep the comparison and
  difference live together, then the decrease constant and the difference.
  Two empty EE compiler constraints give the original schedule without
  pinning registers. Keep the event kind parameter as an unsigned byte.

## Heap initializer store schedule (2026-12-15)

Matched malloc `func_0014A328` (244 bytes) with plain field stores. Write
every dummy header in one order (size, req, frame, next, ra, name), set
`my.last` after the final header, and declare `MemHeap.small` and `.last`
as `void *`. The union and cast views from earlier drafts are gone.

How the schedule works (from `-dS -dR -fsched-verbose=4/9` dumps):
- sched1 treats the whole function as one region. Because `p` is reused,
  stores at the same offset in later headers become output dependents.
  The head stores' alias sets decide which fields get extra dependents.
  Ties go to the store with more dependents, then the earlier one.
- After 32 pending memory references, sched1 flushes at the next store,
  and that store becomes a full barrier. This happens at the last header's
  second store, so its first two stores and every earlier tie depend on
  which field comes first in that header (size first in the original).
- sched2 runs per block. The frame counter load has alias set 0 there, and
  in each header it waits for the stores scheduled before it.
- Single-header orders and per-store casts plateaued at eight differences.
  The match required the struct type change and a frozen last-header order.

Search tools for this kind of problem (store order × access form, with
annealing and exhaustive per-header passes) were scratch scripts; the
approach is worth repeating for other store-schedule guards. No permuter
results adopted. The full ROM comparison passed.

## Memory desire feed (2026-12-15)

Matched cpget `func_001560F8` (520 bytes), which feeds recent memories
into a character's desires. Four changes took it from 95 differences to 0:
- `who` is `unsigned int`. Then the second loop tests `who & (1 << id[i])`
  with `sllv`/`and` at the top of the loop, as the original does. The signed
  form folds to `srav`/`andi`.
- The second loop counts with its own variable (`nid`). This sets the
  `beql` operand order and the count register.
- The first loop computes `m = &c->mem[i]` from the index and reads
  `m->kind` into a local at the top. A pointer advanced in the `for` header
  schedules the global table addresses after the first load instead.
- The original's `mult`, `movn` and `xori` come from a second test of the
  same bits inside the outer test. cse1 folds `if (bits)` inside
  `if (bits)`. Tests in other forms (`(unsigned)bits > 0`, `bits != 0`, a
  flag set before the test) fold too, or are scheduled differently. Testing
  `hit = -bits` inside the outer test survives cse, and ifcvt turns it into
  the original's `movn` (`ce` runs after combine). Look for this wherever
  the original has a `movn` guarded by a value already known to be nonzero.

The full build then changed a `lui` into `lh` in `func_001583F8` (the
old-as bug). `__asm__(".align 3");` before that function fixes it. No
permuter results adopted. The full ROM comparison passed.

## Heap create store order (2026-12-16)

Matched hhmem `func_00119080` (316 bytes), which builds a heap's sentinel
blocks, with plain field stores and the default struct types. Only the
order of the 26 stores was wrong. ub's header and `heap->used` come first,
`fb->prev = heap->head` sits late between the used-next header and next
stores, and `used->next->high` comes before `used->next->adi`. The six
`heap->used->next` stores are spelled through the heap. Each reload of
`heap->head`, `heap->tail` or `heap->used` follows from which stores come
before it.

Search: a hill climb over store order, statement spelling and field
types reached 4 differences. It sampled 84 neighbours a step. Testing
every move and swap of one store found 2, and every placement of the last
two stores found the match. The field type options did not change the
counts near the end, so the struct stays as it was. No permuter results
adopted. The full ROM comparison passed.

## Heap block allocation match (2026-12-16)

Matched hhmem `hh_mem_alloc` (1080 bytes). hhmem.c is now all C, so its
assert macros use `__FILE__` and the file's rodata comes from C. The
symbol references and `INCLUDE_RODATA` block are gone. What fixed it,
from 41 differences:
- Low-end path: `mb = (HHMemBlock *)minad;` at the top of the path as
  well as after it. cse makes a copy the canonical register only when it
  lives longer than the original. `mb` is used to the end of the function,
  so the first extended block (size read, cut address, the peeled first
  free-list test and the call argument) uses the copy in a0. The loop body
  and the join use `minad` in s5, as in the original. Copies into a local
  that dies earlier (`blk = minad`, with or without `do { } while (0)`)
  are always merged.
- The remainder is one statement, `rest = minad->size - sz;`. Two
  statements give it a2 instead of v0.
- The used-list insertion is `q = heap->used; while (q->next < mb) q =
  q->next; mb->next = q->next;`. This gives the original's three-register
  rotation and `bne`.
- `ret = mb + 1;` comes after the header stores. Otherwise sched1 moves
  `mb->heap` ahead of `q->next = mb`.

The variant runner's source mirror went stale after an `apply` (a sweep
ran on the previous source). Re-mirror (`tools/sjis_src.py`) after every
source change before sweeping again. No permuter results adopted. The full
ROM comparison passed.

## MotionLink play track seek (2026-12-16, guarded)

hhtask `func_001354C0` went from 117 to 46 differences and stays guarded.
The original's forward seek compares a frame read once before the loop
and reloads only `clip->end` on each pass. Read the frame into `f` with
the same spelling as the back test (`m->frame.part.whole`). Then advance
with `t = s + 4; nx = t[4]; next = nx; s = t; *keyp = t;`, test
`f >= next`, and the original's size follows. What remains: the back
test's load order (key frame before motion frame, copies in the delay
slot), the key register (a2 vs v1) and the dispatch loop's `i + key` sum.
hhfont `func_00116068` was tried with `register ... __asm__("$4")` for
`info`. Its compare lands in a2 as in the original (10 differences), but
loop.c then stops strength-reducing the key compare. Not adopted.

## Glyph index lookup match (2026-12-16)

Matched hhfont `func_00116068` (280 bytes), the glyph index lookup. Two
changes fixed the last 15 register differences:
- The parameter becomes `void *font` and is reused for the info pointer
  (`font = ((HHFontSet *)font)->info;`). Its entry copy from a0 gives the
  pseudo an a0 preference, which a fresh `info` local never gets. The
  table base then stays in a0 (`addiu a0,a0,10`), and the count, index
  and compare registers fall into the original's t1, t0 and a2. A local
  register variable (`__asm__("$4")`) got the same registers but stopped
  loop.c from strength-reducing the compare.
- `map = font + 0xA` is assigned inside the loop. loop.c hoists it past
  the rotated entry test, so the `i = 0` fills the test's delay slot as in
  the original. Assigned before the loop, it lands in the delay slot.

No permuter results adopted. The full ROM comparison passed.

## MotionLink seek dispatch and particle mesh line (2026-12-16, guarded)

- hhtask `func_001354C0` 46 to 45: the switch reads `*(short *)(i + (int)*keyp
  + 2)`. With integer arithmetic the C front end keeps `i` first in the sum, as
  the original does (`addu v0,s2,a2`). The pointer form `(char *)*keyp + i`
  puts the pointer first. The loop's end test does not follow.
- A second family scores 49 (scratch copy only): back loop `*keyp = p` inside
  the loop with `key = q` after it, forward body `nx = s[8]; t = s + 4; ...`,
  every seek read spelled `((short *)&m->frame)[1]` except `f`, and `p` reused
  as the dispatch key (`memcpy(&id, i + (char *)p + 4, 4)` and the end test
  `(p = key)`, a permuter find). Its block shape is the original's, including
  the back loop's frame copy. Only `key = q` keeps that copy (`key = p` or
  `*keyp` loses it). Its registers are worse: the seek key is in v1 and the
  dispatch key in a3, where the original uses a2 and a1. Reusing the key as
  the parameter, or `register ... __asm__("$6")`, makes it worse (91-121).
- hhpartic `func_00139280` 250 to 249: the size assert's `#line` is 300, not
  301. The 0.05 literal is now written `0.049999998f` (same float).
- saveload `func_0017D388`: the original addresses `file` and the CA30 path's
  `exist` from D_0031E7E0 plus the shared `k * 100 + 0x4C0`, with the remainder
  as a displacement (-0x1C, -0x14). This would fit a field remainder of 0.
  An `int w[25]` view of the slot made D_0031E7E0 a hoisted register, which
  the original never has (134-143). Plain or `info`-relative spellings are
  worse too (114-131).

## Save writer and EE startup (2026-12-16)

The game tracker reached 3756/3771 functions and 527748/556108 bytes.
The two new C matches are saveload `func_0017EA40` and `func_0017EF98`
(696 bytes total). Both had zero differences with NON_MATCHING. In the
default build GCC also needs to see the directory scanner definition
to emit bltz at 0x17EB94. Keep the original scanner and its literals in
the #else branch. The assembler skips the compiler's draft output with
`.if 0` through `.endif`. Once the scan matches, remove both assembler
directives and the fallback together. The scanner still has 72 differences.
The filename now comes from the writer's first assertion.

The three other entries are handwritten EE startup code (464 bytes).
`src/crt0.c` initializes registers, clears BSS, sets up the stack and heap,
calls the runtime and main, and supplies the exit stubs. The zero-status
stub expressed as a C tail call acquired an extra stack frame. The tracker
counts the three source assembly routines like the particle context switch.
The remaining `func_00100000` label is the address of eight padding bytes.
The scan counts the first word as a function. Keep this as data.

After regenerating the split, old as corrupted the high relocations for
D_001DA5C8 at 0x157EB4 and 0x1596C8. Two alignment directives before
func_00157EA8, removal of the one before func_001583F8 and an alignment
before func_001596C8 restored the full ROM comparison.

The guarded MotionLink handler `func_001354C0` went from 45 differences
to 32 in a local variant search. The back cursor and the forward frame
can share a0 because their lifetimes are disjoint. The back loop writes
through keyp and the forward loop writes through the cursor union. Adding
the byte index as an integer in the final frame test fixes the operand
order. From the lookup at 0x13559C through the return all instructions
match. The forward loop still reloads the frame and clip, and the first
dispatch setup differs. No decomp-permuter results adopted.

## Save directory scan allocation (2026-12-16, guarded)

saveload `func_0017D388` now has 195 of the original 197 instructions and
differs only in the success block (match.py 72 to 63 raw differences, 50 to
33 aligned). The draft is plain `D_0031E7C0` code: `list[i].name`, `dir` and
`slot[k]`, with no `SaveNameView`. gcc's cse turns those constants into
offsets from one `D_0031E7C0 + 32` (0x31E7E0) register, which gives the
original's `+1120`, `+672`, `-20` and `-28` displacements.

What decides the rest is global allocation. Pseudos are allocated in
priority order, floor_log2(refs) * refs / live length (the `-dl` dump prints
both). Each takes the first free saved register. The original needs this order:
- the `exist` base (`&D_0031E7C0 + 12`) to s6
- the name pointer (a giv) to s7
- the `press` base (`+8`) to s8
- the `0x31E7E0` base spilled, so reload rematerializes it with `lui`/`addiu`
  at each use.

- The `exist` base needs a fourth use. That comes from testing the size and
  the magic in two `if` statements, each with its own copy of the broken-slot
  stores, as the sibling loader `func_0017E950` does. A duplicate -6 block
  (`if (i) {...} else {...}` with equal arms, a permuter find) has the same
  effect.
- In every variant tried, the `0x31E7E0` base's live length was twice the
  `press` base's plus 12. With ten references it beats the `press` base by
  0.1471 to 0.1458. Assigning `size = sizeof(SaveInfo)` at the top of the
  loop body (an invariant that loop.c hoists ahead of the `press` base) adds
  two to its live length. With `D_0031E7C0.slot[k].file = i` (natural
  spelling), every saved register and the whole success block then match the
  original.
- Left in that variant: the third broken-slot block does not cross-jump.
  gcc 2.96 reload hands out reload registers round-robin. That block gets
  a3/v0 for the 4 and 2 where the other gets a0/a2. The size reload before
  it already lands in a3 where the original has v1. The permuter merges the
  blocks only by deleting `cnt[1]++` (moving it after a `continue`).
- The committed draft keeps `size` at function scope (the 68 goes to v1, so
  the error branch is `bltz` as in the original). It stores `file` as
  `(&D_0031E7C0.slot[k])->file`, which uses `info + 68`. That drops the
  `0x31E7E0` base's success use and gives the original allocation everywhere
  else.

Tools for this kind of problem were kept in scratch only. They were a
priority table from the `-dl`/`-dg` dumps and a sweep that reports each
variant's s6/s7/s8 owners. No decomp-permuter results adopted. The `if (i)`
duplicate is recorded above as a lead only.

## Desire update and save directory scan (2026-12-16)

Game progress is 3758/3771 functions (99.66%) and 529788/556108 bytes
(95.27%). The two matches add 2,040 bytes of C.

- In cpget `func_00155C10`, initialize the negative sum, read the clock and
  memory count, then initialize the negative count and the positive sum and
  count before the score accumulators. This gives the original 256-byte
  frame. Read the rank before incrementing the score count and divide the
  score by the count times ten before the square root. Move the existing
  alignment directive from before `func_001586C8` to before `func_001586B0`.
  Otherwise old as encodes the lui at 0x1586B4 as lb.
- In saveload `func_0017D388`, use separate integers for the directory total
  and the valid save count. Initialize the record size inside the loop and
  use it for the read and the length check. Keep the name in a local for both
  paths. The compiler now shares the broken-slot stores and emits the original
  success block. The scanner emits the format strings, and the later calls
  reuse the same literals. The assembly suppression around the C body is gone.
- The guarded MotionLink handler `func_001354C0` uses an eight-byte key with
  a halfword frame, a halfword command and four unaligned ID bytes. The
  register pins are gone. The draft has 129 instructions with 29 differences
  in the seek and transition to dispatch. Both particle builders still differ
  in loop hoisting and scheduling. Keep all three assembly fallbacks.

No decomp-permuter results were adopted. See [the separate review of older
matches](MATCH_AUDIT.md) for the existing EE compiler workarounds.

## Audited game code cleanup

Removed the 62 EE compiler workarounds and seven C constructs listed in
[MATCH_AUDIT.md](MATCH_AUDIT.md). Four of the 35 functions still match.
Removing the register pins was enough for debug `func_00105930` and text
`func_001474A8`. In hhobject, `func_00120E50` saves the next sibling before
reparenting and `hhObjectGroupMasterSet` uses a separate traversal cursor.

The other 31 functions use their original assembly by default and retain
editable C under `NON_MATCHING`. Game progress fell from 3758 to 3727/3771
functions (98.83%) and from 529788 to 513728/556108 bytes (92.38%).

- The hhmem and hhobject assembly references C strings at `D_001FFA38`,
  `D_00200900` and `D_00200918` through config/undefined_syms.txt. The
  faceplt fallback supplies the filename, shake table and four jump tables.
  The sequence formatter in unk_212260 shares `D_00212340`.
- With these fallbacks, the old assembler needs file-scope alignment before
  cpget `func_00158E40`. The alignment before `hhObjectUserParamFuncSet`
  is no longer needed.
- Checked all 35 C functions with the matcher and all 31 drafts with the call
  audit. In `func_001214E0`, GCC emits the final refresh as a tail jump to
  0x129A68. The audit counts only calls and reports it missing. The default
  ROM compared byte-for-byte after a fresh split. Drafts were compile-checked
  without runtime testing. No new decomp-permuter results were adopted.

## Ten clean game matches

Game progress is 3737/3771 functions (99.10%) and 518028/556108 bytes
(93.15%). These ten functions recovered 4300 bytes after the audit.

- In cdqueue `func_00107A30`, keep one request pointer for all three parts
  of the transfer. In malloc `func_0014A420`, save the requested size and
  round the working size in place. The frame counter uses the same ordinary
  unsigned declaration as gmmain.
- In hhmem `func_00118D90`, the owner slot can hold an integer or a pointer.
  Write an address-sized word. In `hhMemPoolAlloc`, read the first chunk in
  each path. The C assertion now owns the reference to D_001FFA38.
- In hhobject `func_0011F858`, reuse the index in the priority walk and
  reload the head after relinking. In `hhObjectNoteCurrentCountGet`, use
  separate outputs for the current and next frame.
- In text `func_001477F8`, index the table directly. In unk_211668
  `func_00185038`, test the wait flag at the bottom of the loop. In
  unk_212260 `func_00189310`, clear and update through the count pointer.
- In kanoh `func_00104EB8`, keep the original AT for the event direction
  and use the absolute difference for both the stop test and the power.

Verified by a full ROM comparison. No decomp-permuter results adopted.

## Memory card flag loop

The debug save test in unk_1f6410 `func_00100F48` matches in C. Reuse
the run pass index for the flag loop. Read the serialized bytes using
the offset of `save->flag` from the start of the data, and add them to
the typed destination field. GCC hoists the offset out of the loop.
The first pass still advances four words between runs.

The full ROM comparison resolved all 12 fuzzy fields. Game progress is
3738/3771 functions (99.12%) and 518636/556108 bytes (93.26%). No
decomp-permuter results adopted.

## Event script filename switch

The event loader in evseq `func_00170390` matches again. Keep the invalid
event case last and return through `evseq_load_failed` for every failure.
This lets the compiler share the formatter call at the end of case 9.
The local macro lists each type and prefix once. The previous self-assignment
is gone. The full ROM comparison verified the jump table, strings and all
53 relocation fields reported by the matcher.

Game progress is 3739/3771 functions (99.15%) and 519364/556108 bytes
(93.39%). No decomp-permuter results adopted.

## Particle packet writers

Both hhpartic packet builders now match in C. The quad builder
`func_00139280` sets up the microprogram chain address at the start of
each buffer. The line builder `hh_particle_line_packet_create` sets it
when writing the link. Both use a packet word union for command bits
and EE addresses, and record each vertex with the same trail index helper.
The inline writers change which constants GCC hoists from the nested
loops. Neither function uses assembly barriers.

The quad builder emits the shared assertion strings. D_00202CF0 names
the file string for assembly references. The full ROM comparison checks
the string placement and the two microprogram addresses.

Game progress is 3741/3771 functions (99.20%) and 521496/556108 bytes
(93.78%). No decomp-permuter results adopted.

## Object pool sentinels

The object initializer `func_00122088` matches. The tail work slot uses
a pointer-sized address type following the heap compaction code. The free
list starts at object 2 after the two sentinels. Copying that pointer in
the inline free list helper preserves the order of the priority table
addresses. The full ROM comparison checked all four fuzzy relocations.

Game progress is 3742/3771 functions (99.23%) and 522068/556108 bytes
(93.88%). No decomp-permuter results adopted.

## Second desire adjustment flag

The cpget function `func_00156AB8` matches with a boolean local for
the second flag test. Set `adjust = func_001677A8(cid) != 0` before the
branch. GCC then prepares the character ID for the item count call
in the original delay slot. The matcher verified all 46 instructions.

Game progress is 3743/3771 functions (99.26%) and 522252/556108 bytes
(93.91%). No decomp-permuter results adopted.

## Glyph drawing and IP editing

In hhfont `func_00116180`, copy the font parameter pointer into the
typed glyph view before drawing and after each output byte. Each byte
combines two four-bit pixels. An unsigned byte accumulator lets the
second bit set the high nibble directly.

In unk_2043c0 `func_001443C0`, the padded IP address occupies 18 bytes
including the terminator. The result union provides both a pointer to
the whole field for formatting and a string pointer for the caller.
Cancellation still formats the field before returning NULL.

Game progress is 3745/3771 functions (99.31%) and 523720/556108 bytes
(94.18%). No decomp-permuter results adopted.

## Note track cursor advance

The note handler `func_00124128` matches all 92 instructions. In the
shared seek, read the following frame before advancing the scan and
saved cursor together with `HH_ADVANCE_KEY`. Assign the active key after
the loop. The float position handler has the original 178 instructions
with 15 differences and stays guarded.

Game progress is 3746/3771 functions (99.34%) and 524088/556108 bytes
(94.24%). No decomp-permuter results adopted.

## Backward material texture walk

The model texture handler `func_0011A968` matches all 73 instructions.
Set the two-short stride before the seek and initialize the index after
it. Use the same key width constant for the seek. Decrement the index
once per change and use the product of the index and stride for both
the payload and the frame comparison. GCC emits the negation and the
two running offsets from this single index.

Game progress is 3747/3771 functions (99.36%) and 524380/556108 bytes
(94.29%). No decomp-permuter results adopted.

## Marker key scan and nine game matches

In `hhObjectMotionMarkerIndexGet`, declare the clip offset index before
the motion pointer. Keep the runtime slot cursor for the initial frame
test and read the indexed track for the marker scan. Advance the slot
before incrementing the track index. The original reloads the clip end
and the key pointer when entering the scan. The matcher found no
instruction differences and eight fuzzy relocation fields. The full
build and direct ROM comparison verified those fields.

Since `1ae939a`, nine game functions moved from guarded drafts to the
default C build, adding 5,332 matched bytes. Game progress is 3748/3771
functions (99.39%) and 524696/556108 bytes (94.35%). There are 23 game
functions left. No decomp-permuter results adopted.

## Fade curve keys and cursor movement (guarded)

The F track in hhfade `func_001379F8` uses a ten-byte key with five
signed halfwords. Advance the byte cursor by the size of the key and
restart the curve at each crossing. The forward loop stops before the
clip end marker. The parameter setters read the saved cursor again
after each call.

The draft grew from 78 to the original 92 instructions. The matcher
reports 43 differences, down from 86. At 0x137A18 the original loads
the key before the motion pointer. It keeps a separate scan pointer
in a0 and stores the start frame in the backward branch delay slot.
The C version stores it before reading the key frame.

A temporary instruction interpreter compared the two disassemblies
on 3,216 cases with stubbed calls. Cursor positions, start frames and
setter arguments agreed for forward and backward seeks, repeated
frames and clip end markers. The assembly fallback remains active.

Game progress stays at 3748/3771 functions and 524696/556108 bytes.
No decomp-permuter results adopted.

## Guarded save picker and relationship calculation (2026-12-17)

In saveload `func_0017E680`, read the trigger buttons once per poll,
keep the selected slot across the dialog, and handle cancel after
the loop. The port now stays in a register. The draft has the original
179 instructions, down from 182, with 48 differences down from 172.
The original keeps the high half of the pad address in s8 and the
port in s7. It also forms the address of the press field separately.

In cpget `func_00154850`, use a character bit and a pointer to the
count record in each of the three passes. REL_ACCUMULATE shares the
rule among the three fields. The draft went from 392 instructions to
345 (original 342) and from 388 differences to 284. The original
shares a byte offset between the first count and relation accesses.

A temporary instruction interpreter compared the disassemblies with
stubbed calls. The save picker agreed on calls, cursor writes and
return values in 11,520 cases. The relationship routine agreed on
calls and all 51 output values in 270 seeded cases with zero to
eight memories. Both functions retain their assembly fallbacks.
A fresh tools/ok.sh passed. Game progress remains 3748/3771 functions
and 524696/556108 bytes. No decomp-permuter results adopted.

## Light handler, BGM fade and battle sync test (2026-12-17)

Matched three game functions. Game progress is 3751/3771 functions (99.47%)
and 526440/556108 bytes (94.67%).

- hhfont `func_001176C0` (light message handler). In the colour case
  (0x23), keep the message pointer in `c`, then reuse `data` for the
  converted vector (`data = col.v`) before the colour call and
  `hhLightColorSet(self, data)`. Reusing the parameter variable changes the
  float register choice. This comes from a decomp-permuter result.
- soundbgm `func_00110B90` (BGM fade step). Give each fade direction its own
  arrival block (`*volume = target; *status = BGM_PLAY;`). gcc cross-jumps
  the two blocks after register allocation. The extra references
  beforehand change allocation priority, so the shared-block form allocates
  differently.
- unk_1f6ea0 `func_00103888` (battle sync test). The save slot and character
  id are plain `int`s (not `volatile`). The time-of-day store follows the
  event type. The partner constant comes from `int partner = 6;`.
  A decomp-permuter result first found this with a `char` temporary. `int`,
  `short` and `unsigned char` match the same way. A sweep of all 720 orders
  of the six event stores, without the partner local, stayed at 8 differences.

Guarded drafts and leads:

- hhobject `func_001214E0` (parent set) is down from 44 to 5 differences.
  The body sits inside `if (self != parent && self->parent != parent)`
  rather than after an early `return`. This stops gcc from tail-calling the
  draw-layer refresh. The NULL-parent arm (`self->sibling = NULL`) exists in
  the original at 0x121688. Only the old parent's register differs: a0 in
  the original, v1 here. In the global allocator dump, pseudo 128 conflicts
  only with v0, and no allocno prefers v1. The original must have a
  conflict or preference on v1 that our RTL lacks. A local, a nested `if`,
  reordered tests, a goto loop, a helper inline and four unlink spellings
  all stayed at 5. The permuter's best (score 25) reads `self->child`
  instead of the parent's child, which changes behavior, so it was rejected.
- hhobjmot `func_00125760`: the original copies the active key inside the
  forward loop, in the exit branch's delay slot. A seek inline that
  assigns `key = advanced` in the loop gives that shape, but it leaves 16
  register differences, against 15 for the current draft. The frame, the
  forward pointer and the clip are permuted over v1/a0/a1. Not committed.
- hhtask `func_001354C0`: the original's a2 tracks the value of `*keyp`.
  It is loaded at entry and copied after each cursor store, and the
  dispatch loop reloads it. The hhobjmot seek inline (stride 4, typed or
  `short *`) and a typed copy of it both give 125 of the original's 129
  instructions. Starting the dispatch from `*keyp` gives 32 differences,
  worse than the current 29.
- im `func_00168CC8`: the original keeps only `%hi(D_0031C428)` in s0 and
  rebuilds the low half for each call. Ours keeps the full address. RTL
  dumps show gcse PRE merging the two `high`s (1 substitution). cse2 then
  merges the two `lo_sum`s, because `-fcse-skip-blocks` follows the skipped
  `if (person == im->face.chara)` block into the last call. An if/else for
  `who`, an early `return`, a `do { } while (0)` around the first call and
  using `D_0031C428` directly did not separate them.
- faceplt `func_00163CE0`: in local allocation, the 146.0 and 255.0
  constants tie on priority (2 refs and the same live length). Making 255
  born first (a `full` local) still gives it f3, so birth order is not what
  decides. Operand order, a separate `1.0f - t` and nine statement orders
  all kept 4 or more differences.
- memcard `func_001410F0`: after the retry message the original loads
  both results (`lw v1,4(sp)` is dead). Neither a volatile `result2` nor an
  if-block form explains it.
- hhfile `func_001151E0`: indexing `D_0032F958[i]` directly instead of
  walking a pointer gives 53 differences, down from 60, but grows the
  function by two instructions. Not committed.

No other decomp-permuter results adopted.

## Save slot picker and allocator priorities (2026-12-17)

Matched saveload `func_0017E680` (the save slot picker). Game progress is
3752/3771 functions (99.50%) and 527156/556108 bytes (94.79%).

- Read the pad trigger directly (`PAD_TRG`). The original keeps only its
  loop-hoisted `%hi` in s8.
- In the slot test, take `SaveWork *w = &D_0031E7C0;` and
  `int *press = &w->slot[k].press;` in the block. gcc then addresses
  `saving` (+2276) and `press` (+1224) from the base register.
- Restore each list's cursor in its own arm (`D_0031F140` when loading,
  `D_0031F150` when saving). The arms really differ. gcc cross-jumps their
  identical tails after register allocation, which leaves the original's
  "pick an address, then shared tail" code. Before allocation the port has
  two compare references.
- Declare `int top = 0, otop = 0, row = 0, orow = 0;`. The order decides
  which of row and orow gets s5.

How this was found: the local-alloc dump (`-dl`, `*.lreg`) prints
"Register N used R times across L insns" for each pseudo. Global allocation
takes pseudos by floor_log2(R) * R / L, and R counts in-loop references more
heavily. With one compare, the port (3 refs over 133 insns) lost to the
work base's shared `%hi` (5 over 242) and the pad `%hi` (4 over 192). With
4 refs the port wins s7, the pad `%hi` gets s8, and the base `%hi` gets no
register. Its REG_EQUIV lets reload rebuild `lui` at each use, as in the
original. A decomp-permuter run found the same effect with duplicated equal
arms (rejected). The clean per-list form came from that diagnosis.

Leads from the same session:

- memcard `func_001410F0` matches exactly with
  `if (result2 >= 0) return result;` before the final `return result;`.
  The equal arms are cross-jumped after allocation, which leaves the dead
  `lw v1,4(sp)`. The extra blocks also keep sched1 from hoisting the call
  arguments. Equal-arm code is not allowed, so it stays guarded. Dead
  stores on one arm (`cmd = 0`, `ret = result2`) do not reproduce it.
- im `func_00168CC8` compiles to the original's structure with
  `-fno-cse-skip-blocks`. The `%hi` stays in s0 and each call rebuilds its
  low half. The game was built with skip-blocks on: functions that match
  today in saveload, text, hhobject and cpget change under the flag. So the
  original source has a shape that cse's skip-blocks cannot follow from the
  first call into the last. Inside the `if`, a goto label, a one-case
  `switch`, a `while`/`break` and an inline helper all failed, because
  jump1 deletes the extra labels before cse.
- unk_1f6ac0 `func_001018C8`: the original indexes `p.v[i][0..2]` directly
  (not through `x`), with no strength reduction. sp+4 and sp+8 sit in s8
  and s7, and the format string address is rebuilt in the loop. The frame
  has an unused 64-byte slot after the matrix (0x150-0x190). Only an unused
  local reproduces it, so it stays guarded.
- hhobjmot `func_00125760`: the git draft's loop registers match. The
  original's sched2 puts the cursor store before the loop test, so reorg
  fills the exit branch's delay slot with the key copy from the exit block
  rather than the store. Five spellings of the store in the shared seek did
  not move it, and some broke `func_00124F50`.
- hhfile `func_001151E0`: the table pointer `pp` takes s0 in the original
  although it crosses no call and t4 is free. Reading the archive after
  the hash-size call gives 49 differences, but loses the original's
  reload of `*pp`.
- faceplt `func_00163CE0`: the 146 and 255 constants tie (2 refs, live
  length 10). A `float height = 146.0f;` initializer, dropping the
  variable, or a `full` local for 255 did not flip them.

## Memory card info retry (2026-12-17, withdrawn)

memcard `func_001410F0` was briefly matched under a documented exception
(a `result2 >= 0` test with equal arms after the retry message). The
exception was withdrawn the same day and the function is guarded again;
see “No exceptions; the remaining work needs new ideas” below.

## Leads from the second 2026-12-17 round (no new matches)

- hhobjmot `func_00125760`: in the original, the active key is copied
  inside the forward loop: `daddu t1,v1` sits in the first exit's delay
  slot, and the exit target has no copy. Two drafts come close, neither
  committed:
  - A seek of its own with `short *advanced = forward + stride;`,
    `*cur = advanced; forward = advanced; key = advanced;` gives the
    original's instruction order with permuted registers (16 differences).
    cse rewrites `key = advanced` to `key = forward`.
  - A function-scope `t` (`do { next = following; t = forward + stride; }
    while (0); forward = t; *cur = t;`, `key = t;` after the loop) gives the
    original's registers. The store then lands in the delay slot, and the
    copy lands at the exit (15).

  The first exit's delay slot needs a copy of the advanced pointer before
  the branch. func_00124128 shares the cached seek, so try changes in a
  separate inline.
- im `func_00168CC8`: with the two buffer uses written directly
  (`D_0031C420.buf` in both calls), `-fno-cse-skip-blocks` gives the
  original exactly. With the `dst` local it does not. In plain C,
  `who = person == im->face.chara ? im->face.slot : -1;` (or the if/else
  form), with no early `who = -1`, ends cse's block and reproduces the
  shared `lui s0` with a low half at each use. The `-1` then moves late,
  so the function is 47 instructions, not 52. The original sets `who = -1`
  before the first call and still has the block break. An early `-1` plus
  the if/else, a self-assigning else and an inline helper all fall back to
  the skip-blocks path.
- faceplt: `D_00209A88 = {128, 146}` has no users, but 2.96 does not fold
  `const` array reads (not even `static const`), so it is not where the
  zoom height's 146.0f comes from.
- hhtask `func_001354C0`: the permuter base built by
  `tools/permute_setup.py` compiles to 195 instructions (the file's own
  build gives 129), so its scores for this file mean nothing. Moving
  hhobjmot's cached seek into this function gives the original's forward
  loop, but loses the back loop's frame and key copies (125 instructions).
- hhfade `func_001379F8`: the original's back loop subtracts the stride
  from a copy of the reloaded key (`daddu a0,a3`). That is a gcse copy of
  `*cursor`. Ours instead partially eliminates the frame load (the `lhu`
  plus shifts), and `&(*cursor)[stride]` changes nothing.

## Leads from the third 2026-12-17 round (no new matches)

- faceplt `func_00163CE0` (4 differences): the `.17.sched` dump
  (`-dS -fsched-verbose=4`) shows the first scheduling pass putting the
  146.0f load (insn 606) ahead of the 255.0f load (insn 600). The 146 load
  has the higher priority because the `w = s * height` chain behind it is
  longer. Local allocation then gives f2 to 146; the original has 255 in f2.
  None of these moved it: 47 statement and expression variants, 16 type
  variants, the memset written as an inline wrapper, as `sizeof(PlateDraw)`,
  as `memset` or as `__builtin_memset`.
- hhobject `func_001214E0` (5): the old parent (pseudo 128, 7 refs over 8
  insns) is allocated first by priority and gets v1. The original puts it
  in another register. It conflicts only with 84, 85, 86 and v0, so it needs
  a v1 conflict or an a0 preference. Every `op` local spelling tried gives
  the same allocation.
- hhtask `func_001354C0`: on the cached-seek base (124 instructions) the
  permuter scored 540 to 460 in 45 minutes. Its gains were only
  `do { } while (0)` wrappers and dead stores, which were rejected. Testing
  `dispatch[i].frame == key->frame` gives the original's seek shape (key in
  its own register with all copies), but key then crosses the calls, and
  the test is not equivalent (130 instructions, 40 differences). Key needs
  a lower allocation priority without living across a call. The original
  allocates it (a2) after the frame, q, current, forward and clip.
- hhobjmot `func_00125760` (15): the forward loop's `daddu t1,v1` copy is
  the original's bne delay slot. In ours, regmove rewrites
  `*cur = advanced` to store the copy (`reg 98`), not `reg 95`. The
  `sw` then sinks into the delay slot and `t1 = v1` moves to the exit.
  These were tried without success:
  - all six orders of the `key`/`*cur`/`forward` statements with an
    explicit `t`;
  - each statement wrapped in its own `do { } while (0)`;
  - renaming the back loop's `prev` to `t`.
  None of them beat 15 (16 or 18; the explicit-`next` orders gave 176
  instructions and 155 or more differences).
- hhfile `func_001151E0` (60): the original reloads `*pp` (`lw s0,0(s0)`)
  where ours reuses `a`. Rereading `*pp` in the test, in the loop bound or
  in the entry base, and reading through a volatile view, all give 56 to
  97 differences. Indexing `D_0032F958[i]` and `har = a` do no better.

## No exceptions; the remaining work needs new ideas (2026-12-17)

The owner withdrew the “Allowed exceptions” policy. memcard
`func_001410F0` is guarded again. Game progress is 3752/3771 functions
(99.50%) and 527156/556108 bytes (94.79%). The 18 guarded game functions
and the image-base padding label remain.

Three rounds of near-miss passes on 2026-12-17 matched nothing after the
save slot picker. In every close case the logic and instruction count
already agree. What remains is a decision inside the compiler:

- the scheduler's order of two independent loads (faceplt);
- which hard register one pseudo gets (hhobject, hhtask, hhfile);
- regmove or reorg placing one copy (hhobjmot, hhfade);
- cse's block boundaries (im).

Plain respellings of statements, expressions, types and declarations do
not move these. The only forms found so far that do are excluded (pins,
barriers, equal arms, dead stores). Rewording the C further is unlikely to
pay off. New ideas are needed. Candidates, roughly in order of evidence:

1. **Per-unit compiler flags.** im `func_00168CC8` matches exactly with
   `-fno-cse-skip-blocks` when the buffer address is written at both uses.
   If all of im.c still matches under that flag, the original unit was
   probably built with different options. That would be a build-config
   fact, not a hack. Sweep single `-f`/`-fno-` flags per remaining unit,
   and accept only flags that keep every other function in the unit
   matching.
2. **The exact compiler build.** The 2.96 build in tools/ may not be the
   game's exact release. A different patch level changes scheduling and
   allocation heuristics. Compare against other EE toolchain releases of
   the period, if obtainable, on these functions.
3. **An instrumented compiler.** Build ee-gcc 2.96 from source with tracing
   in local-alloc, global-alloc, regmove and sched. That shows which input
   difference (insn order, ref counts, live lengths, uid order) decides each
   choice, so the source can be solved backward instead of searched.
4. **Original header shapes.** The engine's real inline wrappers and macros
   (hhVu0*, assert and debug-print macros, seek helpers) fix uid order and
   block structure. Matching another copy of the same helper elsewhere
   (as the key seek did) is the strongest lever found so far.
5. **A constrained search.** The permuter mostly finds banned forms
   (`do { } while (0)`, dead stores, self-assignments). A search limited
   to equivalence-preserving rewrites (declaration order, scope nesting,
   temporaries, plain `register`, operand order, index versus pointer)
   run long on each function would cover the space more honestly.

Until one of these works, guards stay as they are and no exceptions are
added.

## Archive filename lookup and compiler flag sweep (2026-12-18)

Game progress remains 3752/3771 functions and 527156/556108 bytes. No new
exact matches. No permuter results adopted.

The guarded hhfile `func_001151E0` now has 26 differences, down from 60,
at the original 99 instructions. Index `D_0032F958[i]` for both the
search and the selected archive. Take a byte pointer to the selected
archive before testing the flags. Save the count once, advance the
pointer by the header size and then the offset table size, and pass the
saved count to `func_001139F0`. This restores the reload at 0x115294.
From 0x115298 through 0x11533C the instructions match, including the hash
lookup and both copies. The table cursor still gets t2 instead of s0,
the count and inner index swap t0/t1, and the mask and outer index move
up one register. The call audit reported no discrepancies.

A single-flag sweep across the 18 guarded drafts using the candidates
in tools/flagsearch.py and additional EE compiler options found no
exact candidate. In particular, a full link of im.c with both buffer
uses written directly and `-fno-cse-skip-blocks` changed bytes in
`func_00168CC8` and `func_00169160` (first differences at 0x168CD4 and
0x16917A respectively). The earlier isolated result does not establish
a per-file flag. The build flags are unchanged.

## IM speaker selection in clean C (2026-12-18)

Matched `func_00168CC8` (52 instructions, 208 bytes) with the standard
`-O2 -G0` flags. Game progress is 3753/3771 functions and 527364/556108
bytes. The text handle is no longer needed after expansion. Reuse its
local for the face slot, assign both outcomes with a conditional expression
after the face update, and use `D_0031C420.buf` directly in both calls.
This gives s2 to both values and keeps only the high half of the buffer
address in s0. With a separate slot local the same conditional loses the
early -1 load. No decomp-permuter result adopted.

## MotionLink cursor reuse (2026-12-18)

The guarded `func_001354C0` has 14 differences, down from 29, with
129 instructions and no fuzzy fields. Reuse the two scan pointers in
reverse roles in the forward loop. Read the whole frame through its
halfword view there, and reuse q for the command lookup after the ID
call. The active key now gets a2. The dispatch and both exits match.
Twelve differences are in the backward scan from 0x1354E4 to 0x135518.
The other two are the cursor store and the copy at 0x135554 and 0x135560.
The call audit for hhtask is clean. No decomp-permuter result adopted.

## Float position cursor allocation (2026-12-18)

The guarded hhobjmot `func_00125760` has one difference in 178 instructions,
down from 15. Reuse the backward step pointer for the forward advance.
After testing the first following frame, reuse the current frame local for
the lookahead at twice the stride. Update the cursor, the scan pointer and
the active key in that order. The copy is now in the exit delay slot at
0x1257FC, where it reads a1 instead of v1. The two registers hold the same
pointer. In the RTL dumps the source changes from the step pointer to the
scan pointer between .15.ce and .16.regmove. The note handler needs its
original forward loop, so the two helpers share only the rewind loop.
No permuter result adopted.

## Archive cursor and count allocation (2026-12-18)

Guarded hhfile `func_001151E0` is down to three differences in 99
instructions. Initialize the archive table pointer before masking the ID
and the byte cursor afterward. Walk the table with the cursor, reading
each slot as an archive for the search and as a byte pointer for the name
lookup. The cursor then advances past the header, offsets and hash table.
Sharing the count variable puts the limit in t0 and the index in t1. It
also keeps the second count in t0 where the original uses v0 at 0x1152B4,
0x1152BC and 0x1152C0. Separate counts fix those three and swap the two
inner loop registers. No permuter result adopted.

## Plain source first: eight clean matches (2026-12-18)

Game progress is 3761/3771 functions (99.73%) and 537656/556108 bytes
(96.68%). Nine guarded game functions and the image-base padding label
remain. Matched in clean C, with the standard flags and no permuter results:
hhobjmot `func_00125760`, hhfade `func_001379F8`, hhtask `func_001354C0`,
unk_1f6ac0 `func_001018C8`, hhpartic `func_0013A600` and `func_00139C88`,
cpget `func_00154850` and `func_00154DA8`. The call audit is clean.

This corrects “the remaining work needs new ideas” above. Most of the close
drafts imitated the optimizer's output (hand-made cursors, copied
pointers, goto loops). Writing the plain source and letting gcc transform
it worked better than refining them. When a draft has stalled, rewrite it
from scratch in the plainest form before tuning it.

- **Key seek.** The engine's seek is two plain `while` loops over the
  cursor (`hh_object_motion_seek` in hhobject.h). loop.c's `load_mems` sinks
  the rewind store out of its loop and gcse makes the key copies. The older
  hand-shaped copies in hhfade, hhtask, hhfont, hhsprite, hhmodel, hhpartic
  and hhcamera still match, but could be converted to it.
- **Point arrays.** Member access on an array of 4-byte aligned structs
  puts the member offset in the array base. Each address is then too cheap
  to strength-reduce (`func_001018C8`). The function also has an unused
  local matrix: the original reserves its 64 bytes of stack.
- **Particles.** Write the angle conversion out in each sine and cosine
  call. Give each random number its own block-scoped local. Share one
  index variable between the loops. `func_0013A600` fills a new particle's
  trail through a `do { } while (0)` statement macro.
- **Variable scope.** A pointer or weight declared at function scope and set
  in several loops is not replaceable, so loop.c leaves its address alone.
  A column local declared inside the inner loop is folded by cse1; outside
  it, only gcse folds it and the address forms change.
- **Table reads.** Reading a row through an inline accessor with a constant
  argument (`cp_age_weight(2, age)`) gives the `sym+8` base in one register.
  Tables at consecutive addresses that the original addresses separately
  are separate arrays (`D_001DA648`, `D_001DA650`, `D_001DA658`).
- **Flat count tables (`func_00154DA8`).** `cnt` and `all` are flat arrays
  with the index computed by hand. The settling pass keeps `row = j * 3 +
  column` in one function-scope variable for all three columns, which
  leaves the addresses unreduced. In the collecting pass, take the total
  of the counts into a local before reading the weight, read the link into
  a local, and take the sum cell as a pointer to the weight's column plus
  `j * 3 + 1`. `REL_SETTLE` is a plain block: `do { } while (0)` adds loop
  notes there and changes the code, while `REL_COLLECT` needs them.
- **Old assembler bug.** Matching a function can also remove the need for a
  `.align 3`. After `func_00154850` matched, the one before `func_001586B0`
  itself caused the corruption and had to go.

How to read the compiler's decisions: run cc1 with `-da`, and add
`-fsched-verbose=5` for the scheduler's ready lists. In `.09.loop`,
“giv of insn N not worth while, X vs Y” and “reduced to” show which addresses
were strength-reduced. Compare them with the pointers the original
increments. In a long function, first compare opcodes with the registers
ignored, over one range of instructions at a time.

Remaining, with differences: hhfile `func_001151E0` (3), faceplt
`func_00163CE0` (4), hhobject `func_001214E0` (5), memcard `func_001410F0`
(matches only with equal arms, not allowed), cpget `func_00153F60` (487),
hhobjmot `func_001264E8` (557), hhobject `hh_object_get_by_handle` (586),
hhmodel `hh_model_mesh_block_packet_create` (762) and `HahiGModelDraw`
(1192). Start with `func_00153F60`. It has the hand-shaped goto loops that
its two matched neighbours no longer need, and it fills the same tables.

## Face plate task and archive long names (2026-12-18)

Game progress is 3763/3771 functions (99.79%) and 539776/556108 bytes
(97.06%). Seven guarded game functions and the image-base padding label
remain.

- faceplt `func_00163CE0`: declare `t` inside each case and write
  `(1.0f - t * t) * 255.0f` in one expression. The zoom height needs no
  local. This was in a sweep of 6096 combinations of plain forms. The earlier
  sweeps kept `t` at function scope.
- hhfile `func_001151E0`: add the entry offsets to `char *base = (char *)a;`
  and test `j < a->count` in the loop. The second count is its own local.
  **The byte pointer came from a decomp-permuter result.** It is ordinary C
  with no dead code, and nine spellings of it match.
- A global pseudo's live length doubles each time an insn sets it to the same
  constant (`update_equiv_regs` in local-alloc.c). That halves its
  priority in global-alloc. Include this when computing
  floor_log2(refs) * refs / life from the `-dl` dump.

Two close functions remain guarded:

- hhobject `func_001214E0` (5): the old parent gets v1 and the original has
  a0. In the withdrawn self-assignment match, temporaries in v0 and v1 were
  live alongside the old parent. Reload then found the store redundant and
  the temporaries went away. The original source must have something there
  with the same effect. Combinations of eight guard shapes, seven
  return and recursion forms, thirteen unlink forms, five insert forms and two
  root spellings gave at best the same 5 differences. So did 237,000
  permuter iterations with the no-op mutations turned off.
- memcard `func_001410F0`: the original loads `result2` into v1 at 0x1411D0
  and never uses it. A non-volatile load with no use comes from source
  whose outcome does not depend on the value, as in the equal-arm form. A
  form that the no-hacks rule allows looks unlikely.

## Relation gatherer and two allowed exceptions (2026-12-18)

Game progress is 3766/3771 functions (99.87%) and 542808/556108 bytes
(97.61%). Four guarded game functions and the image-base padding label
remain.

- The owner approved exceptions to the no-hacks rule for hhobject
  `func_001214E0` and memcard `func_001410F0`. Both match and are listed under
  “Allowed exceptions” in notes/MATCH_AUDIT.md. This replaces the “remain
  guarded” entries above.
- cpget `func_00153F60` matches in plain C, with no permuter result. The old
  draft (487 differences) used separate table bases, pointer walks and goto
  loops. The first plain version removed half of the structural differences.
  The details that mattered:
  - `RelOut.x4` is `int[PID_MAX][3]`, like `lim`, not an array of structs.
  - The limit loop is an ordinary nested `for` that reuses `i` for the
    column. GCC reverses it and makes the pointers itself. Reusing `i` keeps
    the gather index in a register and the memory count on the stack.
  - The memory kind goes in the function's `k`, not a block local.
  - Both macros are plain blocks. With `do { } while (0)`, the loop notes add
    six alignment nops in the gather code and move one `li` in the count code.

The four drafts left, with differences: hhobjmot `func_001264E8` (557),
hhobject `hh_object_get_by_handle` (586), hhmodel
`hh_model_mesh_block_packet_create` (762) and `HahiGModelDraw` (1192).
Rewrite each in plain C before tuning it, starting with `func_001264E8`.

## Motion file loader (2026-12-18)

Game progress is 3767/3771 functions (99.89%) and 545172/556108 bytes
(98.03%). Three guarded game functions and the image-base padding label
remain.

hhobjmot `func_001264E8` matches in plain C, with no permuter result. The old
draft showed 557 differences, but most came from a missing 0x20-byte stack
local that shifted every spill slot. What the original showed:

- Spill slots follow declaration order. Read the order of the original's
  locals from the stack offsets: `size`, `i`, `maxend`, `step`, `mem`, `data`,
  `wp`, `base`. The second allocation goes into `wp`, not `mem`.
- `sp+0x430 + len - sp+0x420` is an address difference on a local clip header
  that is only measured. It needs an inline helper with the length first.
- One `k` serves as the counter for both registry loops and the key fill. This
  keeps it in s1. A block-local counter takes a0 and shifts the reload
  registers in the rest of the function.
- Calling `memcpy` by name lets GCC form the destination as sp + index +
  constant. Through `func_001BCF94` the address is built from a shared base.
- The handler fallback is a statement expression. It makes GCC compute the
  track address before the conditional move.
- A constant set before the first call changes which instruction fills that
  call's cycle. Set 0xB0 just before its use. As a literal, GCC expands the
  multiply to shifts.
- Read `type` and `n` straight from `data[offset]`. A `key` pointer there puts
  the track count in v1 instead of a0.

Left, with differences: hhobject `hh_object_get_by_handle` (586), hhmodel
`hh_model_mesh_block_packet_create` (762) and `HahiGModelDraw` (1192).

## Object file loader (2026-12-18)

Game progress is 3768/3771 functions (99.92%) and 547700/556108 bytes
(98.49%). The two guarded functions left are hhmodel
`hh_model_mesh_block_packet_create` and `HahiGModelDraw`. The image-base
padding label also remains.

`hh_object_get_by_handle` matches all 632 instructions in plain C. No
decomp-permuter result was used. The full build and byte comparison passed.

- Index `objects[i]` and `records[i]` directly. Calls can change the values
  GCC reloads. The property header has an 8-bit code and a 7-bit length
  in a halfword. Use a signed byte pointer for the payload and copy the
  two 12-byte vectors with `__builtin_memcpy`.
- Read both pending arrays at `pending_count - 1` before decrementing the
  count. GCC then keeps the byte offset in s2. Append the pointer first.
- `func_0014A420` takes one argument, as defined in malloc.c. The 1 in a1
  goes to the allocation kind in the call's delay slot.
- Case 24 calls `func_001214A8` in each fallback arm. GCC merges the calls.
  A shared call with local arguments differed in six instructions.
- The old assembler corrupted the lui at 0x122F2C. File-scope alignment
  before `hhObjectUserParamFuncSet` fixed the two differing ROM bytes.

## Mesh block packets (2026-12-18)

`hh_model_mesh_block_packet_create` matches all 873 instructions. Game
progress is 3769/3771 functions (99.95%) and 551192/556108 bytes (99.12%).

- Set PRIM and NREG before the register list, one GIF tag at a time. Use a
  separate pointer to the texture list to find the mesh material table.
- Keep dp in the caller. The bone and material writers are block macros.
  Keep the two VU addresses in separate locals before adding the opcode.
- Read the start field directly in each DMA and UNPACK calculation. The
  compiler keeps two forms of the index. The VU address includes bit 15.
- The header exposes the packed count and its low halfword. Reading that
  halfword after the conditional size store keeps GCC from moving the load
  into the preceding branch. The high halfword's meaning is unknown.
- The old assembler now needs the alignment before func_0011F820 removed.
  D_002000B0 is shared with the remaining draw assembly. No permuter used.

## Model draw callback (2026-12-18)

`HahiGModelDraw` matches all 1,228 instructions. The full image matches
after removing the assembly fallback and the D_002000B0 linker definition.
Game progress is 3770/3771 functions and 556104/556108 bytes. Only the
four-byte image-base padding label remains.

- The four morph weights include the base weight. Directional and ambient
  colours come from the light object's work pointer at +228, then +16.
  The alpha pass tests i392 and the low two bits of i396. GCC combines
  these adjacent fields into a single 64-bit load.
- Read both GS registers before writing either half of each packet pair.
  The second mipmap pair reads MIPTBP2 first.
- The plain C cursor that advances from the texture list to the materials
  differs only at 0x11CDB4 and 0x11CDBC, using s8 for the intermediate
  address instead of v0. A trial link confirmed three differing bytes.
  With separate pointers the material base has 15 weighted references
  across 841 instructions. Its allocation priority falls below that of
  self->local (4 over 132), so GCC spills the material base.
- The owner approved one empty read/write register constraint on mats
  before the texture loop. It adds two references and emits no code.
  GCC keeps the material base in s8 and spills self->local to 228(sp).
  No decomp-permuter result was used.

## Image-base padding (2026-12-18)

The original entry point is 0x100008. The eight zero bytes before it
are already emitted by crt0 as an object, now named `eva2_image_base`.
SetupThread and the USB overlay loader use its address as a size. The old
scan counted the first four bytes as a function and the rest as alignment.

The all-assembly scan now starts at `_start`. Refreshing it also picked
up 12 existing function boundaries in config/symbol_addrs.txt after
endless loops. This separates another 12 bytes of alignment from code.
Game progress is 3782/3782 functions and 556092/556092 bytes (100%).
The SDK and library counts are separate. The full ROM comparison passes.

## FREE.BIN handoff (2026-12-19)

The ongoing target is the entire FREE overlay. Count all four assembly
units and all mixed sources, even when there is no NON_MATCHING guard.
The first batch (53406e3) matched nine guarded functions. The next
(797cc98) matched 62 functions in fmplace, fmchrent, fmview and fm3dctrl.
The latest batch adds 106 in freedbg, fvchrjnt, fvchrmk and fvgmact.

`tools/progress.py` now reports 2121/3217 functions (65.93%) and
255088/495572 bytes (51.47%). Of the 1096 entries outside its C count,
1009 are in assembly units and 86 are INCLUDE_ASM in mixed C units
(38 guarded drafts, 48 without a draft). The last entry, 0x01F1F3E0,
is already C. It is the local im_trace from im_trace.h in fn.o at
0x01F1EE20 + 0x5C0, size 0x7C. The progress script misses the header
definition. The scan shows 1095 remaining assembly implementations.

| Assembly unit | Start | Functions |
| --- | --- | ---: |
| rest1 | 0x01F20770 | 235 |
| rest5 | 0x01F53F68 | 387 |
| rest6 | 0x01F68128 | 55 |
| rest7 | 0x01F6AFC8 | 332 |

- Resume with the map attribute helpers around 0x01F6C798 through
  0x01F6D600 in rest7 or the camera and character accessors in rest5.
  Use `.venv/bin/python tools/punits.py free` for header boundaries and
  `.venv/bin/python tools/pdraft.py free 1f6c798-1f6d600` for drafts.
  Check arguments, signedness, and float operations in tools/pasm.py.
  Drafts can miss forwarded arguments and pointer returns.
- After adjusting config/prog/free.txt run `.venv/bin/python configure.py --split`.
  Change generated absolute INCLUDE paths to repository-relative paths so
  the compiler uses the escaped assembly. Use tools/pgen.py free for
  prototypes and review its diff. Check both tools/batch_match.py and
  tools/ok.sh. Compare only the first 745373 bytes of build/prog/free.bin
  against disc/PROG/FREE.BIN. The build pads the final partial word.
- fvchrjnt matches in full. The .align 3 before 0x01F673C0 prevents the
  documented old assembler bug at 0x01F673F4. JointNode is 0x48 bytes.
  CharaEnv has two controlled joints and a follower at +0x4BC. The
  character getter at 0x01F62948 returns an HHObject pointer.
- In fvchrmk check the disabled-query path before converting 0x01F67B30
  and 0x01F67B80. The latter skips writing the query when D_free_01FE0A84
  is set. The former still calls the dispatcher. Keep the assembly until
  the caller invariant is understood. Several other guards still differ
  by sibling calls. No register pins or permuter results were used.
- The Linux desktop tests and build passed. The native module covers
  main ELF routines separately from FREE. Six targeted main ELF helpers
  agreed in 18 cases, including three assertions. The broader four-case
  run on build/native-audit/load01/ram-2110.bin had 10430 equal and 468
  unusable out of 10934 cases. It was not a clean comparison.

## FREE map attributes, lighting and character archives (2026-12-19)

After 8296f1e, another 122 functions match in four batches. The first
two cover map attributes, placement, and geometry (3c1385c and caf41ac).
The third covers light settings and daily interpolation (1912a6e).
The fourth covers character archives and accessors. The full build and
745373-byte FREE comparison passed. Linux desktop tests and the native
build passed, with 18 equal cases across six targeted main ELF helpers.

At this checkpoint progress.py reports 2243/3217 functions and
266432/495572 bytes. The 973 assembly implementations include 834 in
assembly units and 139 INCLUDE_ASM in mixed units (56 guarded). The
extra entry is still the local im_trace described above. Always rescan
after splitting units. The guard count can rise as new drafts are added.

* Returning the status from the coordinate getter in
  fvattrib also solved the guarded caller at 0x01F49E68 in fmplace.
  In the two triangle searches index the point array directly. For
  0x01F6EE20, declare the point base before converting the coordinates.
* The 32-byte ThingKind table has a halfword id and map at +5.
  GimmickSpot.on is the number of entries in thing[], with zero
  terminating the table. The map light switch at 0x01F41388 forwards
  both arguments. In fvmaplgt the alignment before 0x01F5C6B0 prevents
  the old assembler from corrupting the HI16 at 0x01F5C6CC.
* CharaEnv is 0x670 bytes. The archive and variant are at +0x70 and
  +0x74. Map 25 uses a separate archive. The joint fields at +8 and
  +0x10 hold object pointers. For 0x01F62830, the caller at 0x01F64720
  passes cid in a0 alongside three floats. Its loop still differs.
  The guarded 0x01F62C70 clears two slots in a loop in the original,
  while the compiler unrolls the draft. No permuter results adopted.

## FREE camera and lighting callbacks (2026-12-19)

After afa86f0, 51 more functions match. The scan reports 2294/3217
functions and 271328/495572 bytes. The full build and the comparison
against all 745373 bytes of disc/PROG/FREE.BIN passed.

* The camera unit starts at 0x01F59E90 with the reset of the 16 camera
  slots. The light unit starts at 0x01F5BD68 with creation of the lights.
  The view options menu emits a nine-entry jump table. Its following
  rectangle at 0x01FB0DA8 needs eight-byte alignment.
* The callback bodies in static inline helpers followed by an explicit
  return in the caller keep the last call as jal on this compiler.
  This also matched eight guarded light functions and several character
  callbacks. The alignment before func_free_01F62D98 prevents old EE as
  from encoding the lui at 0x01F62DC8 as lw.
* For the polygon search at 0x01F6EF50, read the id and advance the
  area pointer by two halfwords to reach the polygon header.
* The camera parameter loader at 0x01F59EE0 is guarded. Cases 2 and 3
  copy a 16-byte union. Case 6 copies a packed four-byte name. The two
  absolute values in case 7 use separate if statements. The draft has
  238 of 240 instructions. The remaining difference starts at 0x01F5A258
  in case 11 where the original copies the destination address twice.
  The two missing instructions also shift the common branch targets.
  The light initializer stays guarded because the original copies
  unwritten fourth components. No permuter results were adopted.

## FREE character environment and motion (2026-12-19)

After 5fec7eb, 40 more functions match in fvchrenv and fvchrmot.
FREE has 2334/3217 functions and 274608/495572 bytes in C.
The full build and comparison of all 745373 disc bytes passed.

* The three held-object slots start at CharaEnv + 0x570. Each 28-byte
  entry starts with the object pointer, then the item id. Indexing the
  item field directly in func_free_01F481E8 gives the original cursor
  at +0x574. The motion notification flag at +0xB is a byte, but its
  getter returns int so the caller in fm3don can tail-call it.
* The turn wait and func_free_01F666C8 both call the environment lookup
  just to check the character id. The shared check_character helper
  preserves the call in both. The motion distance calculation subtracts
  the positions at +0x530 and +0x540 through a vector helper.
* The note switch table at 0x01FB2600 needs 16-byte section alignment.
  The file-scope .rodata directive in fvchrmot restores the unit start
  at 0x01FB24D0. Otherwise the common strings and table land eight bytes
  early. No function uses inline assembly or a permuter result.
* Three guarded drafts remain in these units. The visibility loop at
  0x01F66158 and fv_chara_motion_play differ in register allocation.
  The speed setter at 0x01F66848 lacks the original return-address copy.
  Motion setup at 0x01F66358 and note dispatch at 0x01F66C38 remain
  in assembly.

## FREE path requests, map effects, textures and map objects (2026-12-20)

At this checkpoint the tracker reports 2437/3217 functions and
286832/495572 bytes. Relative to e51609e that includes the map effects,
movement and character work already in the workspace. The 780-entry
gap includes 641 functions in the five remaining assembly units, 138
INCLUDE_ASM fallbacks in C units and the local im_trace already in C
at 0x01F1F3E0. Of the 138 fallbacks, 48 have NON_MATCHING guards.
The goal covers all of these units.

* MovePlan +4 is a separate mode enum. The map check at 0x01F41DF8
  receives the requested map. At 0x01F53CE8 save the path setup status
  before setting the result to -1. The two area getters in fvmape23
  need separate early returns to get the xori before movz.
* All five functions in fvchrtex match. The texture remapping loop uses
  the same variable for both copy loops and the destination index.
  The name and node pairs start four bytes before 0x01F8CEF4. Use
  (D_00215280 + 1)[c] for the digit test.
* fvgimick starts at 0x01F68598. The 128 slots at 0x01FE0A90 have
  stride 0xF0. The aligned empty slot preserves the archive handle on
  reset. For 0x01F68E78 copy scale through an inline helper and swap
  the second corner into a temporary first. The old assembler corrupts
  the HI16 at 0x01F696EC without file-scope alignment before the getter.
  0x01F688A8 and 0x01F69898 remain in assembly. Both copy a stack vector
  after writing only x, y and z. Inspect the original fourth component
  before adopting any draft.
* tools/ok.sh and cmp -n 745373 disc/PROG/FREE.BIN build/prog/free.bin
  passed. Linux test and desktop targets and native_build.py passed.
  Targeted native_compare.py covered six main ELF helpers, 18/18 cases.
  No permuter results adopted.

## FREE 2D display and status icons (2026-12-20)

68 matches since e91939c bring FREE to 2505/3217 functions and
293884/495572 bytes. The linked overlay matches all 745373 disc bytes.
The desktop tests, native build and the six-helper comparison passed.

* The clock starts at 0x01F741A0. Use named x and y fields for its
  sprite positions. The HUD depth needs an increment or decrement of
  the global after the calls so a callback can change it.
* In fvstatus, the layout has six entries including the unused first
  one. Read the new rank before the old one in 0x01F73518. Named RGBA
  fields reproduce the color interpolation loads. copy_layout takes
  both addresses so the compiler keeps the alignment check for the
  unaligned 96-byte copy. Matching the earlier functions corrected
  the switch scheduling in 0x01F73890.
* 0x01F73330 stays guarded. The icon pointer and constant 2 loads
  at 0x01F7334C are reversed. An extra unreachable fallback assignment
  reproduced the bytes and was rejected. No permuter results adopted.

## FREE scene helpers and maps (2026-12-20)

48 more functions match since fa16a6b. FREE now has 2553/3217 functions
and 298596/495572 bytes in C. The full build passed and all 745373 bytes
of the disc overlay compared equal.

* fvcommon starts at 0x01F58178. The draw callbacks and the root use the
  same inline setters for alpha, Z testing and priority. In 0x01F58718,
  query the motion state even when the force flag clears the result.
  _fvMotionPlay and _fvMotionPlayIP share the warning at 0x01FB08D8.
  The assembly map loader references the common header at 0x01FB0960.
* In fvchrmk, 0x01F67E10 passes the object and motion to 0x01F585B0.
  The old draft omitted both arguments. A helper for part playback
  and an explicit return preserve the final callback.
* fvmap starts at 0x01F589B0. Map records are 32 bytes. The 48 by 48
  lookup compares nonzero model ids. The archive checks compare names.
  Initialize the output count after checking capacity and the archive
  name in 0x01F58FD0. Initialize the code pointer after checking the
  root object in 0x01F59A60.
* Keep camera and scene declarations local to fvmap.h and its two users.
  Putting them in fmmap.h changed the digit table address calculation
  at 0x01F6850C in fvchrtex.
* Six drafts retain assembly fallbacks. 0x01F58590, 0x01F58C40,
  0x01F596F0 and 0x01F597C0 have sibling call differences. 0x01F58BF0
  and 0x01F58F50 differ in address and register allocation. No permuter
  results or new matching exceptions were used.

## FREE debug menus and automatic movement (2026-12-20)

106 more functions match since 358f5c3, including six empty callbacks.
FREE reaches 2659/3217 functions (82.65%) and 305596/495572 bytes
(61.67%). The new code covers 7,000 bytes.

* dbgmenu starts at 0x01F20770. The speed editor passes a getter, a setter,
  a label and a float scale. Its inner editor also takes the character id.
  The battle event tests share the same music and scene handling. The
  first test uses the longer warning at 0x01FA09B0. The next four reuse
  the shorter warning at 0x01FA0980.
* fm3dpath starts at 0x01F53F68. The target lookup uses the character's
  coordinates in GimmickSpot, in centimetres. The heading check at
  0x01F57788 uses angle_delta and the unsigned halfword at offset 0x8F8.
  The path state is shared with fm3dctrl. Keep the path callbacks in
  fm3dpath.h. Adding both prototypes to the global header changed the
  register allocation for fcplayer's idle table at 0x01F37B68.
* Six drafts retain their assembly fallbacks. The character choice at
  0x01F20C60 has a conditional move difference. Four debug callbacks
  have sibling call differences. Returning the environment pointer in
  fmAutoMoveDone adds a register copy. No permuter output was used.

## FREE character jobs, demo callbacks and menus (2026-12-20)

71 more functions match since 9f0d2ee, including the empty callback at
0x01F62EE0. FREE reaches 2730/3217 functions (84.86%) and 310356/495572
bytes (62.63%). All 745373 bytes from the disc overlay compare equal.

* fvchrjob uses CharaEnv for the look state, motion and body. Read the
  environment before indexing the callback table at 0x01F8B868.
  In fvdemo 0x01F71848, writing the coordinate differences directly
  in the trigonometric expression gives the original float register use.
* Split f2info at 0x01F76F80. The common header block at 0x01FB5568
  immediately follows the f2status.c diagnostic. Keep the shop callbacks
  local to f2info.h. Global declarations changed the slot address
  calculation in fcse at 0x01F3D7A0 and grew its code by eight bytes.
* The shopping basket is a count and sixteen byte-sized item ids per
  character. Both fmchange 0x01F441D0 and npccond 0x01F36D20 forward
  their incoming character id to the basket functions.
* Four drafts retain assembly fallbacks. The basket clear at 0x01F78860
  differs in pointer update order. fv_chara_job_look_finish, 0x01F79978
  and 0x01F79D28 have sibling call differences. No permuter output was used.

## FREE final calls and the 2D map boundary (2026-12-20)

25 guarded functions now match. FREE reaches 2755/3217 functions and
312016/495572 bytes. All 745373 disc bytes compare equal. There are
39 remaining NON_MATCHING guards plus the assembly-only functions.

* When ee-gcc emits a sibling jump in place of jal, put the final call
  in a static inline helper and return explicitly after the helper.
  Pass __FUNCTION__ from the public entry point for diagnostics.
  In the basket clear at 0x01F78860, dereferencing items + i keeps the
  descending pointer loop.
* Split fm2d at 0x01F79D18. The assembly for the shop warning at
  0x01F79978 also held the next unit's 184 header bytes at 0x01FB5BC8.
  Compiling the warning in C exposed the missing boundary.
* tools/ok.sh and Linux test desktop passed. The native comparison
  sampled six main ELF helpers with 18/18 equal cases. No permuter
  output was adopted.

## FREE debug controls and status display (2026-12-20)

22 assembly functions now match in C. FREE reaches 2777/3217 functions
and 313788/495572 bytes. The full build and 745373-byte disc comparison
passed, as did Linux test desktop and the six-helper native sample (18/18).

* With the new global prototypes, fcse 0x01F3D7A0 needs the pointer
  expression (my.slot + i)->length. This lets the assembler fold the
  field offset into the symbol again and saves eight bytes.
* At 0x01F639D8 the yaw comes from fmCharaRotGet before reloading the
  object at CharaEnv + 0x418. The two words at +0xA8 are tested for a
  free slot at 0x01F65B18. Their exact types remain to be determined.
* The debug strings at 0x01FA0670 and 0x01FA23D0 still belong to
  earlier assembly users. Refer to those symbols in C. No permuter
  output was used.

## FREE information screen (2026-12-20)

All ten remaining f2info functions now match in C. FREE reaches
2787/3217 functions and 315916/495572 bytes. tools/ok.sh, the 745373-byte
disc comparison, Linux test desktop and the native sample (18/18) passed.

* Split f2item at 0x01F77A08. The first header string at 0x01FB5670
  followed free/f2info.bin in the assembly for 0x01F77868.
* The choice window wrappers forward text, callback and initial selection
  arguments through registers to choose.c. Use the declarations in f2info.h.
* In both fades use a duration local for the loop limit. At 0x01F77490
  read the sprite before comparing the selection, then reload for alpha.
  At 0x01F77580 use while (1) to keep the exits below the pad reads.
  The page reader skips an optional newline after $n before resetting the
  output pointer. No permuter output was used.

## FREE item list and action picker (2026-12-20)

11 more functions match. FREE reaches 2798/3217 functions and
318436/495572 bytes. tools/ok.sh, the 745373-byte disc comparison,
Linux test desktop and the six-helper native sample (18/18) passed.

* D_free_01FE9F30 holds six sprite handles followed by list and text
  window handles. The text clear at 0x0016B770 only needs the window
  number. The underlying 0x0014D1B8 ignores the extra argument used
  in window.c. Keep this declaration local to the overlay.
* Use a conditional expression for the confirmation result in
  0x01F78320 to produce movn. No permuter output was used.

## FREE pause and shop menus (2026-12-20)

12 more functions match. FREE reaches 2810/3217 functions and
322396/495572 bytes. tools/ok.sh and the comparison of all 745373 disc
bytes passed. Linux test desktop and the native sample (18/18) passed.
There are 40 guarded drafts including the new item-use draft.

* Split f2pause at 0x01F786F8 and f2shop at 0x01F78860. Both units are
  now fully in C. The window update callback receives the menu handle
  and context pointer. Use the f2info.h declaration for 0x0016C640.
* Shop has a 128-byte header and a variable-length byte array. Use a
  four-byte local color initializer for the frame. The original assembly
  label for the color lost four bytes of alignment after the previous
  strings moved to C. The local initializer restores the correct address.
  In 0x01F79A58 test !basket for both the cursor handle and frame x.
* Item use at 0x01F78510 stays guarded. The compiler keeps the item in
  s0 instead of s4 and emits jal at the two exits. Nesting both branches
  under slot >= 0 alone did not resolve it. No permuter output was used.

## FREE 2D maps, room and city status (2026-12-20)

Five more functions match. FREE reaches 2815/3217 functions and
324392/495572 bytes. Both overlay files are exactly 745373 bytes and cmp
passed without a length limit. tools/ok.sh, Linux test desktop and
the native sample (18/18) passed. No permuter output was used.

* Split f2state and f2sash at 0x01F7A268 and 0x01F7A798. The latter
  emits the last common header block and the final unpadded string.
* At 0x01F79FC8 return zero on the same map and use an inline helper
  to resolve the gateway. The helper's local holds the result in v1.
  fm2DMyRoom saves im->number across the six-hour time advance.

## FREE map object bounds and updates (2026-12-20)

Split rest7 into fvgmpos and fvgmupd. All 282 FREE units now have C
sources. Nine of the eleven functions in these two units match. FREE
reaches 2824/3217 functions and 326992/495572 bytes. There are 42 guarded
drafts. tools/ok.sh, full-file cmp, Linux test desktop and the native
sample (18/18) passed.

* Separate the two null checks for the bounds functions. In 0x01F6B758
  use angle_delta for the masked 16-bit yaw difference. The triangle
  weights match after a local sweep of declaration and store orders.
  No decomp-permuter output was used.
* Keep internal update declarations in fvgmupd.h. The global prototypes
  changed the mtnparamlist address in fmmotion 0x01F471C0. For a reliable
  test of this function, compile from the directory with the basename
  fmmotion.c as tools/cc.sh does. Using an absolute filename changed
  the code even with the same headers.
* 0x01F6B570 differs in float registers. Its caller 0x01F6AA78 writes
  only xyz but the original copies 16 bytes, so the caller now reserves
  a full GimmickPos. The fourth component is unspecified. 0x01F6BA30
  adds an unwritten stack float to the fourth component. The guarded
  draft initializes the base component to zero.

## FREE menu checkpoint and movement callbacks (2026-12-20)

FREE reaches 2879/3217 functions and 336680/495572 bytes. The inherited
fvmenu work had 15 new definitions, 12 of which differed. Keep the
drafts guarded. Split f2status at 0x01F76380, with the header strings
starting at 0x01FB5260 after the skip-days display.

* Use the existing angle_delta and rad2ang helpers for character look
  and motion tracing. The trace heading is read both as a word and as
  its low halfword. The motion point array precedes the direction.
* The debug screens reuse existing string symbols, including the two
  circle and cross marks. Keep debug-only callbacks in dbgmenu.h.
  Global declarations changed the address calculation in fmmotion.
* Full build, overlay comparison, desktop tests and native sample passed.

## FREE status, map and menu callbacks (2026-12-20)

FREE reaches 2931/3217 functions and 348880/495572 bytes. The full build
and direct FREE.BIN comparison passed, along with Linux desktop tests
and the six-function native sample (18/18 cases).

* Split f2title at 0x01F75EB0 with header strings at 0x01FB50C0.
  fv2dTitleBack_main still uses assembly. MapRecord is shared in shell.h.
* For fvmenu 0x01F749E8 write count[0] before state. At 0x01F74A40
  an inline wrapper with an explicit return keeps the last call as jal.
  At 0x01F75288 and 0x01F75398 initialize the second counter after
  the first loop.

## FREE status animation and menu updates (2026-12-20)

2936/3217 functions, 349860/495572 bytes. Full build and direct comparison
passed. At 0x01F76B00 derive the loop limit from the 24-frame duration and
compute elapsed time before measuring the sprite. At 0x01F74B08 initialize
count after the rotation query and read the callback before storing count.
The notice update at 0x01F755F0 now matches. Keep 0x01F06518 guarded until
0x01F05EC0 matches (one branch byte in the link). The jump table at
0x01F2B5B0 still shifts the linked read-only data.

## FREE character jobs and debug editors (2026-12-20)

2946/3218 functions, 351368/495572 bytes. The old scan included the
0x01F62E38 callback inside the infinite 0x01F62E00 task. Both now have
their own scan records and C bodies. The total byte count is unchanged.
Run pgen after the split so it sees the new callback reference.

* The position editor 0x01F20750 takes two integer pointers. Share the
  inlined coordinate conversion in the two character movement editors.
  At 0x01F253B0 return on cancel inside an infinite loop.
* Index the stage array directly for each field in the debug table at
  0x01F273C8. Taking a pointer to one entry folds the base into a
  different address. The scale editors use -floorf(-x).
* The map warp 0x01F4F098 remains guarded due to a branch delay slot.
  The full build, FREE.BIN comparison, Linux tests and native sample passed.

## FREE motion interpolation and marker drawing (2026-12-20)

2950/3218 functions, 352200/495572 bytes. The full build, direct FREE.BIN
comparison, desktop tests and native sample passed.

* Share load_motion between _fvMotionPlay and _fvMotionPlayIP. The former
  passes zero frames. The latter clamps to at least five before the call.
* For 0x01F24A80 keep the matrix output aligned on the stack and pass
  its address to the inline GimmickPos setter. This gives the unaligned
  copy without holding a pointer across hhObjectCreate.
* The marker at 0x01F24D30 sets scale in z, y, x order. The light editor
  0x01F5D110 copies the selected position before computing the triangle.

## FREE local doors, map music and light reset (2026-12-20)

2954/3218 functions and 352972/495572 bytes. Full build, FREE.BIN
comparison, desktop tests and native sample passed. PathState +0xC84
tracks whether automatic door handling started. In 0x01F57AD0 use separate
early exits for the two bounds and for the destination. The new door
function also removed an old assembler relocation failure in the unit.

* 0x01F62C70 uses a forward loop in an inline helper. The compiler reverses
  the light resets and leaves the last model light call as jal.
* 0x01F58C98 reads music by index and the archive through a MapInfo pointer.
* 0x01F56F78 stays guarded with two delay-slot differences. Duplicating
  the speed multiplier in two branches matched but was rejected.

## FREE movement checks and debug controls (2026-12-20)

2963/3218 functions and 355660/495572 bytes. Full build and raw overlay
comparison passed, along with desktop tests and the 18-case native sample.

* fmCharaMotionEndWaitWithTimeout reuses a local timeout for both phases.
  Keep the second phase's termination tests in the body of the loop.
* 0x01F4E0D8 really does skip every character except the one supplied.
  The original branch at 0x01F4E130 is bnel. In the wall test 0x01F4F2C8
  use two pairs of MapPoints to get eight bytes between the endpoints.
* 0x01F57BE0 saves the map factor before multiplying it on the right.
  The previous distance array begins at PathState +0x930. The demo
  visibility check reads the unsigned area count at 0x01FE9BC8.
* The debug overlay toggle uses the global pointer directly throughout.
  The numeric editor callback receives the address of its float scale.

## FREE matching handoff (2026-12-21)

FREE has 3041/3218 functions (94.50%) and 383948/495572 bytes (77.48%)
in C. The previous recorded 2963 became 2968 after verifying the five
inherited edits separately in 09c9893. This run added 73 matches and
26968 bytes from that baseline. There are 177 functions outstanding,
including 27 to reach the requested 3068 milestone.

* Changes since 09c9893 cover status and calendar callbacks, motion and
  path checks, map geometry, lighting, character actions and debug menus.
  No permuter results or new matching exceptions were used.
* In fm3dpath, 0x01F54748 switches on a signed move kind and initializes
  the return flag after the switch. The path extension saves the map
  before testing the result and preserves the final destination while
  inserting the requested points. GeomEnv.extra holds five points at
  +0xE10, immediately before the count at +0xE60.
* Several debug menus keep the previous choice across iterations and
  reuse one input variable for the outer and inner selections. See
  0x01F2CA00 and 0x01F2CC08. The inventory list at 0x01F2CAF8 uses
  D_free_01FA17F8 for the shared string format.
* The archive preview at 0x01F27810 loads and releases the one-entry
  archive list. The six heap pages at 0x01F2D0A0 share one name buffer,
  index and area pointer. The last page title used to carry the following
  header strings in its assembly block. That block now starts dbgstat.c
  (see the next section).

Next candidates are the path direction array at PathState +0x400
(0x01F57260) and turn initialization (0x01F57528). Check the first
direction accesses in 0x01F573E8 when expanding the array. In dbgmenu,
0x01F226C0 still needs the second multiplier table address and final
call matched. Check 0x01F25D28 in the default build after adding
prototypes, since its register choices changed during a trial build.
Keep near matches guarded and avoid uninitialized inputs or stack padding.

Verification used tools/ok.sh and a raw comparison of the first 745373
bytes of FREE.BIN. The Linux desktop build and tests, native module build
and 23-case native comparison exercise the main module separately.

## FREE at 3214 functions (2026-12-21)

FREE has 3214/3218 functions (99.88%) and 492648/495572 bytes (99.41%) in C.
Four remain, listed below. tools/progress.py used to miss 0x01F1F3E0: it is
the `im_trace` helper from im_trace.h, which gcc emits as a static function in fn.

### Patterns

* **The loop pass folds a constant or address used once.** `x = CONST; y = x;`
  inside a loop loses `x` unless a label stands between, `x` is used twice or
  `x` is set before the loop. When the original copies a hoisted constant, set
  it in a variable before the loop (0x01F22118: `weak`).
* An address or constant copied through v0 or v1 was hoisted and got no
  register of its own.
* `switch (inline_call())` evaluates its index at the end of the switch, and the
  moved code has no loop notes, so nothing is hoisted. Put the result in a
  variable first (fm_3dctrl_at_walk).
* A weight or limit written as a small inline with two returns stops cse from
  sharing its constants with the caller (0x01F42178). Passing `&move->from`
  instead of a pointer variable also changed the order of all its loads.
* A field inside an anonymous union has alias set 0: loads through the same
  pointer wait for the store, stack loads do not (fm_auto_trace_phase_move).
* One variable reused for several values keeps an extra copy. A variable of its
  own for an unrelated early use changes the registers (fm_3dctrl_at_walk).
* cse keeps a copy only if it is set before the block and used after the last
  use of the original (im_effect 0x01F04840, where a macro matched and an inline
  did not).
* Local declaration order matters (fv_chara_motion_play, 0x01F05EC0).
* A callee defined earlier in the same file is nothrow. fmCharaMoveSync needed
  0x01F4C2B8 in its file. A unit without header strings continues the previous one.
* An `int` holding a shifted opcode matched 0x01F36220 but broke address folding
  later in the file until the tables were declared at its top.
* An empty function with a frame had unused locals (0x01F55640). Their types are
  a guess.

### Matches that depend on gcc's memory layout

0x01F226C0 matches only for some layouts of the compiler's memory, about one in
sixteen, and every declaration before it shifts them. Any change to protos.h or
to the top of dbgmenu.c can break it. The build then fails, and FREE.BIN differs
almost everywhere because the function has another size. Find a new place for a
declaration:

    .venv/bin/python tools/declpos.py src/prog/free/dbgmenu.c func_free_01F226C0 \
        'extern const char *D_free_01F80000[];' --write

Defining the tables in C, as the original probably did, did not help. None of
the four remaining functions depends on the layout.

### Remaining functions

* 0x01F270E0 (dbgmenu, 2 words): two argument setups in the other order.
* 0x01F64CD8 (fvchrlgt, 4 words): a constant and its OR are one slot early.
* 0x01F53648 (fm3dctrl, 4 words): two loads in the other order.
* 0x01F14398 (im0595, 1 word): a zero copied from a register known to be zero.

About 26000 variants of the second and fourth were compiled without a match. New
ideas are needed rather than more respelling.

0x01F2B0E0 (dbgmenu) matches with an exception the owner allowed. The original
copies the buffer's address to `f` and passes `f`, and the address is still a
separate register after the loop pass. A function-wide `buf` that is assigned
again but never read gives that. About 40000 variants found no clean form.

### Results that came from the permuter

Reviewed, with the same behaviour as before: the `flags` local in 0x01F63428, the
early-exit blocks in 0x01F29218 and 0x01F3B348, the condition local in 0x01F05D48
and the `do { ... } while (0)` blocks in 0x01F70698 and 0x01F451A0.

## FREE at 3183 functions (2026-12-21)

FREE has 3183/3218 functions (98.91%) and 476368/495572 bytes (96.12%) in C,
up from 3072 functions. No permuter results were used. Eleven functions use
exceptions the owner allowed. 35 functions remain.

### File boundaries

Every original file starts its read-only data with the header strings
("[警告] イベント処理…"). A second header block or a repeated string inside one
of our units means that unit is several files. `tools/prog_split.py --units free`
lists the blocks; compare them with config/prog/free.txt. Blocks 8 bytes after
a configured start are only padding. This session split:

* fvnotice from fvmenu, and dbgstat (the status pages) from dbgmenu.
* fvdemo into fvattred, fvmurmur, fvdemo and fvarea.
* fvchrlgt from fvchrjob.

### Patterns

* A call can look as if it passes an argument that is only a leftover register
  or a delay slot filled from the other branch. 0x01F2E7A8 matched once the
  "---- " print passed no value.
* `do { if (!a) break; ...; } while (0)` moves the last block in front of the
  loop (0x01F2EE48).
* Similar cases that share function-wide variables get globally allocated
  registers; block-scoped variables get local ones. Try both: 0x01F2D560 needs
  `int x, text;` shared, 0x01F710B8 needs one `map` per block.
* A macro body with its own local array is not the same as an inline function
  with one: the array address is then kept in a register (0x01F70B80).
* Declare name tables at the top of the file when the original does not split
  their address. Read a global again in each test when the original reloads it.
* A pointer set before a loop and shared by several cases stops gcse from
  merging the row address (0x01F5E0A8).
* 4-byte-aligned array elements split the base address, Vec4 rows do not.
  A 16-byte copy with `ldl/sdl` is a WorldPos or GimmickPos, `ld/sd` a Vec4.
* An address copied before the first store of `array[i].x` means a BLKmode
  element. Small wrappers that take `Vec4 *` or `HHObject **` give such copies.
* A `static inline` body called from a function that ends in `return;` stops
  the final tail call.
* A unit can change when an unrelated prototype changes, since cse hashes
  symbol addresses. Single-field structs or an earlier declaration fix it.
* func_00153010 returns int without a return statement; its caller in dbgmenu
  shows it.
* The original assembler never moves the store of a `cvt.w.s`/`s.s` pair into a
  delay slot (tools/fix_sections.py).

### Functions matched with exceptions

The owner allowed exceptions for twelve functions; eleven now match. See “FREE
overlay” under “Allowed exceptions” in [MATCH_AUDIT.md](MATCH_AUDIT.md).

* 0x01F53648 is the twelfth. It has the original size and four differences: in
  the loop the original loads `goal->w` before `goal->y`. Orders of the vector
  components and of the loop's statements do not change that without moving the
  loads before the loop.
* 0x01F5BD68 needs its loop variable reused for the map number, which keeps a
  range test unfolded.
* 0x01F63A38 needs a matrix wrapper that takes `Vec4 *`.
* The lights that fall on people moved from fvchrjob to fvchrlgt (0x01F64008).
* npcedit's name tables are now at file scope. As function statics, their
  addresses were split differently after unrelated prototypes changed.

fm_3dctrl_at_walk has no draft yet. 0x01F06518 matches alone and waits for
0x01F05EC0. The other guards state what differs.

### Checks

tools/ok.sh, a comparison of the overlay binaries, tools/pcheck.py for all five
overlays, the desktop build and tests and the native module build pass. The
native comparison of the cpget score functions agrees for func_00152ED8,
func_00153010, func_00153A88 and func_00153B50 (23 cases each). func_00153148
differs in two of 23 cases with made-up arguments. It did so with the previous
source as well; the cause is not known.

## FREE at 3217 functions (2026-12-21)

FREE is at 3217/3218 functions (99.97%) and 494544/495572 bytes (99.79%).
Three of the last four functions match in plain C. No permuter results and
no new exceptions.

- fvchrlgt `func_free_01F64CD8`: the setter copies the vector as a packed
  struct (`*(UnalignedVec4 *)node->pos = *(UnalignedVec4 *)pos;`) instead of
  `__builtin_memcpy`. The bytes moved are the same, but the instructions
  before the copy are scheduled differently.
- dbgmenu `func_free_01F270E0`: the entry display is an inline (`show_entry`)
  that owns its text buffer. With the buffer in the caller, the text call set
  its third argument before the buffer address.
- im0595 `func_free_01F14398`: the original copies 0 from `n`. gcc's cse
  replaces `n` with 0 after a direct `n == 0` test, but not when the test goes
  through an inline (`nobody(n)`). `askOut` takes the count and returns it for
  "stay". The argument's name is a guess.

Reading the scheduler: compile with `-dS -dR -fsched-verbose=5` and read the
`.17.sched` (before register allocation) and `.25.sched2` dumps. Each block
lists priorities, the ready list per cycle and the chosen instruction. Equal
priorities go to the lower register weight, then to the earlier instruction.

What blocks fm3dctrl `func_free_01F53648` (4 instructions):
- `goal->y` and `goal->w` tie in both passes, so the one read first in the
  source is loaded first. The draft reads y first, the original w.
- Reading w first (`float w = a->w;` in the vector inline) gives the original
  loads, but then along.y, along.w and the constant 0 rotate through
  $f23-$f25. Allocation order is log2(refs)*refs/length: y and w have 5
  references each and lengths 78 and 78; 0 has 8 and 188. The original needs
  w at 78 or less and y at 79 or more.
- That happens when the first pass places the two subtractions next to each
  other. In ours `points++` always fills the free slot between them. Moving
  the pointer statements, a separate current-point local, conversion helpers
  and `do { } while (0)` groups (about 20000 variants) did not change that.

## FREE at 3218 functions (2026-12-21)

FREE is complete at 3218/3218 functions and 495572/495572 code bytes.
All 745373 bytes of the rebuilt overlay agree with the original.

In fm3dctrl `func_free_01F53648`, keep the x, y, z, w subtraction order.
The two goal loads have equal live ranges before local allocation. Binding
`goalY` to `$f1` leaves `$f0` for w. The second scheduler issues the w load
first and keeps the original destination registers for both subtractions.
The owner approved this one EE-only pin. Other builds use a regular float.
The original only sets x and z of the map endpoints and scaled edge, so
their y and w components remain unsuitable for native use.

## BATTLE overlay

All 2435 functions match, 366032 of 366032 bytes (2026-12-22).
No permuter results were used. The total rose from 2431 to 2435 when
`tools/prog_split.py` stopped losing functions at aligned boundaries. Struct
names and field offsets in `types.h` are inferred; many are provisional, and
raw offset casts remain.

### Approved exceptions

The owner approved five functions on 2026-12-22: 1F26C30, 1F3F8E0, 1F355D8,
1F29358 and 1F57E80. See “BATTLE overlay” under “Allowed exceptions” in
notes/MATCH_AUDIT.md.

### Header order

gcc's cse hash depends on the address of each symbol's name, so the order in
which globals are first declared can change a function's code. `battle.h`
includes `globals.h` before `protos.h`, so a new prototype no longer shifts the
globals. If a function that matched before fails in the full build, the headers
probably moved it. Look for a spelling that holds in every state:
`tools/battle/stress.sh` appends 0 to 55 dummy prototypes and tests each
spelling. In bt104 `func_battle_01F492A8` reordering the local declarations only
helped in some states. Passing the turn angle through the inline `objTurn`
held in all 17.

### Reading the loop pass

Compile with `-dL` and read the `.loop` dump. Loop.c hoists a constant only if
its threshold (64 in these functions) is at least the loop's instruction count,
and lowers the threshold by 3 after each move. The loop pass runs twice.
In `func_battle_01F36360` the pointer set-up sits between hoisted constants:
`32` moved in the first pass, then the pointer was reduced, then `16`, `48` and
`64` moved in the second. That requires at least 62 instructions in the first
pass and at most 58 in the second. Small inline helpers (a flag read returning
`char`, a mask taking `unsigned char`) supply instructions that disappear later.

### Patterns

- Check constants and call arguments against the assembly before anything
  else. `func_battle_01F08F80` had `~0x99` for `~0x98`; the two callers of
  `func_battle_01F30B50` passed arguments that were only leftover registers.
- Test a draft inside its real file. A callee defined earlier in the file
  changes the caller (`func_battle_01F1C990` matched there and nowhere else).
- One variable used for two jobs: `func_battle_01F3A688` keeps the unit, then
  the lookup results, in the same local. `func_battle_01F4C868` reuses its
  second parameter as the last loop's counter. Two values sharing a register
  that the allocator had no reason to share are the sign.
- Parameter order: `func_battle_01F44460` takes `(city, float, int)`. The
  registers are the same as for `(city, int, float)`, but the parameters are
  copied in a different order.
- A leftover jump to a shared last call means two paths did the same thing and
  the compiler merged them (`func_battle_01F355D8`).
- `func_battle_01F53D50` stalled on a two-register swap until the angle was
  wrapped after the radius tests instead of before them. Move whole statements
  before trying register tricks.
- Column pointers and byte offsets: `px = table; pz = table + 1;` set inside
  the loop, read at a separate offset counter (`func_battle_01F09F10`,
  `func_battle_01F36148`).
- Field types decide load and store order through alias sets: enums, pointers
  stored as pointers, and arrays of pointers each have their own.
- `goto` to one shared `return 0` or `return -1` keeps the block order when
  jump.c would otherwise turn the result into a flag.
- An undeclared callee returns `int`. Declaring `func_001101D0` as `void`
  matched `func_battle_01F25A28`.
- Text tables such as `D_battle_01F5A980` are `BtMenu` arrays (name, function).
- `BtUnit.xC` is an enum (`BtPid`). Distances use the builtin `sqrtf`.
- Flags are bytes, read through `btFlagGet`, `btFlagOn`, `btFlagOff` and
  `btFlagSet`. Object position and scale go through the `btObj*` inlines.
- Float literals are truncated, not rounded (`0.009999999f`); angles are
  converted with `x * PI / 32768.0f`.
- A function whose last call is not a tail call is an implicit-int function or
  needs `GM_NO_SIBCALL`.
- `default` placed between cases gives `movz`. An empty `case 7: break;` shows
  only in the jump table, which only the full build checks.
- `__asm__(".align 3");` is needed before functions hit by the old assembler
  bug.

### The "old assembler bug" was our C library

`func_battle_01F58770` was the last function. Its C was right, but one `lui`
came out as the `lw` that follows it. Earlier sections call this the old-as
bug. The assembler is fine on the systems it was made for:

- gas 2.10 writes a symbol load (`lw $3,sym($2)`) in two forms and later keeps
  one. `md_convert_frag` moves the kept form down with `memcpy`, although the
  two regions overlap.
- The C library of 2000 copied forwards, so this worked. Current glibc copies
  some sizes and alignments backwards, which overwrites the first word. That is
  why any change in the position of the code could cause or hide the fault.
- `tools/cc.sh` now preloads `tools/shim/fwdcpy.so`, a `memcpy` that copies
  forwards, when it runs the assembler. The source and the build command are in
  `tools/shim/fwdcpy.c`.

New code no longer needs `__asm__(".align 3");` for this. In a copy of the
project with all 61 such lines removed, the main game, BATTLE, ENDING, MINI and
TITLE still built identically. In FREE only the first one in dbgmenu.c, before
`func_free_01F21D48`, is needed (it reproduces 8 bytes of padding). The other
60 are harmless and are still in the sources.

`tools/battle` is a snapshot of the scripts that drafted and tested these
functions. They have a scratch directory path written in and need its generated
files, so treat them as a reference. The checked-in sources are the authority.
The most useful are `rob.py` and `roba.py` (test variants inside the real file),
`chunk.py` (rank many variants), `perm.py` (store orders), `ldump2.py` (compiler
dumps), `cnt.sh` (loop sizes) and `full.sh` (regenerate, build and commit).
