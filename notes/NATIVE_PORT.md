# EVA2 native PC port

The next milestone is running a small piece of the matching game source
against real guest state in PS2Recomp. Keep the matching PS2 build as a
reference and keep the existing recompiled path selectable for comparisons.
Prioritize dependencies of the next playable feature over SDK completion.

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

## Implementation sequence

1. **Compare the first native routine.** Start with the money clamp at
   0x1657D0. Compare boundary and random inputs with the recompiled routine,
   including signed argument and return conventions. Then adapt the other
   money routines. Preserve the side effect of `func_001596F8` in cpget.c
   and translate the returned address back into guest space. Compare
   memory changes and adjacent fields against identical starting snapshots.
2. **Define the host interface.** Keep guest addresses 32-bit, check ranges
   before translating them and assert offsets and widths for shared records.
   Preserve save and asset formats. Audit EE long widths, alignment,
   aliasing, integer overflow and floating-point rounding. Isolate the
   three matching exceptions listed in MATCH_AUDIT.md from host code.
   Preserve the memory card retry result until a separate fix is tested.
3. **Expand by subsystem.** Reuse tested runtime services for input, files,
   memory cards, scheduling and audio. Validate return values, errors and
   timing. Replace standard functions where compatible. Recover specialized
   HiG or SDK code only when an unresolved dependency warrants it.
4. **Integrate gameplay incrementally.** Keep a switch back to recompiled
   code. Replay fixed inputs and compare state, RNG, save round trips and
   timing before enabling each replacement by default.
5. **Optimize and enhance.** Profile real workloads. Reuse VU1 capture
   replay and compare packets, images and any state read back by gameplay.
   Test widescreen, higher resolution and frame pacing separately. Keep
   simulation timing independent of display refresh. Track intentional
   behavior changes separately from compatibility fixes.

Run `tools/ok.sh` for every decomp commit. Keep generated reports and
host executables under build/. Keep PS2Recomp changes in its own checkout
and follow the owner's local commit restrictions.
