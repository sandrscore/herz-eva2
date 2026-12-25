"""EVA2 asset formats used by mods: PNG images, HGAR archives and HGPT textures.

Pure Python (no Pillow), so the launcher and the mod tool run anywhere.

HGAR archive (``*.HAR``)
    "HGAR", u16 version, u16 count, u32 member offsets[count], then a lookup
    table and (version 3) a name table of {u32 index, NUL-padded name}. Each
    member starts with a 16-byte header (byte 15 bit 7 = DEFLATE-compressed)
    followed by u32 size and the data. A compressed member's data is u32
    unpacked size + raw DEFLATE stream; size counts both, padded to 4 bytes.

HGPT texture (``*.zpt`` members are compressed HGPT)
    "HGPT", u16 info offset. The info block holds u16 flags, u16 PSM, u16 width,
    u16 height, 8 reserved bytes, then a "PPD" pixel block {u16 w32, u16 h32,
    w32*h32*4 bytes} and a "PPD" palette block {w, h, w*h RGBA entries}.
    Supported: PSMT8 (PSM 0x13, 256-entry palette, used by the UI textures) and
    PSMT4 (0x14, 16 entries in an 8x2 block). The indices are uploaded as a
    PSMCT32 image of w32 x h32 and sampled as PSMT8 at 2*w32 x 2*h32 (PSMT4 at
    2*w32 x 4*h32), so they are stored GS-swizzled. PSMCT24 (0x01, the
    title screen's scenario plates) is a plain linear RGB block ("PPD\1") with no palette. A 256-entry palette is in
    CSM1 order. Alpha runs 0..0x80 (0x80 = opaque).

HGMT sprite sheet (``*.zpt`` members of FREE/STATUS.HAR and others)
    "HGMT", u16 pixel block offset, u16 ?, u16 sprite count, ... then {u16 x, y, w, h} per sprite (the
    matching ``*.spt`` member names them). The pixel block is "PP", u8 PSM, 0, u16 width, u16 height,
    then width*height linear (unswizzled) PSMT8 indices and a 256-entry CSM1 palette, no header.
"""

import struct
import zlib
from pathlib import Path

# ---------------------------------------------------------------- PNG --------


def read_png(path):
    """(width, height, RGBA rows as bytes) for an 8-bit, non-interlaced PNG."""
    data = open(path, "rb").read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{path}: not a PNG file")
    pos, idat, palette, trns = 8, b"", None, None
    while pos < len(data):
        length, kind = struct.unpack_from(">I4s", data, pos)
        chunk = data[pos + 8:pos + 8 + length]
        pos += 12 + length
        if kind == b"IHDR":
            width, height, depth, color, _c, _f, interlace = struct.unpack(">IIBBBBB", chunk)
        elif kind == b"PLTE":
            palette = chunk
        elif kind == b"tRNS":
            trns = chunk
        elif kind == b"IDAT":
            idat += chunk
        elif kind == b"IEND":
            break
    if depth != 8 or interlace:
        raise ValueError(f"{path}: only 8-bit, non-interlaced PNGs are supported")
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[color]
    stride = width * channels
    raw = zlib.decompress(idat)
    rows, prev = [], bytearray(stride)
    for y in range(height):
        kind = raw[y * (stride + 1)]
        line = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - channels] if i >= channels else 0
            b = prev[i]
            c = prev[i - channels] if i >= channels else 0
            if kind == 1:
                line[i] = (line[i] + a) & 255
            elif kind == 2:
                line[i] = (line[i] + b) & 255
            elif kind == 3:
                line[i] = (line[i] + (a + b) // 2) & 255
            elif kind == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        prev = line
        out = bytearray()
        for x in range(width):
            px = line[x * channels:(x + 1) * channels]
            if color == 6:
                out += px
            elif color == 2:
                out += px + b"\xff"
            elif color == 0:
                out += bytes((px[0], px[0], px[0], 255))
            elif color == 4:
                out += bytes((px[0], px[0], px[0], px[1]))
            else:
                i = px[0]
                alpha = trns[i] if trns and i < len(trns) else 255
                out += palette[i * 3:i * 3 + 3] + bytes((alpha,))
        rows.append(bytes(out))
    return width, height, rows


def write_png(path, width, height, rgba):
    """Write RGBA bytes (row-major) as a PNG."""
    raw = b"".join(b"\0" + bytes(rgba[y * width * 4:(y + 1) * width * 4]) for y in range(height))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body))

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0))
                + chunk(b"IDAT", zlib.compress(raw, 9)) + chunk(b"IEND", b""))


