"""The pack's file format, EVA2HD03. native/desktop/hd.c reads it in the game.

All numbers are little-endian.

    "EVA2HD03", u32 entries, u32 index bytes, u32 CRC32 of the index, u64 place of the fonts or 0
    index: for each entry
        u32 width, height, scale, u32 CRC32 of the reference and of the artwork (unpacked),
        u32 packed bytes of each, u64 place of the reference, with the artwork right after it,
        then three rows of the reference as they are, at 1/4, 2/4 and 3/4 of its height
    the packed pictures, then the fonts of glyphs.py

A picture is cut into strips of STRIP rows, which the game unpacks on several threads. It holds
a u32 length for each strip, then the strips. In a strip, red and blue have green taken off, every
row but the first has the one above taken off, and the four channels follow one another. That is
then one LZ4 block. Nothing is lost.
"""

import struct
import zlib

import lz4.block
import numpy as np

TAG = b"EVA2HD03"
HEADER = struct.Struct("<8s3IQ")
ENTRY = struct.Struct("<7IQ")
STRIP = 64
SAMPLES = 3
LIMIT = 16384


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
    """What write() needs of one entry: its fields, its sample rows and its packed pictures."""
    a, b = pack_picture(reference, w, h), pack_picture(art, w * scale, h * scale)
    samples = b"".join(
        reference[y * w * 4 : (y + 1) * w * 4] for y in (h * (i + 1) // (SAMPLES + 1) for i in range(SAMPLES))
    )
    return (w, h, scale, zlib.crc32(reference), zlib.crc32(art), len(a), len(b)), samples, a + b


def write(f, sizes, entries, fonts=None):
    """`sizes` are the (width, height) of all entries, which come from pack_entry in that order."""
    length = sum(ENTRY.size + w * 4 * SAMPLES for w, h in sizes)
    at = HEADER.size + length
    f.seek(at)
    index = bytearray()
    for fields, samples, data in entries:
        index += ENTRY.pack(*fields, at) + samples
        f.write(data)
        at += len(data)
    if len(index) != length:
        raise ValueError("the index has the wrong size")
    if fonts:
        f.write(fonts)
    f.seek(0)
    f.write(HEADER.pack(TAG, len(sizes), length, zlib.crc32(index), at if fonts else 0) + index)


def read(f):
    """Yield (width, height, scale, reference, art) of each entry. Checks all of the file."""
    try:
        tag, count, length, crc, fonts = HEADER.unpack(f.read(HEADER.size))
    except struct.error as error:
        raise ValueError("truncated pack") from error
    if tag != TAG or not 0 < count <= LIMIT:
        raise ValueError("bad header")
    index = f.read(length)
    if len(index) != length or zlib.crc32(index) != crc:
        raise ValueError("damaged index")
    pos, end = 0, HEADER.size + length
    for _ in range(count):
        w, h, scale, *crcs, first, second, at = ENTRY.unpack_from(index, pos)
        samples = index[pos + ENTRY.size :][: w * 4 * SAMPLES]
        pos += ENTRY.size + w * 4 * SAMPLES
        if not (0 < w <= 1024 and 0 < h <= 1024 and scale in (2, 3, 4)) or at != end:
            raise ValueError("bad entry")
        f.seek(at)
        reference = unpack_picture(f.read(first), w, h)
        art = unpack_picture(f.read(second), w * scale, h * scale)
        if [zlib.crc32(reference), zlib.crc32(art)] != crcs:
            raise ValueError("bad checksum")
        for i in range(SAMPLES):
            y = h * (i + 1) // (SAMPLES + 1)
            if samples[i * w * 4 : (i + 1) * w * 4] != reference[y * w * 4 : (y + 1) * w * 4]:
                raise ValueError("bad sample rows")
        end = at + first + second
        yield w, h, scale, reference, art
    if pos != length or fonts not in (0, end):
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
