# Matching log (archive)

Session notes moved from AGENTS.md on 2026-12-22, newest first. Matching is finished, so the
counts, open functions and next steps here are history. Current rules are in AGENTS.md.

## Tools and matching rules before the move

### Build and tools
- `.venv/bin/python configure.py --split` after changing config/ (symbols, c_files, splits).
- `.venv/bin/python tools/match.py src/FILE.c FUNC [-v]` compiles with `-DNON_MATCHING` and compares
  one function using its original size from the all-assembly scan. `MATCH(fuzzy)` reports
  unresolved relocation fields or an unavailable original size. Run the full build to verify
  string placement, assembly encoding, and callers in the default build.
- `.venv/bin/python tools/batch_match.py src/FILE.c` compiles once and checks the
  C functions in that file. Add `--guarded` to check drafts with assembly fallbacks.
- `tools/draft.py TU [FUNC]` m2c drafts into build/drafts/ (references, not source).
- `tools/casm.sh TU FUNC...` compact asm; `tools/strs.sh TU FUNC...` a function's own strings and
  referenced symbols (read these before writing asserts).
- `tools/tryv.py SRC FUNC OLD VARIANTS` try source variants (`tools/movegen.py` writes store-order
  variants); `tools/guard.py FILE TU FUNC "why"`.
- Permuter: `.venv/bin/python tools/permute_setup.py SRC FUNC`, then
  `tools/permute.sh FUNC -j6 --stop-on-zero` under `timeout`. Review the resulting C for semantic
  changes and flag any adopted permuter result in the handoff.
- To convert an assembly translation unit, add `hahig/NAME text` to `config/c_files.txt`, run
  `.venv/bin/python tools/split.py`, then run `.venv/bin/python configure.py --split`.

### Matching knowledge (details in notes/BUILD.md)
- Compiler ee-gcc 2.96 `-O2 -G0` with its own old assembler; Sony HiG library uses 2.9-991111.
- The engine calls helpers through `static inline` wrappers (hhVu0*): a stack address in an
  s-register or a missing copy usually means a wrapper is missing.
- Implicit-int functions (no return type, no `return`) are common; they block tail calls and change
  epilogue order.
- A callee defined in C earlier in the same file changes the caller's code (beq vs beql). Callers
  of guarded drafts can match in match.py and still fail the full build.
- Rodata: strings are emitted by their first C user in evaluation order; later asm users need
  config/undefined_syms.txt entries; when a first user stays asm, keep its INCLUDE_RODATA.
- Asserts: HH_ASSERTMSG-style expression macros; constant conditions need the statement form;
  cpp drops a space when stringizing a macro call (use a function for "!hhObjectIsDestroy( self )").
- A `lui` assembled as `lw` ("old-as bug" in older notes) came from modern glibc's `memcpy`.
  `tools/cc.sh` preloads `tools/shim/fwdcpy.so` to fix it, so new code does not need
  `__asm__(".align 3");`. See “The "old assembler bug" was our C library” in notes/BUILD.md.
- For hhprim only, `tools/cc.sh` passes `-G4` to the assembler. This emits the sole
  GP-relative load and its sqrt(2) literal in `.lit4`. The compiler still uses `-G0`.

## Where work stands (2026-12-22, BATTLE overlay)

- BATTLE.BIN (src/prog/battle) is complete at 2435/2435 functions and
  366032/366032 bytes. The main game, FREE, ENDING, MINI and TITLE are complete
  too. No permuter results were used in BATTLE.
- Five functions use exceptions the owner approved (notes/MATCH_AUDIT.md). See
  “BATTLE overlay” at the end of notes/BUILD.md for the source patterns, how to
  read gcc's loop dump and the scripts in tools/battle (removed since, see there).
- After header changes, a function that matched before can fail in the full
  build. See “Header order” in the same section.

## Where work stands (2026-12-21, FREE overlay)

- FREE.BIN (src/prog/free) is complete at 3218/3218 functions and
  495572/495572 bytes. ENDING, MINI and TITLE are complete.
  See “FREE at 3218 functions” in notes/BUILD.md for the approved EE-only
  register pin in fm3dctrl, “FREE at 3217 functions” for the scheduler log
  and notes/MATCH_AUDIT.md for the allowed exceptions.
- func_free_01F226C0 can stop matching after any header change. If the FREE
  build fails after pgen, run tools/declpos.py on it (same section).
- After header or prototype changes run `.venv/bin/python tools/pgen.py free`
  and `touch src/prog/free/*.c` before `tools/ok.sh`.

## Where work stands (2026-12-18, all guarded game functions matched)

- Game progress is 3782/3782 functions and 556092/556092 bytes (100%).
  See “Image-base padding” in notes/BUILD.md for the refreshed scan.
- See “Mesh block packets” and “Model draw callback” in notes/BUILD.md.
  The owner approved the empty register constraint in HahiGModelDraw.
  See “Allowed exceptions” in notes/MATCH_AUDIT.md for the three exceptions.

## Where work stands (2026-12-18, three functions left)

- Game progress is 3767/3771 functions (99.89%) and 545172/556108 bytes (98.03%).
  Three guarded functions (two in hhmodel, one in hhobject) and the image-base
  padding label remain.
- See “Motion file loader” in notes/BUILD.md for hhobjmot `func_001264E8` and
  how to read local declaration order from spill slots. See “Relation gatherer
  and two allowed exceptions” for the three matches before it.

## Where work stands (2026-12-18, plain source first)

- Game progress is 3763/3771 functions (99.79%) and 539776/556108 bytes (97.06%).
  Seven guarded functions and the image-base padding label remain. See “Face plate
  task and archive long names” in notes/BUILD.md for the latest two matches and
  for what blocks hhobject `func_001214E0` and memcard `func_001410F0`.
- hhfile `func_001151E0` uses a byte pointer found by decomp-permuter.
- Eight stalled drafts matched once rewritten as plain C instead of imitating
  the optimizer's output. Read “Plain source first: eight clean matches” in
  notes/BUILD.md before starting.

## Where work stands (2026-12-17, no exceptions; new ideas needed)

- Game progress is 3752/3771 functions (99.50%) and 527156/556108 bytes (94.79%).
- The no-hacks rule has three owner-approved exceptions listed under
  “Allowed exceptions” in notes/MATCH_AUDIT.md. Do not add others without asking.
- Plain respelling has stopped paying off: the close drafts differ only in
  compiler decisions (load order in sched, one pseudo's hard register,
  regmove or reorg copy placement, cse block boundaries). Read “No
  exceptions; the remaining work needs new ideas” in notes/BUILD.md before
  starting: per-unit flags (im matches with `-fno-cse-skip-blocks`), the
  exact compiler build, an instrumented compiler, original header shapes
  and a constrained search.

## Where work stands (2026-12-17, clean C matches)

- Game progress is 3752/3771 functions (99.50%) and 527156/556108 bytes (94.79%).
- See “Save slot picker and allocator priorities” in notes/BUILD.md: reading
  allocation priorities from the `-dl` dump, and leads for memcard, im and
  unk_1f6ac0 (each blocked only by a form the no-hacks rule excludes, or by an
  unknown control-flow shape).