# ---------------------------------------------------------------- HGAR -------


class Member:
    def __init__(self, header, data, compressed, name):
        self.header = header          # 16 bytes, kept as read
        self.data = data              # unpacked bytes
        self.compressed = compressed
        self.name = name
        self.raw = None               # original on-disc bytes after the header, reused if unchanged
        self.changed = False


class Archive:
    def __init__(self, data):
        magic, self.version, count = struct.unpack_from("<4sHH", data)
        if magic != b"HGAR":
            raise ValueError("not an HGAR archive")
        offsets = list(struct.unpack_from(f"<{count}I", data, 8))
        if not offsets or offsets[0] < 8 + 4 * count or offsets != sorted(offsets):
            raise ValueError(f"unsupported HGAR layout (version {self.version})")
        self.prefix = bytearray(data[:offsets[0]])
        names = self._names(data, count, offsets[0])
        self.members = []
        for i, start in enumerate(offsets):
            end = offsets[i + 1] if i + 1 < count else len(data)
            header = data[start:start + 16]
            size = struct.unpack_from("<I", data, start + 16)[0]
            compressed = bool(header[15] & 0x80)
            if compressed:
                unpacked = struct.unpack_from("<I", data, start + 20)[0]
                inflater = zlib.decompressobj(-15)
                body = inflater.decompress(data[start + 24:start + 20 + size])
                if len(body) != unpacked:
                    raise ValueError(f"member {i}: inflated {len(body)} bytes, expected {unpacked}")
            else:
                body = data[start + 20:start + 20 + size]
            name = names[i] if names else header[:12].decode("latin-1").replace(" ", "")
            member = Member(header, body, compressed, name)
            member.raw = data[start + 16:end]
            self.members.append(member)

    @staticmethod
    def _names(data, count, limit):
        """The {u32 index, NUL-padded name} table of a version 3 archive, or None."""
        for start in range(8 + 4 * count, limit - 4, 4):
            names, pos = [], start
            for i in range(count):
                if pos + 4 > limit or struct.unpack_from("<I", data, pos)[0] != i:
                    break
                end = data.find(b"\0", pos + 4, limit)
                if end <= pos + 4:
                    break
                text = data[pos + 4:end]
                if not all(32 <= c < 127 for c in text):
                    break
                names.append(text.decode("ascii"))
                pos = (end + 4) & ~3
            if len(names) == count:
                return names
        return None

    @classmethod
    def load(cls, path):
        return cls(Path(path).read_bytes())

    def find(self, key):
        """A member by name (case-insensitive) or by "#index"."""
        if isinstance(key, int) or (isinstance(key, str) and key.startswith("#")):
            return self.members[int(str(key).lstrip("#"))]
        matches = [m for m in self.members if m.name.lower() == key.lower()]
        if not matches:
            raise KeyError(f"no member named {key!r}")
        if len(matches) > 1:
            raise KeyError(f"{key!r} names {len(matches)} members; use #index")
        return matches[0]

    def replace(self, member, data):
        member.data = bytes(data)
        member.changed = True

    def to_bytes(self):
        """The archive with changed members re-packed; unchanged members keep their exact bytes."""
        out = bytearray(self.prefix)
        offsets = []
        for member in self.members:
            offsets.append(len(out))
            out += member.header
            if not member.changed:
                out += member.raw
                continue
            if member.compressed:
                packer = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
                body = struct.pack("<I", len(member.data)) + packer.compress(member.data) + packer.flush()
            else:
                body = member.data
            body += b"\0" * (-len(body) % 4)
            out += struct.pack("<I", len(body)) + body
        struct.pack_into(f"<{len(offsets)}I", out, 8, *offsets)
        return bytes(out)


