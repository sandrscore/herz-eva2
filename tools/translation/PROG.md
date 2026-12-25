# Program strings (text/PROG/*.json)

Japanese strings inside the main ELF's data segment and the `PROG/*.BIN`
overlays (loaded at 0x1F00000). `eva2_text.py extract` finds them; the
translation replaces each in place.

## Room (`max`)

- By default `max` is the original byte length. Code that uses a string has its
  address compiled in, and some callers copy literals with fixed-length inline
  copies: FREE 0x1F0BEE0 copies the 7-byte "………" with lwl/lwr. So the padding
  after a string is not used.
- A string reached only through a data table may get more room: the zero
  padding up to the next 8-byte boundary, capped by hand. Extraction keeps a
  larger `max` that was set by hand.
  - The item table at 0x1DCD00 (63 records of 28 bytes: name, description,
    caption, use message, then three numbers; getters FUN_001652f0/310/330/350)
    has this.
  - Names are capped at 20 bytes, captions at 40, descriptions at 86 and use
    messages at 60: the longest Japanese of each kind, in case a buffer was
    sized for it.

- Generally, a string reached only through data (no address in any generated
  code, ELF or overlay) gets the padding to the next 8-byte boundary, with
  `width = max`.
- A string whose address code only passes as a pointer may get its padding
  too, by hand, once the call is read: bubble labels set through
  `FUN_00161178(slot, text)` and picker prompts through FREE `FUN_01F05540`.
  `apply` still refuses if the padding is not zero.
- The reference scan reports some false hits: a stale `lui` base reused by a
  later `lw`/`sw` offset. 目障り/ほっておけない/少しは興味あり looked
  code-referenced this way; only the attitude table reaches them.
- In the desktop game a text in the C source has room for twice its length, and
  the short copies above are ordinary calls. `max` still applies to all texts, because the
  tools cannot tell which kind an entry is.

## Moving a string (`moved_to`, `pointers`)

- When even that is too short, the English goes into the bytes of an
  unreferenced debug string: no code or data references it anywhere (292 in
  the ELF).
- Every data pointer to the original (`pointers`) is retargeted. The build
  checks that each still holds the original address, and the original string
  stays as it was.
- Used for address forms such as 冬月 → "Fuyutsuki" (7 bytes of room, 9
  needed).

## Address forms

- `FUN_001695d8(speaker, character)` reads the table at 0x1DE1B0: 17 rows of
  17 pointers. Row 0 is the narration's plain names; each speaker's own slot
  is their pronoun ("me").
- Empty slots are special-cased in code with random or flag-dependent picks
  (see the 2026-10-15 entry in CURRENT_STATE.md).
- Users: the free-roam `$a`/`$b`/`$c` expander (FUN_00162210) and MW.

## Evaluation window (free roam)

- FREE `0x1F05EC0` opens an 18 × 4 window: the title `%s's opinion of %s`
  (0x1F903F8) and one row per axis (0x1F90418/430/448, 19 bytes each, their
  addresses in code).
- A row is `label %-4D ％ arrow attitude`: the arrow is a `%Ni` icon from the
  table at 0x1F7C988, the attitude comes from the table at 0x1F7C8F8 (3 axes ×
  12, best first; the two middle ones are 無関心).
- The row's 19 bytes leave 7 for the label, so the axes are "Friend",
  "Love" and "Care" (友情/愛情/親愛), padded to 6 so the numbers line up.
- The same function prints the A.T. change and mood messages.

## Bubble labels

- `FUN_00161178(slot, text)` sets a choice bubble's label (`FUN_001612D8`
  is the printf form). A label of up to 16 bytes on one line is measured for
  the bubble; longer or two-line labels use the default size. Japanese lines
  reach 16 half-width units.
- The menus are tables in FREE: ask (0x1F7CA80), request/give/message/tell
  and money amounts (0x1F7CD10), consult (0x1F7CEE8); the main menu
  (Options/Cancel/Status/Secrets) is set in FREE `0x1F786F8`.
- The message label is `Say "%s"%s`, filled from the tell list (0x1F7CD40).
  The second `%s` is a newline once the phrase reaches 10 bytes, so the
  phrases stay at 9 or fewer.

## Whereabouts and search (free roam)

- The Intelligence Bureau phone call (FREE `0x1F0DE68`) has the player pick
  a person in a window titled 0x1F93C18 ("Locate someone", FREE `0x1F0DC28`).
  It then fills `$o` with a formal title (switch `0x1F0D860`, strings
  0x1F93868–0x1F939A8) and `$p` with a place (switch `0x1F0D9C8`, or the
  hospital string 0x1F93C30). The line is IMTEXT 0238:17 "Location of $o: $p.".
  - Titles are lower-case where they take "the" ("the Third Child").
  - Places are capitalised nouns or states ("Cage 7", "Moving within NERV",
    "Unknown").
- The switches return pointers, so every title and place gets its padding
  as room (7–31 bytes).
