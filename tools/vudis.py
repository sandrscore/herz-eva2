#!/usr/bin/env python3
"""PS2 VU microcode disassembler (VU0/VU1 macro-free microinstructions).

usage: vudis.py ELF_VRAM            disassemble the MPG chain whose DMA tag is at that address
       vudis.py --raw FILE [START]  disassemble a raw 64-bit-pair blob (e.g. a VU1 code snapshot)

Each 64-bit pair is lower word (offset 0) + upper word (offset 4). Output per pair:
  ADDR  [IEMDT] UPPER ... | LOWER ...      (ADDR in pairs; branch targets resolved)
Opcode tables follow the VU user's manual / PCSX2's VU tables.
"""
import struct, sys

DEST = lambda d: "".join(c for c, b in zip("xyzw", (8, 4, 2, 1)) if d & b)
BC = "xyzw"
FLD = "xyzw"


def vf(n): return f"vf{n:02d}"
def vi(n): return f"vi{n:02d}"
def s11(v): return v - 0x800 if v & 0x400 else v


UP1 = {}
for i, n in enumerate(("ADD", "SUB", "MADD", "MSUB", "MAX", "MINI", "MUL")):
    for b in range(4):
        UP1[i * 4 + b] = (n, BC[b])
UP1.update({0x1C: ("MUL", "q"), 0x1D: ("MAX", "i"), 0x1E: ("MUL", "i"), 0x1F: ("MINI", "i"),
            0x20: ("ADD", "q"), 0x21: ("MADD", "q"), 0x22: ("ADD", "i"), 0x23: ("MADD", "i"),
            0x24: ("SUB", "q"), 0x25: ("MSUB", "q"), 0x26: ("SUB", "i"), 0x27: ("MSUB", "i"),
            0x28: ("ADD", ""), 0x29: ("MADD", ""), 0x2A: ("MUL", ""), 0x2B: ("MAX", ""),
            0x2C: ("SUB", ""), 0x2D: ("MSUB", ""), 0x2E: ("OPMSUB", ""), 0x2F: ("MINI", "")})
UP2 = {}
for i, n in enumerate(("ADDA", "SUBA", "MADDA", "MSUBA")):
    for b in range(4):
        UP2[i * 4 + b] = (n, BC[b])
for b in range(4):
    UP2[0x18 + b] = ("MULA", BC[b])
UP2.update({0x10: ("ITOF0", None), 0x11: ("ITOF4", None), 0x12: ("ITOF12", None), 0x13: ("ITOF15", None),
            0x14: ("FTOI0", None), 0x15: ("FTOI4", None), 0x16: ("FTOI12", None), 0x17: ("FTOI15", None),
            0x1C: ("MULA", "q"), 0x1D: ("ABS", None), 0x1E: ("MULA", "i"), 0x1F: ("CLIP", None),
            0x20: ("ADDA", "q"), 0x21: ("MADDA", "q"), 0x22: ("ADDA", "i"), 0x23: ("MADDA", "i"),
            0x24: ("SUBA", "q"), 0x25: ("MSUBA", "q"), 0x26: ("SUBA", "i"), 0x27: ("MSUBA", "i"),
            0x28: ("ADDA", ""), 0x29: ("MADDA", ""), 0x2A: ("MULA", ""), 0x2C: ("SUBA", ""),
            0x2D: ("MSUBA", ""), 0x2E: ("OPMULA", ""), 0x2F: ("NOP", None)})


def upper(w):
    op = w & 0x3F
    d, ft, fs, fd = (w >> 21) & 0xF, (w >> 16) & 0x1F, (w >> 11) & 0x1F, (w >> 6) & 0x1F
    ds = DEST(d)
    if op < 0x3C:
        if op not in UP1:
            return f"?upper {w:08x}"
        n, k = UP1[op]
        src = f"{vf(ft)}{k}" if k in BC else ({"q": "Q", "i": "I", "": vf(ft)}[k] if k in ("q", "i", "") else "")
        return f"{n}{k}.{ds} {vf(fd)}, {vf(fs)}, {src}"
    idx = (fd << 2) | (op & 3)
    if idx not in UP2:
        return f"?upper2 {w:08x}"
    n, k = UP2[idx]
    if n == "NOP":
        return "NOP"
    if n == "CLIP":
        return f"CLIPw.xyz {vf(fs)}, {vf(ft)}w"
    if k is None:                      # ITOF/FTOI/ABS: ft = f(fs)
        return f"{n}.{ds} {vf(ft)}, {vf(fs)}"
    src = f"{vf(ft)}{k}" if k in BC else {"q": "Q", "i": "I", "": vf(ft)}[k]
    return f"{n}{k}.{ds} ACC, {vf(fs)}, {src}"