- See “Light handler, BGM fade and battle sync test” in notes/BUILD.md for the
  three matches before that.
- See “Marker key scan and nine game matches” in notes/BUILD.md.
- See “Backward material texture walk” in notes/BUILD.md.
- See “Note track cursor advance” in notes/BUILD.md.
- See “Glyph drawing and IP editing” in notes/BUILD.md.
- See “Second desire adjustment flag” in notes/BUILD.md.
- See “Object pool sentinels” in notes/BUILD.md for the initializer.
- See “Particle packet writers” in notes/BUILD.md for both particle matches.
- See “Ten clean game matches” in notes/BUILD.md for the first ten recovered matches.
- The cleanup retained four clean matches and guarded 31 functions. See
  “Audited game code cleanup” in notes/BUILD.md and notes/MATCH_AUDIT.md.
- No hacks: do not match a function with inline asm (empty `__asm__` barriers,
  `register ... __asm__("$n")` pins, literal `nop`s) or dead or duplicated code.
  Earlier drafts of cpget `func_00155C10`, hhpartic `func_00139280` and
  `hh_particle_line_packet_create`, and hhtask `func_001354C0` had such
  matches. These were reverted.
- The desire update and save directory scan now match in plain C. MotionLink
  has a typed key and 29 differences. Both particle builders now match in C.
  See “Desire update and save directory scan” in notes/BUILD.md and the
  separate inventory of older workarounds in notes/MATCH_AUDIT.md.

## Where work stands (2026-12-16)

- Game progress is 3756/3771 functions (99.60%) and 527748/556108 bytes (94.90%).
  Two save routines match in C. Three handwritten crt0 routines are now source
  assembly. The remaining 15 entries include the image-base padding label.
  See “Save writer and EE startup” in notes/BUILD.md.

## Glyph index lookup

- Game progress is 3751/3771 functions (99.47%) and 526588/556108 bytes (94.69%).
  See “Glyph index lookup match” in notes/BUILD.md.

## Heap block allocation match

- Game progress is 3750/3771 functions (99.44%) and 526308/556108 bytes (94.64%).
  See “Heap block allocation match” in notes/BUILD.md.

## Heap create store order

- Game progress is 3749/3771 functions (99.42%) and 525228/556108 bytes (94.45%).
  See “Heap create store order” in notes/BUILD.md.

## Memory desire feed

- Game progress is 3748/3771 functions (99.39%) and 524912/556108 bytes (94.39%).
  See “Memory desire feed” in notes/BUILD.md.

## Heap initializer store schedule

- Game progress is 3747/3771 functions (99.36%) and 524392/556108 bytes (94.30%).
  See “Heap initializer store schedule” in notes/BUILD.md.

## AT adjustment event kind

- Game progress is 3746/3771 functions (99.34%) and 524148/556108 bytes (94.25%).
  See “AT adjustment event kind” in notes/BUILD.md.

## Font glyph expansion

- Game progress is 3745/3771 functions (99.31%) and 523952/556108 bytes (94.22%).
  See “Font glyph expansion” in notes/BUILD.md.

## Battle synchronization test

- Game progress is 3744/3771 functions (99.28%) and 523228/556108 bytes (94.09%).
  See “Battle synchronization test” in notes/BUILD.md.

## CD request dispatch

- Game progress is 3743/3771 functions (99.26%) and 522108/556108 bytes (93.89%).
  See “CD request dispatch” in notes/BUILD.md.

## Memory key sort

- Game progress is 3742/3771 functions (99.23%) and 521484/556108 bytes (93.77%).
  See “Memory key sort” in notes/BUILD.md.

## Object ordering table initialization

- Game progress is 3741/3771 functions (99.20%) and 520824/556108 bytes (93.66%).
  See “Object ordering table initialization” in notes/BUILD.md.

## Memory card flag accumulation

- Game progress is 3740/3771 functions (99.18%) and 520252/556108 bytes (93.55%).
  See “Memory card flag accumulation” in notes/BUILD.md.

## Text formatter

- Game progress is 3739/3771 functions (99.15%) and 519644/556108 bytes (93.44%).
  See “Text formatter” in notes/BUILD.md.

## Pad stick calculation

- Game progress is 3738/3771 functions (99.12%) and 518660/556108 bytes (93.27%).
  See “Pad stick calculation” in notes/BUILD.md.

## Draw chain depth sort

- Game progress is 3737/3771 functions (99.10%) and 518256/556108 bytes (93.19%).
  See “Draw chain depth sort” in notes/BUILD.md.

## Debug map model points

- Game progress is 3736/3771 functions (99.07%) and 517600/556108 bytes (93.08%).
  See “Debug map model points” in notes/BUILD.md.

## Debug pad controller phases

- Game progress is 3735/3771 functions (99.05%) and 516992/556108 bytes (92.97%).
  See “Debug pad controller phases” in notes/BUILD.md.

## Motion marker lookup

- Game progress is 3734/3771 functions (99.02%) and 516232/556108 bytes (92.83%).
  See “Motion marker lookup” in notes/BUILD.md.

## Pool chunk search

- Game progress is 3733/3771 functions (98.99%) and 515916/556108 bytes (92.77%).
  See “Pool chunk search” in notes/BUILD.md.

## Fade track playback

- Game progress is 3732/3771 functions (98.97%) and 515520/556108 bytes (92.70%).
  See “Fade track playback” in notes/BUILD.md.

## Archive filename lookup

- Game progress is 3731/3771 functions (98.94%) and 515152/556108 bytes (92.64%).
  See “Archive filename lookup” in notes/BUILD.md.

## Camera debug rectangle

- Game progress is 3730/3771 functions (98.91%) and 514756/556108 bytes (92.56%).
  See “Camera debug rectangle” in notes/BUILD.md.

## Sprite scale samples

- Game progress is 3729/3771 functions (98.89%) and 514172/556108 bytes (92.46%).
  See “Sprite scale samples” in notes/BUILD.md.

## Save slot picker

- Game progress is 3727/3771 functions (98.83%) and 512500/556108 bytes (92.16%).
  See “Save slot picker” in notes/BUILD.md.

## Heap block allocation

- Game progress is 3726/3771 functions (98.81%) and 511784/556108 bytes (92.03%).
  See “Heap block allocation” in notes/BUILD.md.

## Text event callbacks

- Game progress is 3725/3771 functions (98.78%) and 511516/556108 bytes (91.98%).
  See “Text event callbacks” in notes/BUILD.md.

## Word substitution table

- Game progress is 3724/3771 functions (98.75%) and 511156/556108 bytes (91.92%).
  See “Word substitution table” in notes/BUILD.md.

## Current motion note count

- Game progress is 3723/3771 functions (98.73%) and 510708/556108 bytes (91.84%).
  See “Current motion note count” in notes/BUILD.md.

## Memory card information retry

- Game progress is 3722/3771 functions (98.70%) and 510356/556108 bytes (91.77%).
  See “Memory card information retry” in notes/BUILD.md.

## Character value adjustment

- Game progress is 3721/3771 functions (98.67%) and 510092/556108 bytes (91.73%).
  See “Character value adjustment” in notes/BUILD.md.

## IM message display

- Game progress is 3720/3771 functions (98.65%) and 509908/556108 bytes (91.69%).
  See “IM message display” in notes/BUILD.md.