class PackedFile:
    """A loose file packed like a compressed archive member (IM/*.ZPT): u32 unpacked size, then raw deflate.
    It reads as an archive with one member, "#0", so texture edits address it the same way."""

    def __init__(self, data):
        data = bytes(data)
        if len(data) < 8 or data[:4] == b"HGAR":
            raise ValueError("not a packed file")
        size = struct.unpack_from("<I", data)[0]
        inflater = zlib.decompressobj(-15)
        try:
            body = inflater.decompress(data[4:])
        except zlib.error as error:
            raise ValueError(f"not a packed file ({error})")
        if len(body) != size or not inflater.eof:
            raise ValueError(f"packed file inflated to {len(body)} bytes, expected {size}")
        member = Member(b"", body, True, "")
        member.raw = data
        self.members = [member]

    find = Archive.find
    replace = Archive.replace

    def to_bytes(self):
        member = self.members[0]
        if not member.changed:
            return member.raw
        packer = zlib.compressobj(9, zlib.DEFLATED, -15, 9)
        return struct.pack("<I", len(member.data)) + packer.compress(member.data) + packer.flush()


def open_archive(data):
    """An HGAR archive, or a loose packed file as a one-member archive."""
    return Archive(data) if bytes(data[:4]) == b"HGAR" else PackedFile(data)


# ---------------------------------------------------------------- HGPT -------

_BLOCK = [[0, 1, 4, 5, 16, 17, 20, 21], [2, 3, 6, 7, 18, 19, 22, 23],
          [8, 9, 12, 13, 24, 25, 28, 29], [10, 11, 14, 15, 26, 27, 30, 31]]
_COLUMN32 = [[0, 1, 4, 5, 8, 9, 12, 13], [2, 3, 6, 7, 10, 11, 14, 15],
             [16, 17, 20, 21, 24, 25, 28, 29], [18, 19, 22, 23, 26, 27, 30, 31],
             [32, 33, 36, 37, 40, 41, 44, 45], [34, 35, 38, 39, 42, 43, 46, 47],
             [48, 49, 52, 53, 56, 57, 60, 61], [50, 51, 54, 55, 58, 59, 62, 63]]
_COLUMN8 = [
    [0, 4, 16, 20, 32, 36, 48, 52, 2, 6, 18, 22, 34, 38, 50, 54],
    [8, 12, 24, 28, 40, 44, 56, 60, 10, 14, 26, 30, 42, 46, 58, 62],
    [33, 37, 49, 53, 1, 5, 17, 21, 35, 39, 51, 55, 3, 7, 19, 23],
    [41, 45, 57, 61, 9, 13, 25, 29, 43, 47, 59, 63, 11, 15, 27, 31],
    [96, 100, 112, 116, 64, 68, 80, 84, 98, 102, 114, 118, 66, 70, 82, 86],
    [104, 108, 120, 124, 72, 76, 88, 92, 106, 110, 122, 126, 74, 78, 90, 94],
    [65, 69, 81, 85, 97, 101, 113, 117, 67, 71, 83, 87, 99, 103, 115, 119],
    [73, 77, 89, 93, 105, 109, 121, 125, 75, 79, 91, 95, 107, 111, 123, 127],
    [128, 132, 144, 148, 160, 164, 176, 180, 130, 134, 146, 150, 162, 166, 178, 182],
    [136, 140, 152, 156, 168, 172, 184, 188, 138, 142, 154, 158, 170, 174, 186, 190],
    [161, 165, 177, 181, 129, 133, 145, 149, 163, 167, 179, 183, 131, 135, 147, 151],
    [169, 173, 185, 189, 137, 141, 153, 157, 171, 175, 187, 191, 139, 143, 155, 159],
    [224, 228, 240, 244, 192, 196, 208, 212, 226, 230, 242, 246, 194, 198, 210, 214],
    [232, 236, 248, 252, 200, 204, 216, 220, 234, 238, 250, 254, 202, 206, 218, 222],
    [193, 197, 209, 213, 225, 229, 241, 245, 195, 199, 211, 215, 227, 231, 243, 247],
    [201, 205, 217, 221, 233, 237, 249, 253, 203, 207, 219, 223, 235, 239, 251, 255]]

_BLOCK4 = [[0, 2, 8, 10], [1, 3, 9, 11], [4, 6, 12, 14], [5, 7, 13, 15],
           [16, 18, 24, 26], [17, 19, 25, 27], [20, 22, 28, 30], [21, 23, 29, 31]]
