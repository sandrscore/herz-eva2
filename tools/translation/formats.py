"""EVA2 text containers: parse into strings, and rebuild with new strings.

Strings are bytes in Shift-JIS (cp932) without their terminating NUL. Each
container keeps everything it does not understand byte-for-byte, so a rebuild
with unchanged strings reproduces the original file exactly.

BIND (GAME/IMTEXT.BIN, GAME/IMCODE.BIN, BTL/BTIMTEXT.BIN)
    "BIND", u16 size width (2 or 4), u16 count, u32 alignment, u32 data start,
    size[count]. Entry i starts at data start + the aligned sizes before it.

TEXT (each IMTEXT.BIN entry; free-roam conversations)
    "TEXT", u32 count, u32 table offset, u32 string area offset, then count
    pairs {u32 key, u32 record offset}; several keys can share a record.
    Records: u32 message id, u32 attribute, text, NUL, padded to 4 bytes.

EVS (*.evs members of EVENT/*.HAR and BTL/BEVENT.HAR; story events)
    ".EVS", u32 count, u32 record offset[count], records. A record is u16 type,
    u16 payload length, payload, padded to 4 bytes. Type 1 is a line of
    dialogue: u16 speaker, u16 0, u16 flags, u16 0, u32 voice id, text, NUL.
    Type 149 is a choice menu: text (options separated by "／"), NUL.

MW (GAME/MW001.DAT … MW016.DAT; one per speaker, free-roam memory talk)
    u32 0, u32 section table size, u32 table size + index size, then pairs
    {u32 section id, u32 index offset} (the last pair, id 0, marks the end of
    the indexes). The indexes follow the pairs: per section, u32 pool offsets
    of its groups. The string pool follows the indexes. A group is a list of
    variants, each text + NUL, ended by 0x01 NUL; the game says one variant
    at random (an empty variant says nothing). See tools/translation/MW.md.

Program strings (the ELF's data segment, PROG/*.BIN overlays at 0x1F00000)
    NUL-terminated Shift-JIS strings inside the program images. They are
    replaced in place: the code that uses them has their addresses compiled
    in, and some copy them with fixed-length inline copies, so a replacement
    never grows past the original bytes. See `sjis_strings`.
"""

import re
import struct


def _align(value, alignment):
    return (value + alignment - 1) // alignment * alignment


class Bind:
    def __init__(self, data):
        magic, self.width, count, self.alignment, self.start = struct.unpack_from("<4sHHII", data)
        if magic != b"BIND" or self.width not in (2, 4):
            raise ValueError("not a BIND container")
        sizes = struct.unpack_from(f"<{count}{'H' if self.width == 2 else 'I'}", data, 16)
        self.prefix = bytes(data[:self.start])
        self.entries = []
        pos = self.start
        for size in sizes:
            self.entries.append(bytes(data[pos:pos + size]))
            pos += _align(size, self.alignment)
        self.tail = bytes(data[pos:])

    def to_bytes(self):
        out = bytearray(self.prefix)
        limit = 0xFFFF if self.width == 2 else 0xFFFFFFFF
        sizes = []
        for entry in self.entries:
            if len(entry) > limit:
                raise ValueError("BIND entry too large for its size field")
            sizes.append(len(entry))
            out += entry + b"\0" * (_align(len(entry), self.alignment) - len(entry))
        struct.pack_into(f"<{len(sizes)}{'H' if self.width == 2 else 'I'}", out, 16, *sizes)
        return bytes(out + self.tail)


class TextChunk:
    """A TEXT chunk: records in file order, each {offset, id, attr, text, keys}."""

    def __init__(self, data):
        magic, count, self.table, self.strings = struct.unpack_from("<4sIII", data)
        if magic != b"TEXT":
            raise ValueError("not a TEXT chunk")
        self.head = bytes(data[16:self.table])
        self.pairs = [list(struct.unpack_from("<4sI", data, self.table + 8 * i)) for i in range(count)]
        self.between = bytes(data[self.table + 8 * count:self.strings])
        self.records = []
        pos = self.strings
        while pos + 8 <= len(data):
            end = data.find(b"\0", pos + 8)
            if end < 0:
                break
            message, attr = struct.unpack_from("<II", data, pos)
            self.records.append({"offset": pos, "id": message, "attr": attr, "text": bytes(data[pos + 8:end])})
            nxt = _align(end + 1, 4)
            if nxt == pos:
                break
            pos = nxt
        self.tail = bytes(data[pos:])
        known = {r["offset"] for r in self.records}
        if any(offset not in known for _key, offset in self.pairs):
            raise ValueError("TEXT table points between records")

    def keys(self, record):
        return [key.hex() for key, offset in self.pairs if offset == record["offset"]]

    def to_bytes(self):
        body = bytearray()
        moved = {}
        for record in self.records:
            moved[record["offset"]] = self.strings + len(body)
            chunk = struct.pack("<II", record["id"], record["attr"]) + record["text"] + b"\0"
            body += chunk + b"\0" * (_align(len(chunk), 4) - len(chunk))
        out = bytearray(struct.pack("<4sIII", b"TEXT", len(self.pairs), self.table, self.strings))
        out += self.head
        for key, offset in self.pairs:
            out += struct.pack("<4sI", key, moved[offset])
        out += self.between + body + self.tail
        return bytes(out)