## Rotation key handler

- Game progress is 3719/3771 functions (98.62%) and 509700/556108 bytes (91.65%).
  See “Rotation key handler” in notes/BUILD.md.

## Note and float position tracks

- Game progress is 3718/3771 functions (98.59%) and 508892/556108 bytes (91.51%).
  See “Note and float position tracks” in notes/BUILD.md.

## Material texture keys

- Game progress is 3716/3771 functions (98.54%) and 507812/556108 bytes (91.32%).
  See “Material texture keys” in notes/BUILD.md.

## Host transfers

- Game progress is 3715/3771 functions (98.51%) and 507520/556108 bytes (91.26%).
  See “Host transfers” in notes/BUILD.md.

## Object destruction and IP address editing

- Game progress is 3713/3771 functions (98.46%) and 507116/556108 bytes (91.19%).
  See “Object destruction and IP address editing” in notes/BUILD.md.

## Light message handler

- Game progress is 3711/3771 functions (98.41%) and 505952/556108 bytes (90.98%).
  The light message handler matches. See “Light message handler” in notes/BUILD.md.

## Face plate animation

- Game progress is 3710/3771 functions (98.38%) and 505496/556108 bytes (90.90%).
  The face plate animation matches with an R5900 register declaration for
  the zoom height. See “Face plate animation” in notes/BUILD.md.

## Character accessors

- Game progress is 3709/3771 functions (98.36%) and 503772/556108 bytes (90.59%).
  Both desire updates now match after moving the start of cpget to 0x152BC8.
  See “Character accessors and desire updates” in notes/BUILD.md.

## Sound dispatcher

- Game progress is 3707/3771 functions (98.30%) and 503160/556108 bytes (90.48%).
  The sound command dispatcher matches. See “Sound command dispatcher” in
  notes/BUILD.md for the register allocation and semaphore symbol.

## Session 50

- Game progress is 3706/3771 functions (98.28%) and 501516/556108 bytes (90.18%).
  The guarded save directory scan now has the original 197 instructions, with
  72 raw differences down from 114. It agrees with the original in 2,190
  instruction-interpreter cases. See notes/BUILD.md, session 50.

## Session 49

- Game progress is 3706/3771 functions (98.28%) and 501516/556108 bytes (90.18%).
  The guarded mesh block packet builder now compiles to 854 of 873 instructions.
  Precompute the VIF unpack counts. The aligned disassembly difference count
  dropped from 413 to 378, with packet output validated in 3,840 cases. See
  notes/BUILD.md, session 49.

## Session 48

- Game progress is 3706/3771 functions (98.28%) and 501516/556108 bytes (90.18%).
  The model mesh loader matches. Keep the material table base separate from
  its loop cursor and share one allocation local between both paths. See
  notes/BUILD.md, session 48.

## Session 47

- Game progress is 3705/3771 functions (98.25%) and 500912/556108 bytes (90.07%).
  The guarded sound command dispatcher is down from nine to three differences
  in the function matcher. A trial link differed in six ROM bytes across the
  four instructions that hold and use two swapped address registers. See
  notes/BUILD.md, session 47.

## Session 46

- Game progress is 3705/3771 functions (98.25%) and 500912/556108 bytes (90.07%).
  The guarded glyph rasterizer now compiles to the original 181 instructions,
  with 44 differences down from 79. The instruction interpreter agreed on 302
  cases. See notes/BUILD.md, session 46.

## Session 45

- Game progress is 3705/3771 functions (98.25%) and 500912/556108 bytes (90.07%).
  The save-date handler matches with named halfword fields. The guarded mesh
  block packet builder now compiles to 846 of 873 instructions and has been
  checked against the original on 3,840 packet cases. See notes/BUILD.md,
  session 45.

## Session 44

- Game progress is 3704/3771 functions (98.22%) and 500696/556108 bytes (90.04%).
  The guarded CD read state machine is down from 123 to 102 raw differences.
  See notes/BUILD.md, session 44.

## Session 43

- Game progress is 3704/3771 functions (98.22%) and 500696/556108 bytes (90.04%).
  The guarded heap allocator is down from 45 to 41 differing instructions.
  See notes/BUILD.md, session 43.

## Session 42

- Game progress is 3704/3771 functions (98.22%) and 500696/556108 bytes (90.04%).
  The display packet initializer `func_00142210` matches. Copy the destination
  pointer into a second local for the last two blur packets. See notes/BUILD.md,
  session 42.

## Session 41

- Game progress is 3703/3771 functions (98.20%) and 500272/556108 bytes (89.96%).
  The guarded fade track, object initializer and heap initializer are down to
  22, nine and ten differences respectively. See notes/BUILD.md, session 41.

## Session 40

- Game progress is 3703/3771 functions (98.20%) and 500272/556108 bytes (89.96%).
  The line-particle packet draft is down to 148 differing instructions. Keep
  the trail size in a local for each block and index emitter points by frame
  buffer and trail point. See notes/BUILD.md, session 40.

## Session 39

- Game progress is 3703/3771 functions (98.20%) and 500272/556108 bytes (89.96%).
  In the guarded save date handler, only the placement of the weekday clear
  differs after aligning instructions. See notes/BUILD.md, session 39.

## Session 38

- Game progress is 3703/3771 functions (98.20%) and 500272/556108 bytes (89.96%).
  The profiler meter now matches. Use one elapsed-time local for the two time
  bars and copy the GPU frame count into the box counter after the rectangle
  call. See notes/BUILD.md, session 38.

## Session 37

- Game progress is 3702/3771 functions (98.17%) and 498708/556108 bytes (89.68%).
  The guarded profiler meter now has the original size and differs by 36
  instructions, down from 282. See notes/BUILD.md, session 37.

## Session 36

- Game progress is 3702/3771 functions (98.17%) and 498708/556108 bytes (89.68%).
  The model light slot setter matches. Its per-slot parameter field is a union
  member, which preserves the pointer and parameter store order. See session 36
  in notes/BUILD.md.

## Session 35

- Game progress is 3701/3771 functions (98.14%) and 498564/556108 bytes (89.65%).
  The guarded heap initializer differs by 12 instructions, down from 32.
  The CD read state machine is two instructions short of the original.
  See notes/BUILD.md, session 35.

## Session 34

- Game progress is 3701/3771 functions (98.14%) and 498564/556108 bytes (89.65%).
  The guarded memory sorter in unk_206778 now has the original size and differs
  by 44 instructions in match.py, down from 154. See notes/BUILD.md, session 34.

## Session 33

- Game progress is 3701/3771 functions (98.14%) and 498564/556108 bytes (89.65%).
  The guarded cpget relation gatherer now differs by 484 instructions in match.py,
  down from 533. The final limit loop advances two pointers and counts down.
  See notes/BUILD.md, session 33.

## Session 32

- Game progress is 3701/3771 functions (98.14%) and 498564/556108 bytes (89.65%).
  The choice dialog initializer now matches. 70 game functions remain.
- The slot state enum gives the original store and arrow-table load order.
  See notes/BUILD.md, session 32.

## Session 31

- Game progress is 3700/3771 functions (98.12%) and 498304/556108 bytes (89.61%).
  The number-input loop in unk_206028 now matches. 71 game functions remain.