- Search (FREE `0x1F0E448`): "Found %s." with the item name from the ELF
  item table, "Your items are full…", and "Found nothing." (that last one was
  auto-marked as debug text by mistake).

## Action choices (FREE and BATTLE)

- Both overlays carry the same table of 956 pairs (line 1, line 2): FREE
  0x1F82D10, BATTLE 0x1F5B278. Each half is its own string. The labels are
  formatted with `%s\n%s` for the bubbles (FREE `0x1F3AAF0`) or `%s%s`
  (`0x1F3AB88`), which joins the halves with no space. That second form feeds
  the debug parameter panel (`現在ＩＭ：%s`); its other callers are unchecked.
- The bubble wraps each half after 16 half-width units, mid-word ("Open the curtain" / "s",
  exampleSCs/curtainsTextOption.png), so every half carries `width` 16 (or none: then `check`
  holds it to the Japanese, which is at most 16). The padding room (`max`) can be larger.
- FREE `0x1F3AC78` then replaces 能動者 (the actor) and 受動者 (the other
  party) with a name from the table at FREE 0x1F859E0 (English, up to 9
  characters). The English keeps these Japanese words as placeholders:
  "Scold 受動者", "受動者:⏎hug", "受動者's tense⏎talk: cut in".
- A half used in several pairs must read right with each partner: 受動者に
  is "受動者:" for 13 different second lines, ちょっと is "A bit" (+ "busy,
  not now!", "hard, I guess", "full of myself").
- NPC/system rows (ＮＰＣ…専用, システム：, …のＡＴ１, 補完処理：) are internal
  and marked skip.
- Translating the BATTLE copy fills the FREE copy through `put`'s repeats.

## What characters are doing (FREE)

- A second table, FREE 0x1F84AF0 (indexed like the action table; getters
  `0x1F3AAC8`/`0x1F3AC18`, with placeholder swap `0x1F3AC30`), holds one
  "doing" phrase per action ("受動者を見ている" → "Looking at 受動者").
- FREE `0x1F75AC8` prints it as a 24-byte label centred above the character.
  The buffer is cut at 24 bytes, so a phrase must fit in 24 after 受動者 becomes
  a name (up to 9 letters).

## Condition and need text (FREE)

- Gauge texts at 0x1FB5318 (Bath, WC, Sleep, Thirst, Hunger; worst to
  best), need thoughts at 0x1FB45B0, and the "そんな事より…" refusals (two
  copies, 0x1F92DA8 and 0x1FAE658) when a need blocks an action.

## Battle (BATTLE overlay)

- Commands, sortie and deployment messages, the A.T. tutorial (FREE-style
  pages with `$n`), Kaworu's battle choices (bubbles, 16 units × 2 lines),
  weapon and attack names with their 3-line descriptions (18 units), and
  status labels.
- The attack table records hold an internal label ("ＥＶＡのＸ",
  "サキエルのパンチ"), the display name and the description; only the last two
  are translated.
- `check` counts `$n` as a line break, like `⏎`.
- Debug lists (test menus, numbered event IDs, demo-viewer lists, flags,
  formulas) are marked skip by hand.

## Windows (`width`, `lines`)

- Text windows come from FUN_0016b728(x, y, columns, rows, parent, …), with
  columns in full-width characters, i.e. 2 half-width units each. Known sizes:

  | Caller | Columns × rows | Use |
  |---|---|---|
  | FREE 0x1F77B28 | 15 × 3 | item description; wraps by itself |
  | FREE 0x1F79020 | 21 × 2 | |
  | FREE 0x1F7A380 | 18 × 5, 18 × 2 | |
  | FREE 0x1F77868 | 21 × 12 | Secrets text (FREE/F2INFO.BIN, format `info`), paged at `$n` |

- The Secrets topic list (ELF 0x20D200–0x20D370) wraps after 20 half-width units, and a wrapped name
  pushes the last entry out of the box and shifts the highlight (exampleSCs/secretsENG_1_1-3.png).
  Those entries carry `width` 20, `lines` 1.
  | ELF FUN_0017dd70 | 28 × 4 | |

  The two hand-broken item descriptions only fit 3 lines if the window wraps by
  itself at 15 columns, which confirms the reading.
- An entry with `width`/`lines` is wrapped at word boundaries by the tools (the
  game would break words). `check` then counts lines against the window
  instead of the Japanese.
- Item names (20), captions (40) and use messages (34) are one line each.

## Debug text

- Extraction marks developer text `"skip"` with a regex (logs, asserts, numbered
  debug menus, ASCII labels).
- It can be wrong both ways. FREE 0x1F90368/0x1F90390, the A.T. change messages,
  matched it (printf plus a trailing newline) but are on screen in free roam.
- `%%%dp…%%%dp` in them builds the game's `%Np` colour code around the number;
  keep it as written.
- Code references don't tell debug from on-screen text: the memory-card
  messages use the same window API (FUN_0014c5d0/14c6b0) as debug viewers.
