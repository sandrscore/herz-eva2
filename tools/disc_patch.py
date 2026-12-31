#!/usr/bin/env python3
"""Write what a mod changes in a file of the disc, without the file itself (notes/MODS.md).

native/desktop/change.c applies it to the player's own file. All numbers are little-endian u32:

    "E2DISC1\\0", size of the original, size and CRC32 of the new file
    until the new file is complete: number of new bytes, these bytes, number of bytes to copy, their place in the original"""
import argparse
from pathlib import Path
import struct
import zlib

TAG = b"E2DISC1\0"
HEAD = struct.Struct("<8s3I")
STEP = 8                    # places of the original that are looked up
KEY = 16                    # bytes that must be the same to look closer
SHORTEST = 24               # a copy takes 8 bytes and ends a run of new ones


def same(a, i, b, k):
    """How many bytes from a[i] and b[k] on are equal"""
    most, n, step = min(len(a) - i, len(b) - k), 0, 64
    while n < most:
        size = min(step, most - n)
        if a[i + n:i + n + size] == b[k + n:k + n + size]:
            n += size
            step *= 2
        elif size == 1:
            break
        else:
            step = size // 2
    return n


def make(old, new):
    old, new = bytes(old), bytes(new)
    places = {}
    for i in range(0, len(old) - KEY + 1, STEP):
        places.setdefault(old[i:i + KEY], i)
    out = bytearray(HEAD.pack(TAG, len(old), len(new), zlib.crc32(new)))
    start = at = shift = 0              # new bytes begin at `start`. The last copy came from its own place + shift
    while start < len(new):
        found = None
        while at < len(new):
            key = new[at:at + KEY]
            for i in (at + shift, places.get(key)):
                if i is not None and 0 <= i < len(old) and old[i:i + KEY] == key:
                    n = same(old, i, new, at)
                    back = 0
                    while back < min(at - start, i) and old[i - back - 1] == new[at - back - 1]:
                        back += 1
                    if n + back >= SHORTEST and (not found or n + back > found[2]):
                        found = at - back, i - back, n + back
            if found:
                break
            at += 1
        to, source, n = found or (len(new), 0, 0)
        out += struct.pack("<I", to - start) + new[start:to] + struct.pack("<II", n, source)
        start = at = to + n
        shift = source - to
    return bytes(out)


def apply(old, patch):
    tag, was, size, crc = HEAD.unpack_from(patch)
    if tag != TAG or was != len(old):
        raise ValueError("the patch is for another file")
    new, at = bytearray(), HEAD.size
    while len(new) < size:
        n, = struct.unpack_from("<I", patch, at)
        new += patch[at + 4:at + 4 + n]
        count, source = struct.unpack_from("<II", patch, at + 4 + n)
        new += old[source:source + count]
        at += 12 + n
    if at != len(patch) or len(new) != size or zlib.crc32(new) != crc:
        raise ValueError("damaged patch, or one for another file")
    return bytes(new)


def original(disc, name):
    """The disc's file DIR/NAME, whatever its capitals, or None"""
    path = Path(disc)
    for part in name.split("/"):
        path = next((p for p in path.iterdir() if p.name.lower() == part.lower()), None) if path.is_dir() else None
        if not path:
            return None
    return path


def checked(old, new):
    patch = make(old, new)
    if apply(old, patch) != new:
        raise AssertionError("the patch does not give the new file")
    return patch


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("original", type=Path)
    parser.add_argument("new", type=Path)
    parser.add_argument("patch", type=Path, nargs="?", help="NEW.patch without it")
    args = parser.parse_args()
    target = args.patch or args.new.with_name(args.new.name + ".patch")
    target.write_bytes(checked(args.original.read_bytes(), args.new.read_bytes()))
    print(f"{target}: {target.stat().st_size} bytes for {args.new.stat().st_size}")