- In func_0014F758, load the slot array base, set redraw to 1, then compute
  the indexed slot and load the editor state. See notes/BUILD.md, session 31.

## Session 28

- Game progress is 3699/3771 functions (98.09%) and 497780/556108 bytes (89.51%).
  The guarded directory scan now uses a typed view at D_0031E7E0. It differs by
  112 instructions in match.py, down from 152.
- With the directory scan still in assembly, the C save writer changes one
  branch byte in a full ROM comparison. Save writer and scan both retain their
  fallbacks. See notes/BUILD.md, session 28.

## Session 27

- Game progress is 3699/3771 functions (98.09%) and 497780/556108 bytes (89.51%).
  hhobject func_00120E50 has the original size and differs by two adjacent
  instructions. Its assembly fallback remains in use.
- In saveload func_0017D388, using D_0031E7E0 as the base for directory names,
  file entries and slot info reproduces the first calls in the loop. The slot
  updates and error branches still differ. See notes/BUILD.md, session 27.

## Session 26

- Game progress is 3699/3771 functions (98.09%) and 497780/556108 bytes (89.51%).
  The event script loader and the message expansion loop match. 72 functions remain.
- The loader's debug call takes one argument. Reuse the existing "event/" and
  ".EVS" strings to keep the jump table in place. See notes/BUILD.md, session 26.

## Session 25

- Game progress is 3697/3771 functions (98.04%) and 496592/556108 bytes (89.30%).
  The unrolled memory gatherer in cpget matches. 74 game functions remain.
- For func_00153148, read the age table selector before the rank loop. Update the
  list, read the kind weight, then increment the count. Reuse the score temporary
  for the weighted total. See notes/BUILD.md, session 25.

## Session 23

- Game progress is 3696/3771 functions (98.01%) and 494632/556108 bytes (88.95%).
  All six remaining hhprim packet writers matched. 75 game functions remain.
- The static GIF tags use unsigned long long while the packet stores use
  unsigned long. Both types are 64-bit on EE, and GCC schedules their accesses
  differently. See notes/BUILD.md, session 23. No decomp-permuter results adopted.

## Session 22

- Game progress is 3690/3771 functions (97.85%) and 489760/556108 bytes (88.07%).
  81 functions remain. Seven hhprim packet writers now match.
- Use a local HLTagWord for NLOOP and indexed packet writes for Gouraud vertices.
  Reading both GIF tag words before storing either matched hhPrimAddFTri. The same
  change leaves five scheduling differences each in hhPrimAddFRect and hhPrimAddFLine.
  See notes/BUILD.md, session 22. No decomp-permuter results adopted.

## Session 21

- `tools/progress.py` reports 3683/3771 game functions in C (97.67%) and 485712/556108
  bytes (87.34%). 88 game functions remain. All character viewer functions in
  unk_211d50 now match, including stick movement, character reset and free camera.
- hhfade `func_001379F8` is down to 33 differences. The 10-byte stride is kept in
  s3 across the frame calls. Key pointer registers and reload order still differ.
  See notes/BUILD.md, session 21. No decomp-permuter results adopted.

## Session 20

- `tools/progress.py` reports 3680/3771 game functions in C (97.59%) and 483880/556108
  bytes (87.01%). Matched adpcm `func_00141BA0` and the main loop in cdfile
  `func_00106950`. 91 game functions remain.
- The memory card test `func_00100F48` dropped from 70 differences to two at 0x1010D8.
  It stays guarded. The guarded model draw now uses the shared TexInfo layout and the
  texture upload wrapper returns its status. See notes/BUILD.md, session 20.
- No decomp-permuter results adopted this session.

## Session 19

- `tools/progress.py` reports 3678/3771 game functions in C (97.53%) and 482904/556108
  bytes (86.84%). Matched movie playback, the image viewer's archive callback, GS slot
  allocation, the texture file parser, face plate cross-fades, the option screen
  constructor and both Gouraud rectangle handlers. 93 game functions remain.
- When changing store order alone fails, check the types of the fields being accessed.
  ee-gcc gives enums their own alias sets. This solved faceplt, option and both
  unk_204880 rectangles. Pointer types solved gsbuf and hhtex. See notes/BUILD.md,
  session 19 for the field names and loop patterns.
- hhmodel `func_0011E130` now differs only in the final two stores and stays guarded.
  The call audit reports one known false positive in `func_00103888`.
  No new decomp-permuter results adopted. hhtex keeps the earlier `rec->id` local.

## Session 18

- `tools/progress.py` reports 3670/3771 game functions in C (97.32%) and 477152/556108
  bytes (85.80%). Matched hhobjmot `func_00127920`, hhprim `func_0012A5F0`, unk_2060e8
  `func_0014FAF8` and `func_0014FB68`, and hhfont `func_001173B8`.
- hhprim now starts at 0x12A5C8. The easing functions inline only the inner test and
  arithmetic. The light colour track reads red and green as an unsigned halfword and
  passes it to a signed short parameter. The message handler `func_001176C0` now shares
  the extraction but still differs in register allocation. See notes/BUILD.md, session 18.
- No new decomp-permuter results adopted. The motion builder keeps session 17's
  permuter-derived clip store first.

## Session 17

