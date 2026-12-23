"""Turn translated text into EVA2 text bytes: wrap, paginate, encode, check.

The game draws Shift-JIS: two-byte characters full width, single-byte ASCII
half width (verified in game, eva2_export/evidence/translation-01). Widths here
are in half-width units: ASCII 1, everything else 2, an icon (%1i) 2, a
%s (a name the game fills in, e.g. a weapon) NAME_WIDTH.

Control codes are kept verbatim and must survive translation:
    \\n        line break
    ▽ / $n     page break (wait for a button) in events / free-roam text
    %1i-%11i  inline icons (buttons, arrows)
    \x16\x01..  the same icons as raw bytes (battle help bars); keep them as they are
    %s        a name filled in by the game (battle messages); keep the count
    %         any other "%" is written as the full-width "％" (the game would read a code)
    $a $b ...  other inline controls; keep them where they are. Most are filled in by
               the game (names, places, numbers) and get the room in FILL_WIDTH: the
               game wraps after the filled-in text, mid-word ("Shinji has been
               discharged from th|e", exampleSCs/shinjiHospitalMessage.png). With the
               runtime's word wrap (layout(runtime_wrap=True)) such a line is written
               whole when its longest form fits the page, and the game breaks it.

In a translation, a blank line starts a new page; lines longer than the box
are wrapped at spaces, and a page with too many lines continues on a new page.
A "\\n" written by the translator is a forced line break.
"""

import re
import unicodedata

TOKEN = re.compile(r"%\d+i|%s|\$[a-zA-Z]")
ICON = re.compile(r"%\d+i")
RAW_ICON = re.compile("\x16[\x01-\x0f]")
NAME = re.compile(r"%s")
# An ASCII "%" that starts no code. The game reads "%" as a code and drops it with the next
# character ("20% of" drew "20of", exampleSCs/engNoSpaceNumbers.png); the Japanese script
# always writes the full-width "％".
STRAY_PERCENT = re.compile(r"%(?!\d+i|s)")
# Room left for a %s. The names are not measured yet; Japanese weapon names
# run about 8 full-width characters.
NAME_WIDTH = 16
# Room for the "$x" codes the game fills in: the longest English it can put
# there. $a/$b/$c are address forms (ELF table 0x1DE1B0: "Commander Ikari");
# $l a plain name ("Fuyutsuki"); $o a person, title or item ("Inspector Ryoji
# Kaji"; item names are capped at 20 bytes); $p a person or count (the places,
# up to 28, only fill IMTEXT 0238:17, which breaks before $p); $q an attitude ("Always on
# mind"); $e an Angel ("Armisael"); $d/$f-$j an Angel number, area or amount.
# $n, $m and $x are controls and take no room.
FILL_WIDTH = {"$a": 15, "$b": 15, "$c": 15, "$l": 9, "$o": 20, "$p": 20, "$q": 14, "$e": 8,
              "$d": 4, "$f": 4, "$g": 4, "$h": 4, "$i": 4, "$j": 4}

# Typography that has no half-width form in Shift-JIS.
ASCII_FOR = {
    "‘": "'", "’": "'", "“": '"', "”": '"', "–": "-", "—": "--",
    "…": "...", " ": " ", "　": " ",
}


def width(text):
    """Half-width units of one line."""
    units = 0
    for piece in TOKEN.split(text):
        units += sum(1 if ord(c) < 0x80 or 0xFF61 <= ord(c) <= 0xFF9F else 2 for c in piece)
    fills = sum(FILL_WIDTH.get(code, 0) for code in re.findall(r"\$[a-zA-Z]", text))
    return units + 2 * len(ICON.findall(text)) + NAME_WIDTH * len(NAME.findall(text)) + fills


def normalize(text):
    """Map typographic characters to what the game can draw half width."""
    text = "".join(ASCII_FOR.get(c, c) for c in text)
    out = []
    for c in text:
        if ord(c) < 0x80:
            out.append(c)
            continue
        try:
            c.encode("cp932")
            out.append(c)
        except UnicodeEncodeError:
            base = unicodedata.normalize("NFKD", c).encode("ascii", "ignore").decode()
            if not base:
                raise ValueError(f"character {c!r} (U+{ord(c):04X}) cannot be shown by the game")
            out.append(base)
    return "".join(out)