class Evs:
    """An event script: records in order, each {type, payload}."""

    DIALOGUE = 1
    CHOICES = 149

    def __init__(self, data):
        magic, count = struct.unpack_from("<4sI", data)
        if magic != b".EVS":
            raise ValueError("not an EVS script")
        offsets = struct.unpack_from(f"<{count}I", data, 8)
        if offsets and offsets[0] != 8 + 4 * count:
            raise ValueError("EVS records do not follow the offset table")
        self.records = []
        end = 8 + 4 * count
        for i, offset in enumerate(offsets):
            kind, length = struct.unpack_from("<HH", data, offset)
            self.records.append({"type": kind, "payload": bytes(data[offset + 4:offset + 4 + length]),
                                 "pad": bytes(data[offset + 4 + length:offsets[i + 1] if i + 1 < count
                                                    else _align(offset + 4 + length, 4)])})
            end = offset + 4 + length + len(self.records[-1]["pad"])
        self.tail = bytes(data[end:])

    def text(self, record):
        """(prefix, text) of a text-bearing record, or None."""
        payload = record["payload"]
        if record["type"] == self.DIALOGUE and len(payload) > 12:
            return payload[:12], payload[12:].split(b"\0", 1)[0]
        if record["type"] == self.CHOICES:
            return b"", payload.split(b"\0", 1)[0]
        return None

    def set_text(self, record, text):
        prefix, old = self.text(record)
        rest = record["payload"][len(prefix) + len(old) + 1:]
        record["payload"] = prefix + text + b"\0" + rest
        if len(record["payload"]) > 0xFFFF:
            raise ValueError("EVS record too long")
        record["pad"] = b"\0" * (_align(4 + len(record["payload"]), 4) - 4 - len(record["payload"]))

    def to_bytes(self):
        offsets, body = [], bytearray()
        base = 8 + 4 * len(self.records)
        for record in self.records:
            offsets.append(base + len(body))
            body += struct.pack("<HH", record["type"], len(record["payload"])) + record["payload"] + record["pad"]
        return struct.pack(f"<4sI{len(offsets)}I", b".EVS", len(offsets), *offsets) + bytes(body) + self.tail