- `tools/progress.py` reports 3665/3771 game functions in C (97.19%) and 475896/556108 bytes
  (85.58%) (two memfind case labels no longer counted; hhpartic's hand-written context
  switch is now source asm). Matched late in session 17: gmsave `func_00159DA8` (the
  argument copied into a local after the first call), kanoh `func_001049A0` (a sweep of
  its five pad tests' order); closer: unk_2060e8's ease functions (2 each), unk_204880
  `func_00145E00` (6). Also in session 17: sound `func_0010DEC0` 58 to 17 (a goto
  loop: an unaligned loop top means no loop notes; a dead store keeps case 0 its own
  node), saveload `func_0017D388` 89, option `func_0017B4C8` 2. Leads: unk_211668
  `func_00184710` (loop.c moves an exit block; notes/BUILD.md, end). What remains, by diff
  and blocker: notes/BUILD.md, "Remaining work" (session 16) and "Session 17".
- The `&sym + 4` split is solved: the original had an array where we had named fields.
  Fields are laid out in 16-byte units plus a remainder that gcc folds into the base, so
  `int spr[3]` indexed by an enum gives `sym + 4` in a register where three named fields do
  not. This matched saveload's seven slot helpers and unk_205238 `func_00148FD0`. Look for
  it wherever the original keeps `sym + 4/8/0xC` in a register (notes/BUILD.md, session 17).
- hhobject `hh_object_free` matches with a `void` asm-label alias of the assert reporter
  (permuter find), and `func_00121DD0` with it. saveload `func_0017EA40`/`func_0017EF98`
  still wait for `func_0017D388` (now 119): an `extern inline` stub cannot make the call
  nothrow (2.96 ignores `noinline` and `nothrow`).
- New: `tools/audit_calls.py` compares each guarded draft's calls and constant arguments
  with the original. Run it after big changes; its first run found real bugs in cpget
  `func_00155C10` (a five-call sum gcc reorders), hhobject `hh_object_get_by_handle`
  (calls made in each arm) and saveload `func_0017D388` (an indexed loop, 139 to 119).
- SDK: config/symbol_addrs.txt names 155 SDK functions (from the extern comments) and
  the soft-double helpers. libc names stay `func_` names in C (gcc 2.96 builtins) and are
  aliased in config/undefined_syms.txt. The rest of the SDK (about 960 functions) is
  unnamed.
- Permuter result adopted in session 17: hhobject `hh_object_free` (the reporter declared
  `void`). Rejected: unk_209790 `func_00162210` (sets `who` early: a semantic change),
  unk_205238 and hhmem `hhMemPoolAlloc` (uninitialized pointers). Tried without success:
  text `func_001474A8` (layouts and spellings), hhmodel `func_0011E130`, unk_2040b0's
  prologues, evseq `func_00170390`'s no-op store forms.

## Session 16

- `tools/progress.py` reports 3651/3773 game functions in C (96.77%) and 472328/556196 bytes
  (84.92%). Guarded drafts do not count there. It now counts definitions whose body is a
  macro call (hhcamera's tracks). hhprofil `func_0012E7B0` matched once re-tested in the
  full build. What remains, by diff and by blocker: notes/BUILD.md, "Remaining work".
- Latest in session 16: hhtext `hhTextPuts` matches as a goto loop. A hoisted constant
  copied into both predecessors of a loop is gcse's PRE, so the original had no loop notes.
  Goto loops with the test at the bottom also give the original's unreduced indexes
  (unk_205238 `func_00148FD0` 35 to 7, text `func_001477F8` 61 to 33), and a compound
  `for` condition gives jump.c's peeled first pass. Closer: hhmem `hhMemPoolAlloc` (26 to
  18, the new chunk in a local). Permuter: text `func_001477F8`'s fresh `&e[k]` for the
  stores (a lead), hhobject `hhObjectNoteCurrentCountGet`'s `motion = self->motion;` at
  the loop top (37 to 28); unk_205238's and hhmem `hhMemPoolAlloc`'s results read an
  uninitialized pointer (rejected). Where the
  original hoists other things in the same loop, a goto loop gets worse (hhpartic
  `func_00139280`, unk_1f6ac0 `func_001018C8`). notes/BUILD.md, end.
- Latest in session 16: hhobjmot `func_00124F50`, unk_204950 `func_00146628`, hhfile
  `func_00114050`/`func_00114C88`/`func_00115370` and memstr `func_0015E260` match. The
  patterns (notes/BUILD.md, end): an inline function keeps each `+ 0x8000` as the original's
  assembler-expanded add (also closer: unk_211d50 `func_00188A98`, hhpartic's updates); a
  loop continuing another's index wants its own variable (`for (j = i; ...)`); an address
  the original computes before a call is taken into a pointer before it (`p = &tbl[i];
  call(); *p = v;`, also text `func_001474A8`, memstr's range bounds); gotos give the
  original's block order (hhfile `func_00115370`, hhfont `func_00116068`, gmsave
  `func_00159DA8`); per-case local pointers leave a loop unreduced. After matching hhfile
  `func_00114C88`, the full build needed `__asm__(".align 3");` before `func_00115078`.
  Permuter results adopted: hhfont `func_00116068` (`do { } while (0)` before a `break`),
  memstr `func_0015E260` (the age table read into `tbl` first). Rejected: hhmodel
  `func_0011A968` (volatile hacks).
- Latest in session 16: a store made directly through a union member has alias set 0 and
  keeps its source position; the original often moves it. Storing through a typed pointer
  matched hhtext `func_00131858` (`*(int *)&td->col = ...`) and gmmemory `func_00151380`
  (`*(unsigned short *)&m->u.b.tag = tag;`). The reverse also helps: pointers kept in `int`
  fields alias every `int` load (evseq `func_00170390`'s fields are now `void *`, 21 to 15,
  with a permuter no-op store for its cross-jump), and an `int` store keeps a pointer store
  last (hhobject `func_00122088`, 43 to 14). kanoh `func_00104EB8` 6 to 4, hhobjmot
  `func_00127920` 24 to 5 (frame halves cleared as shorts). `*(T *)&p->x` also drops a
  plain field's in-struct flag (malloc `func_0014A328` lead, 32 to 22); a sweep of that cast
  over all guards found nothing else. The `&sym + 4` split is a cse choice, not expansion
  (notes/BUILD.md, end).
- Latest in session 16: unk_20d4a0's wipes (`func_0016A548`/`func_0016A708`) match: both
  drafts had wrong call arguments (the left wipe's texture x is the current width, the right
  wipe's middle case uses 0x1C0, a slip in the game). Read a draft's call arguments against
  the asm before anything else: wrong values also stop cross-jumping. Permuter matches:
  unk_2040b0 `func_00142A80` (pointers to q[20] and q[27] set the strength-reduction base),
  hhmem `hhMemReduce` (the parameter renamed and copied into `adi`), hhobject
  `func_001214E0` (an empty do-while stops the tail call; a no-op `D_002BF2E8 = D_002BF2E8;`
  that gcc deletes picks the register). Closer: malloc `func_0014A328` (37 to 32). Open:
  evseq `func_00170390` (its calls cross-jump into case 8's tail, not case 9's; where
  `default` sits does not matter), unk_204670 `func_00144D08` (the original keeps the limit
  99 in a register; `long` does not unfold it), hhcamera `func_00113200` (the original keeps
  a second, redundant `flags |= 0x440000`).
- Latest in session 16: hhcamera's FOV and roll track evaluators (`func_00111740`/`func_00111878`)
  match with hhobjmot's key-seek shape and the `int`/`part` frame union: the seek sweep had
  missed this file. im `func_001691E0` matches (the quotient in its own variable, assigned to
  the result in each branch: the hhfile `func_001143F0` pattern). Closer: unk_2060e8's ease
  out (two `return`s give the two exits), unk_2040b0 `func_00142A80` (registers match; the
  original addresses the stores from a pointer at the last field). Found: gmsave
  `func_0015A128`'s early `d.wday` store is not an alias effect (an argument pointer never
  aliases the frame); memcard `func_001410F0` reloads both results after the retry message
  (not `volatile`); hhfade `func_001379F8` keeps its 10-byte stride in a register (a `long`
  stride gets closer by one count, not the other). hhmem `hhMemReduce`'s guard compares the
  `__FILE__` assert form: test it with the default macro (the original's store order still
  differs).
- Latest in session 16: hhmodel `hhModelLightAssign` (a `float *` walk with the other slots
  copied as `void *`: a same-type load waits for the stores), hhtex `hhTextureLoadFromFile`
  (permuter: the assert's line number in a variable), hhpartic `hh_particle_init` (store
  order and a hoisted copy of the loop bound), unk_1f6ea0 `func_00102FF0` (store-order
  sweep; its strings and jump table now come from C) and hhfile `func_001143F0` (the result
  in a new variable copied from the argument only in one branch: the other test then reads
  the incoming register). `tools/permute_setup.py` used to strip inline helpers' bodies
  (wrappers compiled as calls) and to emit implicit-int prototypes the permuter cannot
  parse: permuter runs before 8fced7c/121fccb on such files are worth repeating.
  `do { } while (0)` raises allocation priority of what it encloses, and the `&sym + 4`
  split comes from 16-byte field-offset units (notes/BUILD.md, end). The near-miss scan's
  1-4 diff entries in hhfade, cpget and hhobjmot are unguarded functions shifted by
  guarded drafts in the NON_MATCHING build, not real near misses. Still open: hhfont
  `func_001173B8`/`func_001176C0` (bitfield extraction; 384k permuter iterations found
  nothing), saveload's slot helpers, unk_204880 `func_00145C78`. Then unk_142090
  `func_00142430` (permuter: `func_001B9A70` is the SDK's `__fixunssfdi` and returns
  `unsigned long`). Permuter runs with nothing usable: option `func_0017B4C8`, unk_2043c0
  `func_001443C0`, faceplt `func_00164978`, cpget `func_00156FD8`, hhprim `hhPrimAddFLines`,
  unk_209790 `func_00162210`. unk_1f6ea0 `func_00103888`: a `t = 1` set first helps (27 to
  21 aligned) but no order of the six stores loads `cid` early enough.
- Last in session 16: hhobjmot's handlers and callbacks. Matched func_00125F08, func_00125A28,
  func_00128FB0, func_00129078 (the first call takes `self`: check call arguments before
  register shuffling) and hhObjectMotionMarkerCurrentIndexGet (loop-test reads through
  `self->motion` give the original's hoisted reloads). Closer: func_00125760 (5),
  func_00124128 (10), hhObjectMotionMarkerIndexGet (21), func_00127920 (23; a store's type
  decides which loads cse keeps). Then func_00124298/124458/124518 (the seek's back-loop
  cursor store is plain, not through the union) and kanoh func_00104B30 (code after a
  `while (1)` moved out of the loop). notes/BUILD.md, end. Still open in hhobjmot:
  func_001248F8 (27), func_00124F50 (23: the original adds 0x8000 as a real constant).
  Tried without success this time: gmmemory func_00151380, hhtex func_0012FF90 (store
  sweeps), kanoh func_00104EB8, unk_2040b0's prologues, unk_211d50 func_00186F40,
  unk_2060e8 func_0014FB68, gmsave func_00159DA8 (the original's loop hoists less).
- Latest in session 16: the key seek is solved. Every copy (hhfont, hhsprite, hhfade,
  hhobject's handlers, hhmodel, hhtask's MotionLink, hhpartic) matches with one shape
  (notes/BUILD.md, end; `hh_object_motion_seek` in hhobjmot.c). The motion track handlers
  0x124120..0x1264E8 moved from hhobject.c to hhobjmot.c: their calls into hhobject.c are
  not nothrow in the original (test a lone beq/beql difference after calls with
  asm-label aliases). gcc's cse hashes a symbol by its name's address, so where a global
  is first declared can split a later function's absolute address in the full build only:
  declare such globals at the top of the file (this freed hhobjmot `func_00127320`).
  Closest remaining: hhfont `func_001173B8` (2, a bitfield extraction form), hhmodel
  `func_0011A968` (12), hhtask `func_001354C0` (35).
- Latest in session 16: the key-seek back branch is solved. The original's `beq` slot holds
  `q = k`, a copy made before the seek-back test (`q = k; if (frame < k->frame) { do { p =
  q - 1; q = p; } while (...); ... }`); it was never a prediction effect. The forward loop's
  `f`/`clip` copies are loop.c hoisting the loop test's loads (`((short *)&m->frame)[1]`)
  with a plain cursor store. hhfont `func_001172E8`, hhsprite's two, hhfade's two and
  hhtask `func_001356C8` drop to 16-27; hhobject's shared seek inline takes the guarded
  track handlers from 2399 to 1957 differences, hhmodel's from 132 to 112. What still
  differs everywhere: the original copies the clip pointer and reloads `clip->end` each
  pass; ours hoists `clip->end` (or, with `m->clip->end`, global alloc merges the copies).
  notes/BUILD.md, end. Also matched: hhtex `func_00130518`, unk_1f6ea0 `func_00102338`
  (counter variables), hhtext `hhTextLinkTexAdd` (`*(int *)&td->col`, permuter) and
  unk_206560 `func_001511F0` (each y in its own statement, from a permuter lead).
  unk_2060e8's ease functions are closer drafts (a by-value inline gives the parameter
  copies).
- Last in session 16: unk_204670 `func_00145498`, unk_211480 `func_001830A0` and face
  `func_00163098` (the `(&tbl[i])->field` slot spelling), memstr `func_0015E7A8` (each address
  sum in its own statement), cpget `func_001559A0` (index read into a variable), hhfile's
  extension scans (a `while (1)` loop that loop.c leaves alone), im `func_00169070` (an
  argument read into a variable before the tests) and unk_203360 `func_0013DDC0` (two
  functions copy from one named constant: gcc never shares an anonymous initializer, and
  the full build shows it only as later strings shifted). Closer drafts: unk_2043c0
  `func_001443C0` (5, a zero variable gives the xori) and unk_206560 `func_001511F0` (29).
  notes/BUILD.md, end. The near-miss list (`tools/batch_match.py`, sorted by diff) now starts
  with cpget `func_00156FD8`, faceplt `func_00164978`, hhtex `func_0012FF90` and option
  `func_0017B4C8` (2 each; a full single-move store sweep found nothing for the last two).
  Tried without success: hhobject `hh_object_free` (a line-first assert macro breaks 13 other
  functions), unk_206028 `func_0014F758`, faceplt `func_00163CE0`, unk_209790
  `func_00162210`, kanoh `func_001049A0`.
- Latest in session 16: higdma's nine chunk-tag functions and hig `func_00109490` match. The
  chain pointers are read through `union PktBufRef { PktBuf *p; }`, which puts the load in
  alias set 0 so it waits for every store (notes/BUILD.md, end). Try that wherever the
  original loads a global later than ours with only stores of other types in between.
  unk_2050c8 `func_00148D98` matched by writing `(&my.tbl.cb[i])->field` (permuter). That is
  one case of the `&sym + N` base split; unk_205238 and saveload's helpers are still open.
  Also matched: gmsave `func_0015ACB0` (a by-value weekday inline), sound `func_0010F278`
  (the address in its own variable).
- Later in session 16: soundbgm `func_00110B90`, evseq `func_00170680` and unk_211668
  `func_00185038` match. evseq's file now starts at 0x16D9A8 (the script helpers moved from
  restore.c; config/manual_tus.txt): a function compiled earlier in the same file is nothrow,
  and calls to it carry a `REG_EH_REGION 0` note that changes delay-slot filling (the old
  "callee defined earlier flips beq/beql" rule; notes/BUILD.md, end). A lone branch-likely
  difference next to a call is worth a stub-definition test. hhobjmot `func_00127320` matches
  in match.py with a permuter `&motion` store but stays guarded: in the default build it makes
  gcc split D_002C0230's address in the later `func_0012A508`.
- Also matched late in session 16: texture's two upload loops (`func_001095A8(q, 1); q++;`
  rather than `q++` inside the call), hhobject `func_00121888`, hhprofil `func_0012E208` and
  the samples `func_0013D958`/`func_0013E780`. To stop a final tail call, prefer
  `{ void *no_sibcall_ = &local; }` (GM_NO_SIBCALL) to `do { } while (0)`: the loop form also
  changes scheduling. The `hhQuatToEuler` wrapper now takes its argument's address.
- End of session 16: soundstr `func_00111488`, evseq `func_00170F30`/`func_00171020`/
  `func_0016F780`, hig `func_00108E58`, unk_142090 `func_001426F8`, unk_20e0a0
  `func_001764D0` and adpcm `func_00141E98`/`func_00141F98` match. Most were callee
  declarations: a wrong return type (`void` vs `int`, either way) or arguments that were only
  leftover registers (evseq's `func_0016DB08()` takes none). The rest: an indexed `dst[i]`
  in a counting loop, one statement per arithmetic step, the size rounding inside its
  branch. notes/BUILD.md, end. Scratch scripts that flip each callee's return type over all
  guards found four of these; worth re-running after big changes. im's other-persons mask is
  a shared inline (`ImOthers`).
- Session 16 matched hhprim's draw callback `func_0012A8B8` and drafted (guarded) the hhprim
  packet writers, the motion tracks of hhmodel, hhfont and hhtask's MotionLink, the profiler
  meter (hhprofil), both particle updates (hhpartic, with the emitter layout), cpget's
  second relation rule set and hhobjmot's bounding circle. Every game function now has C
  (matching or a guarded draft).
- It then matched the closest guarded drafts (fcimfunc, gmsave, unk_2063f0 x2, hhobject x2,
  unk_204950, adpcm, hhmodel's light setters, unk_20e0a0's message command, gsprim, hhfade,
  gmbtlmap, unk_205c98, cpget, malloc x2, text x3, unk_20c498, saveload's card check,
  unk_142090, hhtask's free list, restore, unk_209790's control-code copy). The patterns are at the end of
  notes/BUILD.md (switch range checks, a label before `return;`, an ignored extra argument,
  unfolded `long` constants, pair-field reads). The key-seek back loop turned out to be
  loop.c `load_mems` (notes/BUILD.md, "Key-seek back loop"): the main open lead. Next:
  continue down the near-miss list (`tools/batch_match.py` over the files with guards,
  sorted by diff). Tried without success so far, by hand and with the permuter: cpget
  `func_00156AB8` (target-filled delay slot), `func_00156FD8`/`func_00156ED8`, hhfile
  `func_00113D48`/`func_00115370`, hhobject `func_00120E50`, im `func_00169070`, unk_20d4a0
  `func_0016A548`, unk_203548's scale flag, memstr `func_0015E260`, unk_211668
  `func_00184710` (error block placement), hhobjmot `func_00129ED0` (the lo_sum is used
  once, so loop.c does not hoist it), unk_142090 `func_001426F8` (the permuter's zero does
  not reproduce in the real file), face `func_00163098`, faceplt `func_00164978` (no store
  order of the eight stores), unk_209240 `func_00161070`.
- When the full build fails after a function matched in match.py, `cmp -l build/eva2.rom
  build/eva2.z` shows where; a later `lui` turned into `lw`/`lh` is the old-as bug: add
  `__asm__(".align 3");` before the function holding it (and again if it moves on).
- hhobjmot `func_0012A5F0` differs only in its `%gp_rel` load of D_00215780. A `.sdata`
  section attribute makes gcc treat it as small data, but the assembler at -G0 still expands
  it with `lui`. An inline `.word` load disturbs register allocation.
- Branch prediction findings (REG_BR_PROB, reorg) are in notes/BUILD.md, session 16.
- Improved but still guarded: evseq `func_00170F30`/`func_00171020` (switch form, 3 and 10),
  unk_209790 `func_00162210` (3), unk_2043c0 `func_001443C0` (5 with `txt = D_002C9FE0;
  return txt;`), hhfile `func_00113DC0` (13 with a `while (1)` loop, not committed).
  Reordering local declarations (a scratch sweep) changed nothing for the first 16
  register-note guards it tried.
- Permuter results adopted in session 16: soundbgm `func_00110B90` (`st++; st--;`), unk_211668
  `func_00185038` (a redundant test with equal arms), hhprim `func_0012A8B8` (`func_001095A8` declared as
  returning `int`), fcimfunc `func_0015C280` (`do { sign = w->sign; } while (0)`), hhobject
  `func_00122FA0` (`o = self` before the group link), unk_2050c8 `func_00148D98` (the
`(&slot[i])->` spelling), unk_204950 `func_001465A8` (the
  `ImgSizes` pointer), adpcm `func_00141F20` (mask inside the test), hhobject `func_00122BA0`
  (the id built in two statements), unk_205c98 `func_0014C408` (the slot pointer loaded in a
  `do { } while (0)`), cpget `func_00156560` (`long zero = 0;` and `r > (int)zero`), malloc
  `func_0014AF30` (declaration order), text `func_00147E38` (`int z = 0; do { ... } while
  (z);`), cpget `func_001559A0` (`k = id[N]; r->p0[k] = ...`), hhtext `hhTextLinkTexAdd`
  (the colour copied as `*(int *)&td->col`), unk_206560 `func_001511F0` (the last call's
  values split into statements; the clean form is by hand). Later: hhtext `func_00133898` (the
  first tangent difference computed first), hhfont `func_001172E8` (`do { next = nx; t = s +
  1; } while (0);` in the seek loop, now in every key seek), hhsprite `func_0012F7D8` (the
  `short` temporary for the next frame and `motion->clip->end`, a lead). Later: hhtex
  `hhTextureLoadFromFile` (`line = 503;` before the last test, used by the assert),
  unk_142090 `func_00142430` (`func_001B9A70` declared `unsigned long`, its true type).

## Session 15

- `tools/progress.py` reports 3522/3773 game functions in C (93.35%) and 429308/556196 bytes
  (77.19%).
- Session 15 drafted hhobject's motion track handlers (position, rotation, scale, alpha,
  parent, Bezier and float tracks; func_001245C8 matches) and hhprim's fan/line writers.
  Key-seek findings (notes/BUILD.md, end): the cursor store goes through a union (alias set
  0), the second frame read is spelled differently, the forward loop is an inline, and
  unaligned key floats are read with `__builtin_memcpy`. The seek-back branch prediction is
  still unsolved.
- Permuter results adopted in session 15: unk_20e900 `func_00178538` (one unsigned register
  for both tests).

## Session 14

- `tools/progress.py` reports 3489/3773 game functions in C (92.47%) and 413716/556196 bytes
  (74.38%). (It used to miss implicit-int definitions, functions returning array pointers,
  the definition after an empty-bodied one, and functions named in config/symbol_addrs.txt;
  earlier sessions' figures are low by about 100 functions.)
- Session 14 converted soundse, option, restore and unk_20e0a0 (the event-script commands).
  No game unit is all assembly. What is left: the guarded drafts and INCLUDE_ASM functions
  inside C units, hhprim's packet writers first (notes/BUILD.md, sessions 13 and 14).
- After editing a header, `touch` the sources that include it: ninja does not track headers.
- Permuter result adopted in session 14: unk_20e0a0 `func_001713D8`.

## Session 13

- `tools/progress.py` reports 2927/3773 game functions in C (77.58%) and 362140/556196 bytes
  (65.11%).
- Session 13 converted the rest of the low engine block (kanoh through soundstr) and hhprim.
  No unit is assembly any more: the remaining work is guarded drafts and INCLUDE_ASM functions
  inside C units, hhprim's packet writers first (see notes/BUILD.md, session 13: inline
  definitions emit their strings and GIF tags, decision trees, goto loops, print arguments).
- Permuter result adopted in session 13: soundstr `func_001110D0` (store order).

## Earlier sessions

- `tools/progress.py` reports 2648/3773 game functions in C (70.18%) and 321752/556196 bytes
  (57.85%).
- Session 12 started the low engine block: unk_1f6300 (main, restart), unk_1f6410 (sample
  menu), unk_1f6ac0 (debug programs, the game's main task) and unk_1f6ea0 (event tests). The
  next asm unit is kanoh (0x104178), then debug, pad, cdfile, cddir, pcfile, hig, higdma,
  dbbuf, texture, gsmem, gsbuf, misc, sound, soundbgm, soundstr and hhprim. Notes:
  notes/BUILD.md, session 12 (functions hidden after endless loops, rodata ordering, the
  or-chain range fold, store-order guards).
- Session 12 adopted no permuter results.

- `tools/progress.py` reports 2595/3773 game functions in C (68.78%) and 309788/556196 bytes
  (55.70%).
- Session 11 converted unk_211668 (stream player), unk_211b08 (model viewer), chara,
  unk_211d50 (character viewer), unk_212260 (sequence editor) and unk_212380 (an ee-gcc
  2.9-991111 table lookup). All game units from hahig onward are C or mixed; the remaining
  assembly is the low engine block 0x1001d8..0x110d08 and hhprim. Notes: notes/BUILD.md,
  session 11 (loop.c hoisting and the `-dL` dump, compiler per unit in match.py).
- Permuter results adopted in session 11: unk_211d50 `func_001884A8` (entry pointer),
  unk_212260 `func_00189310` (`c++; c--;` keeps an address in the loop).
- Session 10 converted unk_20e900 through daysdisp (sound tables, saveload, gmbtlmap, ending,
  battle status bars, eye-catch, gmaround). The next asm unit is unk_211668 (0x183948, a
  stream player). Patterns and the guarded list are in notes/BUILD.md, session 10. The open
  pattern is a table base kept in a register with a field offset added at run time.
- Permuter result adopted in session 10: saveload `func_0010CF78` (a copy helper) declared
  `void`, which fixed `func_0017F758`.
- Session 9 converted im, unk_20c8b0, unk_20c970, unk_20d3c8, unk_20d4a0, window,
  unk_20d7b0 and evseq (partly: the loader func_0016FE28 and func_00170390 are still asm).
  The next asm unit is unk_20e900 (0x178510). Patterns are in notes/BUILD.md, session 9.
  New this session: tools/fix_sections.py keeps a `move` out of the delay slot of a
  following reorder-mode branch. An empty varargs stub grows a register-save prologue; write
  the debug-print stub unprototyped (`void f() {}`).
- Guarded in session 9: evseq func_00170680 and func_00170288 (one beq/beql each),
  func_0016F780, func_00170F30/func_00171020 (call arguments set before the type tests),
  func_00171388 (no tail call); unk_20d4a0 func_0016A548/func_0016A708 (permuter best 365/400);
  im 168CC8, 169070, 1691E0.
- Permuter results adopted in session 9: im func_00168CA8 (the `r = 16` shift count), window
  func_00130728 declared void (second loop's register choice).
- Session 8 converted gmmemory, unk_206778, cpget (a unity of six game parts), gmsave (now from
  0x159d20), fcimfunc (gmdebug.c), gmmain, gmbattle, unk_208a38 (game setup), memstr, memfind,
  unk_209240 (card manager, choice dialog), unk_209790 (message window), face and faceplt. The
  next asm unit is unk_209e88 (0x164D58). Patterns are in notes/BUILD.md, session 8: sibling-call rules
  (address-of a local turns them off, `GM_NO_SIBCALL`), beq vs beql as evidence of file order,
  large-offset macros, loop-test copying, callee return types and register choice.
- Session 7 converted the units from gsprim (0x13EEB0) through unk_206560; its patterns are in
  notes/BUILD.md, session 7 (unit boundaries from bss tables, header-only units, `mflo` outside
  delay slots, default priority placement, `while (1)`, match.py large-offset artifact).
- **newlib ctype:** index `(D_00215280 + 1)[c]` (newlib `_ctype_ + 1`), not `D_00215281[c]`;
  only the first keeps gcc from holding the table address in a register (notes/BUILD.md).
- **Header-only units:** a run of rodata header blocks with no strings marks small units with
  no rodata; give each a text start in config/manual_tus.txt (unk_2050c8..unk_2052f0).
- **Assembler emulation (read first):** `tools/fix_sections.py` keeps volatile accesses and the
  last instruction of multi-instruction macros (`la`, absolute-address loads and stores, and the
  unaligned `uld`/`usd` family) out of delay slots, as the original assembler did. Write hardware
  registers as volatile pointers. ninja does not rebuild objects when fix_sections.py changes.
  Details are in notes/BUILD.md, sessions 4 and 6.
- Complete: `hhscene.c`, `hhlight.c`, `hhdprint.c`, `hhmesh.c`, `hhdrawlk.c`, `hhprim3d.c`,
  `hhmater.c`, `hhbone.c`, and the sample units `unk_2030c0.c` (menu) and `unk_203898.c` (task).
  All C or guarded drafts: `hhtext.c`, `hhtex.c`, `hhsprite.c`, `hhfont.c` (except
  `func_001174D0`), `hhobjmot.c` (except `func_0012A5F0`, which belongs to hhprim), `hhfade.c`,
  and `hhfile.c` (except `func_00115C88`). `hhprofil.c` is C except the meter draw `func_0012EB78`.
- Partly C: `hhtask.c` (MotionLink key-seek handlers `func_001354C0`/`func_001356C8` remain),
  `hhpartic.c` (draw, update, packet and track functions remain), and the 3D-model, primitive
  and sprite samples (`unk_203250.c`, `unk_203360.c`, `unk_203548.c`).
- Packet and vertex copies are constant-size `__builtin_memcpy`; an assert's `__FUNCTION__`
  needs the function's real name in config/symbol_addrs.txt (notes/BUILD.md, session 5).
- The key-seek track loop (hhsprite, hhfade, hhobject, hhtask's MotionLink, hhpartic) is the
  main unsolved pattern.
- Functions that end in a call the original does not tail-call: take an address
  (`{ void *no_sibcall_ = &local; }`, GM_NO_SIBCALL) after the call. `do { } while (0)` around
  the call also blocks the sibcall but moves the scheduling. The sample units never tail-call.
- `hhobject.c`: the `hh_object_get_by_handle` loader draft (566 of 632 instructions), the
  initialization, orientation, note count, and six motion callbacks are guarded drafts.
  `func_00121DD0` matches in match.py but not in the full build until `hh_object_free` is C.
- hhprim is a C unit (session 13); its packet writers are still assembly. The only `%gp_rel`
  user is hhobjmot `func_0012A5F0`.