LOW_SPECIAL1 = {0x30: "IADD", 0x31: "ISUB", 0x32: "IADDI", 0x34: "IAND", 0x35: "IOR"}
LOW_SPECIAL2 = {0x30: "MOVE", 0x31: "MR32", 0x34: "LQI", 0x35: "SQI", 0x36: "LQD", 0x37: "SQD",
                0x38: "DIV", 0x39: "SQRT", 0x3A: "RSQRT", 0x3B: "WAITQ", 0x3C: "MTIR", 0x3D: "MFIR",
                0x3E: "ILWR", 0x3F: "ISWR", 0x40: "RNEXT", 0x41: "RGET", 0x42: "RINIT", 0x43: "RXOR",
                0x64: "MFP", 0x68: "XTOP", 0x69: "XITOP", 0x6C: "XGKICK", 0x70: "ESADD",
                0x71: "ERSADD", 0x72: "ELENG", 0x73: "ERLENG", 0x74: "EATANxy", 0x75: "EATANxz",
                0x76: "ESUM", 0x78: "ESQRT", 0x79: "ERSQRT", 0x7A: "ERCPR", 0x7B: "WAITP",
                0x7C: "ESIN", 0x7D: "EATAN", 0x7E: "EEXP"}
LOW_OP = {0x00: "LQ", 0x01: "SQ", 0x04: "ILW", 0x05: "ISW", 0x08: "IADDIU", 0x09: "ISUBIU",
          0x10: "FCEQ", 0x11: "FCSET", 0x12: "FCAND", 0x13: "FCOR", 0x14: "FSEQ", 0x15: "FSSET",
          0x16: "FSAND", 0x17: "FSOR", 0x18: "FMEQ", 0x1A: "FMAND", 0x1B: "FMOR", 0x1C: "FCGET",
          0x20: "B", 0x21: "BAL", 0x24: "JR", 0x25: "JALR", 0x28: "IBEQ", 0x29: "IBNE",
          0x2C: "IBLTZ", 0x2D: "IBGTZ", 0x2E: "IBLEZ", 0x2F: "IBGEZ"}


def lower(w, pc):
    op = w >> 25
    d, t, s, dd = (w >> 21) & 0xF, (w >> 16) & 0x1F, (w >> 11) & 0x1F, (w >> 6) & 0x1F
    ds, imm11 = DEST(d), s11(w & 0x7FF)
    if op == 0x40:
        f = w & 0x3F
        if f < 0x3C:
            n = LOW_SPECIAL1.get(f)
            if n is None:
                return f"?lower {w:08x}"
            if n == "IADDI":
                imm5 = dd - 32 if dd & 0x10 else dd
                return f"IADDI {vi(t)}, {vi(s)}, {imm5}"
            return f"{n} {vi(dd)}, {vi(s)}, {vi(t)}"
        n = LOW_SPECIAL2.get((dd << 2) | (f & 3))
        if n is None:
            return f"?lower2 {w:08x}"
        if n == "MOVE" and d == 0:
            return "nop"
        if n in ("MOVE", "MR32"):
            return f"{n}.{ds} {vf(t)}, {vf(s)}"
        if n in ("LQI", "LQD"):
            return f"{n}.{ds} {vf(t)}, ({vi(s)}{'++' if n == 'LQI' else '--'})"
        if n in ("SQI", "SQD"):
            return f"{n}.{ds} {vf(s)}, ({vi(t)}{'++' if n == 'SQI' else '--'})"
        fsf, ftf = FLD[(w >> 21) & 3], FLD[(w >> 23) & 3]
        if n in ("DIV", "RSQRT"):
            return f"{n} Q, {vf(s)}{fsf}, {vf(t)}{ftf}"
        if n == "SQRT":
            return f"SQRT Q, {vf(t)}{ftf}"
        if n == "WAITQ" or n == "WAITP":
            return n
        if n == "MTIR":
            return f"MTIR {vi(t)}, {vf(s)}{fsf}"
        if n == "MFIR":
            return f"MFIR.{ds} {vf(t)}, {vi(s)}"
        if n in ("ILWR", "ISWR"):
            return f"{n}.{ds} {vi(t)}, ({vi(s)})"
        if n in ("XGKICK",):
            return f"XGKICK {vi(s)}"
        if n in ("XTOP", "XITOP"):
            return f"{n} {vi(t)}"
        if n == "MFP":
            return f"MFP.{ds} {vf(t)}, P"
        if n in ("RNEXT", "RGET"):
            return f"{n}.{ds} {vf(t)}, R"
        if n in ("RINIT", "RXOR"):
            return f"{n} R, {vf(s)}{fsf}"
        return f"{n} P, {vf(s)}" + (fsf if n in ("ESIN", "EATAN", "EEXP", "ESQRT", "ERSQRT", "ERCPR") else "")
    n = LOW_OP.get(op)
    if n is None:
        return f"?lower {w:08x}"
    if n == "LQ":
        return f"LQ.{ds} {vf(t)}, {imm11}({vi(s)})"
    if n == "SQ":
        return f"SQ.{ds} {vf(s)}, {imm11}({vi(t)})"
    if n in ("ILW", "ISW"):
        return f"{n}.{ds} {vi(t)}, {imm11}({vi(s)})"
    if n in ("IADDIU", "ISUBIU"):
        imm15 = ((w >> 10) & 0x7800) | (w & 0x7FF)
        return f"{n} {vi(t)}, {vi(s)}, {imm15:#x}"
    if n in ("FCEQ", "FCSET", "FCAND", "FCOR"):
        return f"{n} {'vi01, ' if n != 'FCSET' else ''}{w & 0xFFFFFF:#08x}"
    if n in ("FSEQ", "FSAND", "FSOR", "FSSET"):
        imm12 = ((w >> 10) & 0x800) | (w & 0x7FF)
        return f"{n} {'' if n == 'FSSET' else vi(t) + ', '}{imm12:#05x}"
    if n in ("FMEQ", "FMAND", "FMOR"):
        return f"{n} {vi(t)}, {vi(s)}"
    if n == "FCGET":
        return f"FCGET {vi(t)}"
    tgt = pc + 1 + imm11
    if n in ("B", "BAL"):
        return f"{n} {'' if n == 'B' else vi(t) + ', '}L{tgt:03x}"
    if n in ("JR", "JALR"):
        return f"{n} {'' if n == 'JR' else vi(t) + ', '}{vi(s)}"
    if n in ("IBEQ", "IBNE"):
        return f"{n} {vi(t)}, {vi(s)}, L{tgt:03x}"
    return f"{n} {vi(s)}, L{tgt:03x}"


