# VU1 microprogram 0x1ce6e0 — lit + fog static model

DMA tag 0x6000006d, MPG 218 pairs at VU1 0x000. Selected by func_0011A0E0 when the mesh is not local,
w->f424 == 0 && w->i400 <= 0, !(flags & 2), w->i412 != 0 (lights assigned), light weights 332/336 zero,
!(flags & 4). Dominant VU1 program in the cage cutscene capture (99% of cycles) and 76% in
vu-capture-deck-011448. Listing: notes/vu1_1ce6e0.txt.

Same skeleton as 0x1c5bc0 (notes/vu1_1c5bc0.md): identical batch head (plus vf31 = (1,1,1,1), three
pairs later), XTOP double buffering, packet head with TEX0/TEX1/MIPTBP A+D writes. Differences:
- extra stream vi04 = normals (ITOF15 × 258); vf24 = mem[27] position scale/bias; vf22 = mem[30] fog
  (x = scale, y = start); vf18.zw from the input header (alpha scale in w).
- per vertex: `l = max(L * n + (0,0,0,1), 0)` with light directions vf05..07 (rows);
  `col = K * l` with light colours vf09..11 and ambient vf12 (MADDw, so ambient × l.w = 1);
  alpha path: `w = ((1 + vf12.w) - 1) * vf18.w`;
  `rgba = ftoi0(min(itof0(vertex colour) * col, 255))` on xyz (alpha not clamped);
  fog `f = min(1, max(0, (s.z - vf22.y) * vf22.x))`; `XYZF2 = ftoi4(s.xyz * q, f * 255)` (fog lands in
  the F bits); clipped vertices store `fog | 0x8000` (ADC) in w via MTIR/IADD/ISW.
- tails: 0x092 / 0x09d (XGKICK, [E] nop, nop); continue entries 0x095 / 0x0a0.

Native implementation: PS2Recomp ps2_vu1_native_model.cpp (runLitFogModelBatch), bit-identical to the
fast engine on vu-capture-cage-01 and -deck-011448 (state incl. cycles, data, packets); batch ~20 ns/vertex
vs ~140 ns (6.8-8.4x). Cycle cost of the native part: pairs + vertices + 78.
