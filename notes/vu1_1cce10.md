# VU1 microprogram 0x1cce10 — two-bone skinned, lit + fog + rim

DMA tag 0x6000008f: MPG 256 pairs at VU1 0x000 + MPG 29 pairs at 0x100 (285 pairs; the second chunk
is the tail of the setup subroutine L0e5). ~20% of VU cycles in vu-capture-deck-011448. Listing:
notes/vu1_1cce10.txt (tools/vudis.py follows every MPG in the chain).

Setup run (0x000..0x00c): BAL L0e5 builds per-bone matrices from the stream, loads clip matrix
vf13..16, E-bit at 0x00c. Per-batch entries 0x00e / 0x0d9 / 0x0e3 (the latter two are `B L00e`).

Batch head L00e..0x04e = the default head shifted by 5-6 pairs, scratch register vf01 instead of vf31,
and vf01 = (1,1,1,1) (MAXw). Then vf24 = mem[27] position scale/bias, vf31 = mem[26] (rim axis, inferred),
vf18 = (fog scale, fog start, mem[top+2].z rim scale, mem[top+6].w alpha scale), vi08 = bone base.

Per vertex (streams: vi03 positions, w = bone A index; vi04 normals ITOF15×258, w = bone B index;
vi06 ST + weights ITOF12, w flag = two bones; vi05 colours):
- bone A at vi08+idx: normal by rows 32..34, position by rows 0..3 (inferred: bones carry the full screen
  transform), both scaled by weight vf17.z; if the flag is set, bone B likewise ×vf17.w and summed.
- rim = (max(0, dot(vf31, n)))^16 × vf18.z; light colour = K · max(L·n + (0,0,0,1), 0) like 0x1ce6e0;
  fog f = clamp((z − start) × scale, 0, 1); F = (1 − min(1, min(1, rim)·f + (1 − f))) × 255.
- STQ = ST × q with q = 1/w; XYZF2 = ftoi4(xyz·q, F); clipped vertices store F | 0x8000 via ISW.
- tails 0x0d5 / 0x0df (nop, XGKICK, [E] nop, nop).

Native implementation: PS2Recomp ps2_vu1_native_model.cpp (runSkinnedModelBatch). Bit-identical to the
fast engine on all six captures once batches run with FTZ/DAZ (the rim power underflows to denormals;
PS2 and the engine flush them). Cycles = pairs + 4·vertices + 80 + two-bone vertices.