def disasm(code, base_pc=0):
    out, targets = [], set()
    pairs = [struct.unpack_from("<II", code, i) for i in range(0, len(code) - 7, 8)]
    lines = []
    for k, (lo, up) in enumerate(pairs):
        pc = base_pc + k
        flags = "".join(c for c, b in zip("IEMDT", (31, 30, 29, 28, 27)) if up >> b & 1)
        u = upper(up)
        if up >> 31 & 1:
            l = f"LOI {struct.unpack('<f', struct.pack('<I', lo))[0]:.7g}  ({lo:#010x})"
        else:
            l = lower(lo, pc)
            if " L" in l:
                targets.add(int(l.rsplit("L", 1)[1], 16))
        lines.append((pc, flags, u, l))
    for pc, flags, u, l in lines:
        lab = f"L{pc:03x}:" if pc in targets else "     "
        out.append(f"{lab} {pc:03x} [{flags:5}] {u:38} | {l}")
    return "\n".join(out)


def main():
    if sys.argv[1] == "--raw":
        data = open(sys.argv[2], "rb").read()
        start = int(sys.argv[3], 16) if len(sys.argv) > 3 else 0
        print(disasm(data[start * 8:], start))
        return
    root = __file__.rsplit("/tools/", 1)[0]
    rom = open(f"{root}/build/eva2.rom", "rb").read()
    addr = int(sys.argv[1], 16)
    o = addr - 0x100000
    tag = struct.unpack_from("<I", rom, o)[0]
    qwc = tag & 0xFFFF
    end = o + 16 + qwc * 16
    image = bytearray(16384)
    loaded, p, chunks = set(), o + 8, []
    while p + 4 <= end:                      # VIF codes after the DMA tag: NOPs and MPGs
        v = struct.unpack_from("<I", rom, p)[0]
        if (v >> 24) & 0x7F == 0x4A:
            num, vuaddr = ((v >> 16) & 0xFF) or 256, v & 0xFFFF
            image[vuaddr * 8:(vuaddr + num) * 8] = rom[p + 4:p + 4 + num * 8]
            loaded.update(range(vuaddr, vuaddr + num))
            chunks.append(f"MPG {num} pairs at VU {vuaddr:#x}")
            p += 4 + num * 8
        else:
            p += 4
    print(f"; DMA tag {tag:#010x} (qwc {qwc}): " + ", ".join(chunks))
    hi = max(loaded) + 1
    print(disasm(bytes(image[:hi * 8]), 0))

if __name__ == "__main__":
    main()