_COLUMN4 = [
    [0, 8, 32, 40, 64, 72, 96, 104, 2, 10, 34, 42, 66, 74, 98, 106, 4, 12, 36, 44, 68, 76, 100, 108, 6, 14, 38, 46, 70, 78, 102, 110],
    [16, 24, 48, 56, 80, 88, 112, 120, 18, 26, 50, 58, 82, 90, 114, 122, 20, 28, 52, 60, 84, 92, 116, 124, 22, 30, 54, 62, 86, 94, 118, 126],
    [65, 73, 97, 105, 1, 9, 33, 41, 67, 75, 99, 107, 3, 11, 35, 43, 69, 77, 101, 109, 5, 13, 37, 45, 71, 79, 103, 111, 7, 15, 39, 47],
    [81, 89, 113, 121, 17, 25, 49, 57, 83, 91, 115, 123, 19, 27, 51, 59, 85, 93, 117, 125, 21, 29, 53, 61, 87, 95, 119, 127, 23, 31, 55, 63],
    [192, 200, 224, 232, 128, 136, 160, 168, 194, 202, 226, 234, 130, 138, 162, 170, 196, 204, 228, 236, 132, 140, 164, 172, 198, 206, 230, 238, 134, 142, 166, 174],
    [208, 216, 240, 248, 144, 152, 176, 184, 210, 218, 242, 250, 146, 154, 178, 186, 212, 220, 244, 252, 148, 156, 180, 188, 214, 222, 246, 254, 150, 158, 182, 190],
    [129, 137, 161, 169, 193, 201, 225, 233, 131, 139, 163, 171, 195, 203, 227, 235, 133, 141, 165, 173, 197, 205, 229, 237, 135, 143, 167, 175, 199, 207, 231, 239],
    [145, 153, 177, 185, 209, 217, 241, 249, 147, 155, 179, 187, 211, 219, 243, 251, 149, 157, 181, 189, 213, 221, 245, 253, 151, 159, 183, 191, 215, 223, 247, 255],
    [256, 264, 288, 296, 320, 328, 352, 360, 258, 266, 290, 298, 322, 330, 354, 362, 260, 268, 292, 300, 324, 332, 356, 364, 262, 270, 294, 302, 326, 334, 358, 366],
    [272, 280, 304, 312, 336, 344, 368, 376, 274, 282, 306, 314, 338, 346, 370, 378, 276, 284, 308, 316, 340, 348, 372, 380, 278, 286, 310, 318, 342, 350, 374, 382],
    [321, 329, 353, 361, 257, 265, 289, 297, 323, 331, 355, 363, 259, 267, 291, 299, 325, 333, 357, 365, 261, 269, 293, 301, 327, 335, 359, 367, 263, 271, 295, 303],
    [337, 345, 369, 377, 273, 281, 305, 313, 339, 347, 371, 379, 275, 283, 307, 315, 341, 349, 373, 381, 277, 285, 309, 317, 343, 351, 375, 383, 279, 287, 311, 319],
    [448, 456, 480, 488, 384, 392, 416, 424, 450, 458, 482, 490, 386, 394, 418, 426, 452, 460, 484, 492, 388, 396, 420, 428, 454, 462, 486, 494, 390, 398, 422, 430],
    [464, 472, 496, 504, 400, 408, 432, 440, 466, 474, 498, 506, 402, 410, 434, 442, 468, 476, 500, 508, 404, 412, 436, 444, 470, 478, 502, 510, 406, 414, 438, 446],
    [385, 393, 417, 425, 449, 457, 481, 489, 387, 395, 419, 427, 451, 459, 483, 491, 389, 397, 421, 429, 453, 461, 485, 493, 391, 399, 423, 431, 455, 463, 487, 495],
    [401, 409, 433, 441, 465, 473, 497, 505, 403, 411, 435, 443, 467, 475, 499, 507, 405, 413, 437, 445, 469, 477, 501, 509, 407, 415, 439, 447, 471, 479, 503, 511]]

PSMT8 = 0x13
PSMT4 = 0x14
PSMCT24 = 0x01
# PSM -> (bits per index, palette block {w, h}, sampled size per uploaded 32-bit pixel (x, y))
_FORMATS = {PSMT8: (8, (16, 16), (2, 2)), PSMT4: (4, (8, 2), (2, 4))}


def _addr32(width, x, y):
    page = (y >> 5) * max(width >> 6, 1) + (x >> 6)
    return page * 8192 + _BLOCK[(y >> 3) & 3][(x >> 3) & 7] * 256 + _COLUMN32[y & 7][x & 7] * 4