def percent_signs(text):
    """Game text (not program printf formats): a plain "%" becomes the full-width "％"."""
    return STRAY_PERCENT.sub("％", text)


def wrap_line(line, limit):
    """Split one line at spaces so each piece fits `limit` units."""
    if width(line) <= limit:
        return [line]
    lines, current = [], ""
    for word in re.split(r"(?<= )", line):
        if current and width(current + word.rstrip()) > limit:
            lines.append(current.rstrip())
            current = ""
        while width(word.rstrip()) > limit:      # one word longer than the box
            cut = limit
            while width(word[:cut]) > limit:
                cut -= 1
            lines.append(word[:cut])
            word = word[cut:]
        current += word
    if current.strip():
        lines.append(current.rstrip())
    return lines


def boxes(lines):
    """Split a page's lines at `$m`: the narration after it opens its own box (Japanese pages
    hold 3 lines on each side of a `$m`, never more than 3 without one)."""
    groups = [[]]
    for line in lines:
        groups[-1].append(line)
        if line.endswith("$m"):
            groups.append([])
    return [group for group in groups if group]


def has_fill(line):
    """True if the game fills text into the line (a name, item or number of unknown length)."""
    return bool(NAME.search(line)) or any(FILL_WIDTH.get(code, 0) for code in re.findall(r"\$[a-zA-Z]", line))


def layout(english, page_token, line_limit, page_lines, trailing_newline, runtime_wrap=False):
    """English as the game's text: wrapped lines, page tokens, trailing newline.

    With `runtime_wrap` (the mod's "word-wrap" runtime feature breaks lines between words in
    game), a line the game fills text into is written whole when the pieces it would need with the
    longest fills fit on the current page: the game then breaks it at its real length, in no more
    lines than that, and the pages stay as they were ("Hikari showed Shinji Necklace." instead of
    breaking before each fill, exampleSCs/showedItemENG.png)."""
    english = normalize(english.replace("\r\n", "\n")).strip("\n")
    pages = []
    for block in re.split(r"\n\s*\n", english):
        page, used = [], 0
        for raw in block.split("\n"):
            raw = raw.strip()
            pieces = wrap_line(raw, line_limit)
            start = 0 if used == page_lines else used
            whole = (runtime_wrap and len(pieces) > 1 and has_fill(raw) and start + len(pieces) <= page_lines
                     and not any(piece.endswith("$m") for piece in pieces[:-1]))
            for line in [raw] if whole else pieces:
                if used == page_lines:
                    pages.append(page)
                    page, used = [], 0
                page.append(line)
                used += len(pieces) if whole else 1
                if line.endswith("$m"):     # the narration after it opens its own box
                    used = 0
        pages.append(page)
    text = (page_token + "\n").join("\n".join(page) for page in pages)
    return text + ("\n" if trailing_newline else "")


def encode(text):
    return text.encode("cp932")


def check(japanese, english):
    """Problems that would break the game or lose meaning (list of strings)."""
    problems = []
    if sorted(ICON.findall(japanese)) != sorted(ICON.findall(english)):
        problems.append(f"icons differ: {ICON.findall(japanese)} vs {ICON.findall(english)}")
    if sorted(RAW_ICON.findall(japanese)) != sorted(RAW_ICON.findall(english)):
        problems.append(f"raw icons differ: {RAW_ICON.findall(japanese)} vs {RAW_ICON.findall(english)}")
    if len(NAME.findall(japanese)) != len(NAME.findall(english)):
        problems.append(f"%s count differs: {len(NAME.findall(japanese))} vs {len(NAME.findall(english))}")
    lost = sorted(set(t for t in TOKEN.findall(japanese) if not ICON.match(t) and t != "$n" and t != "%s")
                  - set(TOKEN.findall(english)))
    if lost:
        problems.append(f"control codes missing: {' '.join(lost)}")
    try:
        normalize(english)
    except ValueError as error:
        problems.append(str(error))
    return problems
