# VU1 microprogram 0x1c5bc0 — default static-model renderer

Source: `.vutext` DMA chain at 0x1c5bc0 (tag `0x60000062`, VIF `MPG` 195 pairs at VU1 0x000), selected by
`func_0011A0E0` (hhmodel.c) when no special material/draw flag is set. Hottest VU1 code in the Deck
saturated-scene profiles (PS2Recomp CURRENT_STATE: blocks 0x0310/0x0350/0x0378/0x04b8 are byte offsets =
pairs 0x062/0x06a/0x06f/0x097). Full listing: `notes/vu1_1c5bc0.txt` (`tools/vudis.py 1c5bc0`).

## Entry points and control flow
- **0x000 (MSCAL, once per object)**: vi01=0x8, vi02=0x14, vi03=0x10, vi04=0x4, vi05=0x0; `BAL vi15, setup`;
  E-bit at 0x007 stops the program.
- **0x07b / 0x089 (continue)**: `B L009` → one batch per program run; E-bit at 0x079/0x087 stops after
  `XGKICK`.

## Setup (L08b..0x0c1), VU memory in quadwords
| Result | Computation |
|---|---|
| vf01..vf04 | rows of `M_a × M_obj`, M_a = mem[0x8..0xb], M_obj vectors = mem[0x0..0x3] |
| vf13..vf16 | rows of `M_b × M_obj`, M_b = mem[0xc..0xf] |
| vf05..vf07 | `M_c × V`, M_c = mem[0x4..0x7] (vf21..24), V = mem[0x14..0x17]; vf08 = vf24 |
| vf12 | reloaded from mem[0x13] at 0x0a7 (material colour; used per vertex as vf08) |

vf01..04 is the screen transform (its w is divided out), vf13..16 the clip transform (used by `CLIP`).
vf05..07 from setup are overwritten in the batch (vf05 = mem[27]); their purpose is unconfirmed.

## Batch (L009)
- `XTOP vi01` = input buffer; header word: count = `[vi01].x & 0x7fff` (vi10), prim class = `[vi01].x & 3`.
- vf30 = (0,0,-1,0) / vf31 = (0,0,1,0) (vf30.z = 0 when class == 3); vf17.z ← vf31.z per vertex.
- Stream bases (ILW from mem 28/29): vi03 = positions (int), vi06 = UVs (4.12), vi05 = colours (int),
  vi04/vi08 = other streams (unused by this variant), vi02 = output buffer.
- Packet head written at vi02: GIF tag mem[24]; header quadwords from the input (`LQ.xy/zw` + 2×MR32);
  A+D writes with register addresses 0x06 (TEX0_1), 0x14 (TEX1_1), 0x34 (MIPTBP1_1), 0x36 (MIPTBP2_1),
  then vf19 (input + 1).
- Position dequantization: `p = itof0(raw) * mem[27].w + mem[27].xyz` (vf05 = mem[27]).
- Alpha scale: vf18.w = input[6].w; per-vertex colour multiplier vf08 = vf12 with `w *= vf18.w`.

## Vertex loop (L062..0x075, software-pipelined; ~20 pairs/vertex)
```
s   = M_screen * (p, 1)              // vf25, rows vf01..04
c   = M_clip   * (p, 1)              // vf26, rows vf13..16
q   = 1 / s.w                        // DIV Q, vf00w, vf25w
xyz = ftoi4(s * q)                   // XYZ2 (12.4 fixed), vf27
stq = (uv.s, uv.t, 1) * q            // uv = itof12(raw), z := vf31.z (=1)   -> STQ, vf09
rgba= ftoi0(itof0(col) * vf08)       // RGBA, vf29
CLIP c.xyz vs c.w ; if (clipflags & 0x03ffff) (any of the last 3 verts out) -> XYZ2.w |= 0x8000 (ADC)
out[-3] = stq ; out[-2] = rgba ; out[-1] = xyz      // vi07 += 3 per vertex
```
Then `XGKICK vi02`.

## Native replacement notes
- Inputs: VU1 data memory (matrices 0x0..0x17, mem[24] GIF tag, mem[27] scale/bias, mem[28..29] stream
  offsets, the XTOP buffer); persistent registers between runs: vf01..vf16 (setup), vf12, vi02 layout.
- Visual-identity risks: CLIP decisions (triangles appear/vanish) and ftoi4 truncation of XYZ; validate
  with `ps2x_vu1_fast_replay` on `out/vu-capture-deck-sat-02` plus GS image comparison.
- Keep the exact JIT path selectable (fidelity rule).

## EE side (hh_model_mesh_packet_create, 0x11ba08)
The packet builder writes the stream-offset words the program reads at mem 28/29:
(8, 58, 108, 158) and (208, 272) for this variant = positions, normals (unused here), UVs (4.12),
colours, a fifth stream (unused here), output buffer; i.e. up to 50 vertices per batch. A second table
(24, 8, 42, 76, 110, 144, 208) serves another variant. It emits VIF UNPACK (0x6c..) and MSCNT codes, so
VU1 inputs are built at runtime, not prebuilt in model files. Capture check (out/vu-capture-deck-sat-02):
header qword 0 = TEX0 (xy) / TEX1 (zw) values, qword 1 = vertex GIF tag (NLOOP = count, EOP),
qword 3 = MIPTBP1/MIPTBP2, qword 6.w = alpha scale; mem 24 = GIF tag (A+D x4).