def _addr8(width, x, y):
    page = (y >> 6) * max(width >> 7, 1) + (x >> 7)
    return page * 8192 + _BLOCK[(y >> 4) & 3][(x >> 4) & 7] * 256 + _COLUMN8[y & 15][x & 15]


def _addr4(width, x, y):
    """Nibble address."""
    page = (y >> 7) * max(width >> 7, 1) + (x >> 7)
    return page * 16384 + _BLOCK4[(y >> 4) & 7][(x >> 5) & 3] * 512 + _COLUMN4[y & 15][x & 31]


def _csm1(index):
    return (index & 0xE7) | ((index & 0x08) << 1) | ((index & 0x10) >> 1)


def ps2_to_png_alpha(a):
    return min(255, (a * 255 + 64) // 128)


def png_to_ps2_alpha(a):
    return (a * 128 + 127) // 255


class Texture:
    """An indexed HGPT texture (8-bit PSMT8 or 4-bit PSMT4) as RGBA pixels (alpha 0..255)
    of its visible width x height."""

    def __init__(self, data):
        data = bytes(data)
        if data[:4] == b"HGMT":
            self._load_sheet(data)
            return
        if data[:4] != b"HGPT":
            raise ValueError("not an HGPT texture")
        self.data = bytearray(data)
        self.linear = False
        info = struct.unpack_from("<H", data, 4)[0]
        _flags, self.psm, self.width, self.height = struct.unpack_from("<HHHH", data, info)
        if self.psm == PSMCT24:
            # Direct 24-bit colour (the title screen's scenario plates): a linear RGB block, no palette,
            # always opaque.
            self.bits, self.colors = 24, 0
            self.pixel_offset = info + 0x10
            if data[self.pixel_offset:self.pixel_offset + 3] != b"PPD":   # "PPD\1" for 24-bit blocks
                raise ValueError("missing pixel block")
            self.stored_width, self.stored_height = struct.unpack_from("<HH", data, self.pixel_offset + 4)
            if self.stored_width < self.width or self.stored_height < self.height:
                raise ValueError("pixel block smaller than the texture")
            if len(data) < self.pixel_offset + 8 + self.stored_width * self.stored_height * 3:
                raise ValueError("pixel block truncated")
            return
        if self.psm not in _FORMATS:
            raise ValueError(f"texture format 0x{self.psm:02x} is not supported (only 8-bit and 4-bit indexed)")
        self.bits, palette_shape, (sx, sy) = _FORMATS[self.psm]
        self.colors = palette_shape[0] * palette_shape[1]
        self.pixel_offset = info + 0x10
        if data[self.pixel_offset:self.pixel_offset + 4] != b"PPD\0":
            raise ValueError("missing pixel block")
        self.w32, self.h32 = struct.unpack_from("<HH", data, self.pixel_offset + 4)
        self.stored_width, self.stored_height = sx * self.w32, sy * self.h32
        palette_offset = self.pixel_offset + 8 + self.w32 * self.h32 * 4
        if data[palette_offset:palette_offset + 8] != b"PPD\0" + struct.pack("<HH", *palette_shape):
            raise ValueError(f"missing {self.colors}-entry palette block")
        self.palette_start = palette_offset + 8
        if self.stored_width < self.width or self.stored_height < self.height:
            raise ValueError("pixel block smaller than the texture")

    def _load_sheet(self, data):
        """An HGMT sprite sheet: one linear PSMT8 image holding several sprites."""
        self.data = bytearray(data)
        self.linear = True
        self.pixel_offset = struct.unpack_from("<H", data, 4)[0]
        magic, self.psm, self.width, self.height = struct.unpack_from("<2sBxHH", data, self.pixel_offset)
        if magic != b"PP":
            raise ValueError("missing pixel block")
        if self.psm != PSMT8:
            raise ValueError(f"sprite sheet format 0x{self.psm:02x} is not supported (only 8-bit indexed)")
        self.bits, self.colors = 8, 256
        self.stored_width, self.stored_height = self.width, self.height
        self.palette_start = self.pixel_offset + 8 + self.width * self.height
        if len(data) < self.palette_start + 4 * self.colors:
            raise ValueError("palette truncated")

    def _memory(self):
        """GS memory image of the uploaded PSMCT32 block, sized for the indexed reads."""
        if self.linear:
            start = self.pixel_offset + 8
            return bytearray(self.data[start:start + self.width * self.height])
        size = max(self.w32 >> 6, 1) * 64 * ((self.h32 + 31) // 32 * 32) * 4
        memory = bytearray(size)
        src = self.pixel_offset + 8
        for y in range(self.h32):
            for x in range(self.w32):
                a = _addr32(self.w32, x, y)
                memory[a:a + 4] = self.data[src:src + 4]
                src += 4
        return memory

    def _get(self, memory, x, y):
        if self.linear:
            return memory[y * self.width + x]
        if self.bits == 8:
            return memory[_addr8(self.stored_width, x, y)]
        a = _addr4(self.stored_width, x, y)
        return (memory[a >> 1] >> (4 * (a & 1))) & 15

    def _set(self, memory, x, y, index):
        if self.linear:
            memory[y * self.width + x] = index
            return
        if self.bits == 8:
            memory[_addr8(self.stored_width, x, y)] = index
            return
        a = _addr4(self.stored_width, x, y)
        shift = 4 * (a & 1)
        memory[a >> 1] = (memory[a >> 1] & ~(15 << shift) & 255) | (index << shift)

    def _entry(self, index):
        """Byte offset of CLUT `index`: CSM1 swaps the order of 8-entry runs in a 256-entry CLUT."""
        return self.palette_start + 4 * (_csm1(index) if self.bits == 8 else index)

    def indices(self):
        memory = self._memory()
        return [self._get(memory, x, y) for y in range(self.height) for x in range(self.width)]

    def palette(self):
        """(r, g, b, a) entries by CLUT index, alpha 0..0x80."""
        return [tuple(self.data[self._entry(i):self._entry(i) + 4]) for i in range(self.colors)]

    def rgba(self):
        if self.bits == 24:
            out = bytearray()
            for y in range(self.height):
                row = self.pixel_offset + 8 + y * self.stored_width * 3
                for x in range(self.width):
                    out += self.data[row + x * 3:row + x * 3 + 3] + b"\xff"
            return bytes(out)
        palette = self.palette()
        out = bytearray()
        for index in self.indices():
            r, g, b, a = palette[index]
            out += bytes((r, g, b, ps2_to_png_alpha(a)))
        return bytes(out)

    def set_rgba(self, rgba):
        """Replace the visible pixels; the palette is rebuilt (exact when it has room for every colour).

        Transparent pixels keep their colour: the GS filters textures bilinearly without
        premultiplied alpha, so the colour under alpha 0 shows at the edges of a sprite.
        Storage outside the visible area keeps its original colours.
        """
        if len(rgba) != self.width * self.height * 4:
            raise ValueError(f"image must be {self.width}x{self.height}")
        if self.bits == 24:
            # No alpha in the format: pixels are composited over black.
            for y in range(self.height):
                row = self.pixel_offset + 8 + y * self.stored_width * 3
                for x in range(self.width):
                    r, g, b, a = rgba[(y * self.width + x) * 4:(y * self.width + x) * 4 + 4]
                    self.data[row + x * 3:row + x * 3 + 3] = bytes((r * a // 255, g * a // 255, b * a // 255))
            return
        old_palette = self.palette()
        memory = self._memory()
        colors = []
        for y in range(self.stored_height):
            for x in range(self.stored_width):
                if x < self.width and y < self.height:
                    i = (y * self.width + x) * 4
                    colors.append((rgba[i], rgba[i + 1], rgba[i + 2], png_to_ps2_alpha(rgba[i + 3])))
                else:
                    colors.append(old_palette[self._get(memory, x, y)])
        palette, mapping = quantize(colors, self.colors)
        if len(palette) >= self.colors and len(set(mapping)) <= 4096:
            # Too many colours: also try the texture's own palette (edits that reuse the art's colours,
            # like text painted over paper, keep the original gradients) and keep the closer result.
            own = list(dict.fromkeys(old_palette))
            own_map = nearest(set(mapping), own)
            if error(colors, own, own_map) < error(colors, palette, mapping):
                palette, mapping = own, own_map
        for y in range(self.stored_height):
            for x in range(self.stored_width):
                self._set(memory, x, y, mapping[colors[y * self.stored_width + x]])
        dst = self.pixel_offset + 8
        if self.linear:
            self.data[dst:dst + len(memory)] = memory
        else:
            for y in range(self.h32):
                for x in range(self.w32):
                    a = _addr32(self.w32, x, y)
                    self.data[dst:dst + 4] = memory[a:a + 4]
                    dst += 4
        for i in range(self.colors):
            entry = palette[i] if i < len(palette) else (0, 0, 0, 0)
            self.data[self._entry(i):self._entry(i) + 4] = bytes(entry)

    def sprite(self, index):
        """File offset of a sprite rectangle: x, y, width, height (u16), what the game cuts out as piece `index`."""
        info, count = struct.unpack_from("<H", self.data, 4)[0], struct.unpack_from("<H", self.data, 0x10)[0]
        if self.data[:4] != b"HGPT" or 0x1C + 8 * count > info or not 0 <= index < count:
            raise ValueError(f"no sprite rectangle {index}")
        return 0x1C + 8 * index

    def set_sprite(self, index, rect):
        struct.pack_into("<4H", self.data, self.sprite(index), *rect)

    def to_bytes(self):
        return bytes(self.data)


def nearest(unique, palette):
    """{colour: index of the closest palette entry}."""
    return {c: min(range(len(palette)), key=lambda i: sum((palette[i][k] - c[k]) ** 2 for k in range(4)))
            for c in unique}


def error(colors, palette, mapping):
    """Total squared error, counting each distinct colour once times its number of pixels."""
    counts = {}
    for c in colors:
        counts[c] = counts.get(c, 0) + 1
    return sum(n * sum((palette[mapping[c]][k] - c[k]) ** 2 for k in range(4)) for c, n in counts.items())


def quantize(colors, limit=256):
    """(palette, {colour: index}) for RGBA tuples; median cut when there are more than `limit`."""
    counts = {}
    for c in colors:
        counts[c] = counts.get(c, 0) + 1
    unique = list(counts)
    if len(unique) <= limit:
        return unique, {c: i for i, c in enumerate(unique)}
    # Median cut weighted by pixel counts: split the box with the most pixels x widest span at its
    # weighted median, so large smooth areas (gradients) get their share of the palette.
    def score(box):
        spans = [max(c[k] for c in box) - min(c[k] for c in box) for k in range(4)]
        return sum(counts[c] for c in box) * max(spans), spans

    def entry(box):
        spans = [max(c[k] for c in box) - min(c[k] for c in box) for k in range(4)]
        weight = sum(counts[c] for c in box)
        return [weight * max(spans) if len(box) > 1 else -1, spans, box]

    entries = [entry(unique)]
    while len(entries) < limit:
        best = max(range(len(entries)), key=lambda i: entries[i][0])
        score, spans, box = entries[best]
        if score < 0:
            break
        entries.pop(best)
        axis = spans.index(max(spans))
        box.sort(key=lambda c: c[axis])
        total, run, half = sum(counts[c] for c in box), 0, 1
        for i, c in enumerate(box):
            run += counts[c]
            if run * 2 >= total:
                half = min(max(i + 1, 1), len(box) - 1)
                break
        entries += [entry(box[:half]), entry(box[half:])]
    boxes = [e[2] for e in entries]
    palette = []
    for box in boxes:
        total = sum(counts[c] for c in box)
        palette.append(tuple(round(sum(c[k] * counts[c] for c in box) / total) for k in range(4)))
    mapping = {}
    for c in unique:
        mapping[c] = min(range(len(palette)),
                         key=lambda i: sum((palette[i][k] - c[k]) ** 2 for k in range(4)))
    return palette, mapping


def composite(base, base_width, image, width, height, x0, y0):
    """Paint RGBA `image` over RGBA `base` at (x0, y0) with alpha blending; returns new bytes."""
    out = bytearray(base)
    base_height = len(base) // (4 * base_width)
    for y in range(height):
        for x in range(width):
            bx, by = x0 + x, y0 + y
            if not (0 <= bx < base_width and 0 <= by < base_height):
                continue
            s = image[(y * width + x) * 4:(y * width + x) * 4 + 4]
            d = (by * base_width + bx) * 4
            sa = s[3] / 255.0
            da = out[d + 3] / 255.0
            oa = sa + da * (1 - sa)
            if oa <= 0:
                out[d:d + 4] = b"\0\0\0\0"
                continue
            for k in range(3):
                out[d + k] = round((s[k] * sa + out[d + k] * da * (1 - sa)) / oa)
            out[d + 3] = round(oa * 255)
    return bytes(out)
