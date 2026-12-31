"""The pack's file format, EVA2HD04. native/desktop/hd.c reads it in the game. A pack has nothing of the
original pictures and letters but fingerprints, by which the game knows them again.

All numbers are little-endian.

    "EVA2HD04", u32 entries, u32 index bytes, u32 CRC32 of the index, u64 place of the fonts or 0
    index: for each entry
        u32 width, height, scale of the original, u32 CRC32 of the artwork (unpacked), u32 its packed bytes, u64 its place,
        u64 fingerprints of the original: of all of it, and of its rows at 1/4, 2/4 and 3/4 of the height
    the packed artwork, then the letters of glyphs.py with a u64 fingerprint in place of each original

A picture is cut into strips of STRIP rows, which the game unpacks on several threads. It holds
a u32 length for each strip, then the strips. In a strip, red and blue have green taken off, every
row but the first has the one above taken off, and the four channels follow one another. That is
then one LZ4 block. Nothing is lost.
"""

import struct
import zlib

import lz4.block
import numpy as np

TAG = b"EVA2HD04"
HEADER = struct.Struct("<8s3IQ")
ENTRY = struct.Struct("<5I5Q")
STRIP = 64
SAMPLES = 3
LIMIT = 16384
FACTOR = np.uint64(0x9E3779B97F4A7C15)


def mix(total, value):
    with np.errstate(over="ignore"):
        total = (total ^ value) * FACTOR
    return total ^ (total >> np.uint64(32))


def row_marks(data, w):
    """A fingerprint of every row of w pixels"""
    rows = np.frombuffer(data, "<u4").reshape(-1, w)
    total = np.full(len(rows), w, np.uint64)
    for x in range(0, w - 1, 2):
        total = mix(total, rows[:, x] | rows[:, x + 1].astype(np.uint64) << np.uint64(32))
    return mix(total, rows[:, -1].astype(np.uint64)) if w % 2 else total


def marks(data, w, h):
    """The fingerprints of a w by h picture in the index"""
    rows = row_marks(data, w)
    total = np.uint64(h)
    for row in rows:
        total = mix(total, row)
    return (int(total), *(int(rows[h * (i + 1) // (SAMPLES + 1)]) for i in range(SAMPLES)))


def pack_letters(data):
    """The file of glyphs.py for the pack"""
    count, length, crc = struct.unpack_from("<3I", data)
    data = data[12:]
    if len(data) != length or zlib.crc32(data) != crc:
        raise ValueError("damaged letters")
    out, at = bytearray(), 0
    for _ in range(count):
        side = data[at]
        key, area = (side * side + 7) // 8, side * side * 16
        out += struct.pack("<BQ", side, int(row_marks(data[at + 1 : at + 1 + key].ljust(64, b"\0"), 16)[0]))
        at += 1 + key + area
        out += data[at - area : at]
    if at != length:
        raise ValueError("damaged letters")
    return struct.pack("<3I", count, len(out), zlib.crc32(out)) + out


def pack_picture(data, w, h):
    """`data` is w by h RGBA."""
    image = np.frombuffer(data, np.uint8).reshape(h, w, 4).copy()
    image[..., 0] -= image[..., 1]
    image[..., 2] -= image[..., 1]
    strips = []
    for y in range(0, h, STRIP):
        strip = image[y : y + STRIP].copy()
        strip[1:] -= image[y : y + STRIP - 1][: len(strip) - 1]
        planes = strip.transpose(2, 0, 1).tobytes()
        strips.append(lz4.block.compress(planes, mode="high_compression", compression=10, store_size=False))
    return struct.pack(f"<{len(strips)}I", *map(len, strips)) + b"".join(strips)


def unpack_picture(data, w, h):
    count = -(-h // STRIP)
    if len(data) < count * 4:
        raise ValueError("truncated picture")
    lengths = struct.unpack_from(f"<{count}I", data)
    at = count * 4
    if at + sum(lengths) != len(data):
        raise ValueError("wrong strip lengths")
    rows = []
    for i, length in enumerate(lengths):
        n = min(STRIP, h - i * STRIP)
        try:
            planes = lz4.block.decompress(data[at : at + length], uncompressed_size=n * w * 4)
        except lz4.block.LZ4BlockError as error:
            raise ValueError("damaged strip") from error
        if len(planes) != n * w * 4:
            raise ValueError("damaged strip")
        strip = np.frombuffer(planes, np.uint8).reshape(4, n, w).transpose(1, 2, 0)
        rows.append(np.cumsum(strip, axis=0, dtype=np.uint8))
        at += length
    image = np.concatenate(rows)
    image[..., 0] += image[..., 1]
    image[..., 2] += image[..., 1]
    return image.tobytes()


def pack_entry(w, h, scale, reference, art):
    """What write() needs of one entry: its fields, its fingerprints and its packed artwork."""
    data = pack_picture(art, w * scale, h * scale)
    return (w, h, scale, zlib.crc32(art), len(data)), marks(reference, w, h), data


def write(f, count, entries, letters=None):
    """`entries` come from pack_entry, `letters` from pack_letters."""
    length = ENTRY.size * count
    at = HEADER.size + length
    f.seek(at)
    index = bytearray()
    for fields, known, data in entries:
        index += ENTRY.pack(*fields, at, *known)
        f.write(data)
        at += len(data)
    if len(index) != length:
        raise ValueError("the index has the wrong size")
    if letters:
        f.write(letters)
    f.seek(0)
    f.write(HEADER.pack(TAG, count, length, zlib.crc32(index), at if letters else 0) + index)


def read(f):
    """Yield (width, height, scale, fingerprints of the original, art) of each entry. Checks all of the file."""
    try:
        tag, count, length, crc, fonts = HEADER.unpack(f.read(HEADER.size))
    except struct.error as error:
        raise ValueError("truncated pack") from error
    if tag != TAG or not 0 < count <= LIMIT:
        raise ValueError("bad header")
    index = f.read(length)
    if len(index) != length or length != ENTRY.size * count or zlib.crc32(index) != crc:
        raise ValueError("damaged index")
    end = HEADER.size + length
    for w, h, scale, crc, packed, at, *known in ENTRY.iter_unpack(index):
        if not (0 < w <= 1024 and 0 < h <= 1024 and scale in (2, 3, 4)) or at != end:
            raise ValueError("bad entry")
        f.seek(at)
        art = unpack_picture(f.read(packed), w * scale, h * scale)
        if zlib.crc32(art) != crc:
            raise ValueError("bad checksum")
        end = at + packed
        yield w, h, scale, tuple(known), art
    if fonts not in (0, end):
        raise ValueError("bad index")
    f.seek(end)
    if fonts:
        head = f.read(12)
        if len(head) != 12:
            raise ValueError("truncated fonts")
        count, length, crc = struct.unpack("<3I", head)
        data = f.read(length)
        if not 0 < count <= LIMIT or not 0 < length <= 128 << 20 or len(data) != length or zlib.crc32(data) != crc:
            raise ValueError("damaged fonts")
    if f.read(1):
        raise ValueError("unexpected data at end of pack")