class Mw:
    """A memory-talk phrase file: sections of groups of variants."""

    def __init__(self, data):
        zero, table_size, index_end = struct.unpack_from("<III", data)
        if zero != 0 or table_size % 8 or 12 + table_size > len(data):
            raise ValueError("not an MW file")
        pairs = [struct.unpack_from("<II", data, 12 + 8 * i) for i in range(table_size // 8)]
        if pairs[-1][0] != 0 or 12 + index_end > len(data):
            raise ValueError("not an MW file")
        self.head = bytes(data[:12 + table_size])
        self.index_base = 12 + table_size
        self.pool_base = 12 + index_end
        bounds = sorted(offset for _sid, offset in pairs)
        self.sections = {}      # id -> [pool offset of each group]
        for sid, offset in pairs[:-1]:
            end = min(b for b in bounds if b > offset)
            self.sections[sid] = list(struct.unpack_from(f"<{(end - offset) // 4}I", data,
                                                         self.index_base + offset))
        self.order = sorted(pairs[:-1], key=lambda pair: pair[1])
        pool = bytes(data[self.pool_base:])
        starts = sorted(set(o for groups in self.sections.values() for o in groups))
        self.lead = pool[:starts[0]] if starts else pool
        self.groups = {}        # pool offset -> {"variants": [bytes], "tail": bytes}
        for i, start in enumerate(starts):
            raw = pool[start:starts[i + 1] if i + 1 < len(starts) else len(pool)]
            variants, pos = [], 0
            while pos < len(raw) and not (raw[pos] == 1 and raw[pos + 1:pos + 2] == b"\0"):
                end = raw.index(b"\0", pos)
                variants.append(raw[pos:end])
                pos = end + 1
            self.groups[start] = {"variants": variants, "tail": raw[pos:]}

    def group(self, section, index):
        return self.groups[self.sections[section][index]]

    def to_bytes(self):
        pool, moved = bytearray(self.lead), {}
        for start in sorted(self.groups):
            moved[start] = len(pool)
            group = self.groups[start]
            pool += b"".join(v + b"\0" for v in group["variants"]) + group["tail"]
        index = bytearray()
        for sid, _offset in self.order:
            index += struct.pack(f"<{len(self.sections[sid])}I", *(moved[o] for o in self.sections[sid]))
        return self.head + bytes(index) + bytes(pool)


def _plausible_sjis(raw):
    """Shift-JIS a person wrote: kana, level-1 and level-2 kanji, full-width symbols, ASCII text,
    and the raw button icons 0x16 0x01-0x0F (battle help bars: "\\x16\\x01移動 \\x16\\x02終了")."""
    i, double = 0, 0
    while i < len(raw):
        c = raw[i]
        if c == 0x16 and i + 1 < len(raw) and 0x01 <= raw[i + 1] <= 0x0F:
            i += 2
            continue
        if 0xA1 <= c <= 0xDF:           # half-width katakana: almost always code bytes here
            return False
        if c >= 0x81:
            if i + 1 >= len(raw):
                return False
            code = c << 8 | raw[i + 1]
            if not (0x8140 <= code <= 0x84BE or 0x889F <= code <= 0x9FFC or 0xE040 <= code <= 0xEAA4):
                return False
            if not (0x40 <= raw[i + 1] <= 0xFC and raw[i + 1] != 0x7F):
                return False
            i += 2
            double += 1
        else:
            if c < 0x20 and c not in (0x09, 0x0A):
                return False
            i += 1
    if double == 1 and len(raw) == 2:     # one kana or kanji: a pronoun or name such as 僕 or 碇
        code = raw[0] << 8 | raw[1]
        return 0x829F <= code <= 0x8396 or 0x889F <= code <= 0x9FFC or 0xE040 <= code <= 0xEAA4
    return double >= 2


def _after_data(data, start, pos):
    """True when the bytes from the last NUL before pos hold a byte no text uses."""
    head = re.sub(rb"\x16[\x01-\x0f]", b"", data[max(data.rfind(b"\0", start, pos) + 1, start):pos])
    return any(c < 0x20 and c not in (0x09, 0x0A) or c == 0x7F or c in (0x80, 0xA0) or c >= 0xFD
               for c in head)


def sjis_strings(data, start=0, end=None, align=8):
    """[(offset, bytes)] of NUL-terminated Japanese strings in data[start:end].

    A string must start at an `align`-byte boundary after a NUL or after bytes that cannot be
    text (a table of numbers; else it could be the tail of a longer string), or at `start`. It
    must hold at least two full-width characters (or be a single kana or kanji) and only
    plausible Shift-JIS; this keeps out the instruction words that happen to decode as text."""
    end = len(data) if end is None else end
    found = []
    pos = start + (-start) % align
    while pos < end:
        if pos == start or data[pos - 1] == 0 or _after_data(data, start, pos):
            stop = data.find(b"\0", pos, end)
            if stop > pos:
                raw = bytes(data[pos:stop])
                if _plausible_sjis(raw):
                    try:
                        raw.decode("cp932")
                        found.append((pos, raw))
                        pos = stop + 1
                        pos += (-pos) % align
                        continue
                    except UnicodeDecodeError:
                        pass
        pos += align
    return found


def elf_data_ranges(data):
    """[(file offset, end, vaddr)] of the ELF's loadable, non-executable segments."""
    phoff, = struct.unpack_from("<I", data, 0x1C)
    count, = struct.unpack_from("<H", data, 0x2C)
    ranges = []
    for i in range(count):
        kind, offset, vaddr, _paddr, filesz, _memsz, flags, _align = struct.unpack_from("<8I", data, phoff + 32 * i)
        if kind == 1 and not flags & 1 and filesz:
            ranges.append((offset, offset + filesz, vaddr))
    return ranges
