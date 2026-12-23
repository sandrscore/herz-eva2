# GAME/MW*.DAT: memory talk

Free-roam characters sometimes bring up something that happened ("memory
talk"). The game builds that line from phrase pieces in `GAME/MW001.DAT` …
`MW016.DAT`, one file per speaker. Findings come from the recompiled code
(`ps2xRuntime/src/runner/`, disassembly in the comments) and from the files.
Nothing here has been seen in game yet.

## Files

One per speaker, in the game's character order: 001 Shinji, 002 Asuka,
003 Rei, 004 Misato, 005 Gendo, 006 Fuyutsuki, 007 Ritsuko, 008 Maya,
009 Hyuga, 010 Aoba, 011 Kaji, 012 Hikari, 013 Toji, 014 Kensuke, 015 Kaworu,
016 Pen Pen. Each speaker's slot in section 6 is their own pronoun (僕, 私, ワシ…),
which confirms the order. Gendo, Fuyutsuki and Pen Pen have no feeling lines.

Layout: `formats.Mw`. It rebuilds all 16 files byte for byte. A group is a list of variants ended by
`01 00`. `FUN_0015e7a8(file, section, group)` picks one variant at random (an
empty variant says nothing).

| Section | Groups | Contents |
|---|---|---|
| 1, 2 | 8 | opener, chosen by sentence type (そういえば、 / あの…); 2 is the casual set |
| 3, 17 | 36, 1 | when (たった今、 … セカンド・インパクトの時、) |
| 4, 5 | 110 | where (家のリビング / リビング) |
| 15 | 3 | で after the place |
| 6 | 88 | how the speaker names someone or something (char id − 1): people, Evas, Angels, NERV, beer… |
| 16 | 1 | が after the subject |
| 7 | 63 | item actions (を食べた, を読んだ…) |
| 8 | 2136 | actions between characters (に近づいた, を無視した…) |
| 9, 10 | 8 | sentence endings (んです。 / んだ。) |
| 11-14 | 60 | how the speaker felt: 11 polite strong, 12 polite, 13 casual strong, 14 casual |

## The generator

- `FUN_0015dde8(speaker, record, type, out, max)` loads `game/mw%03d.dat`
  (string at 0x208E00). It fills a 0x48-byte builder: +0 part mask
  (`0x1DCBE0[type]`), +4 type, +8 speaker, +0x10 the 20-byte memory record,
  +0x14 the file, and +0x18…+0x44 twelve string pointers.
- `FUN_0015df58` fills the pointers for each mask bit:

  | Bit | Function | Slots |
  |---|---|---|
  | 0x01 | 15E1F8 | +0x18 opener |
  | 0x02 | 15E260 | +0x1C when |
  | 0x04 | 15E488 | +0x20 place, +0x24 で |
  | 0x08 | 15E5A0 | +0x28 subject, +0x2C が, +0x30 object |
  | 0x10 | 15E650 | nothing (empty function) |
  | 0x20 | 15E658 | +0x3C action |
  | 0x40 | 15E698 | +0x40 ending |
  | 0x80 | 15E700 | +0x44 feeling |

  - When the speaker is the subject, the subject is left out (Japanese drops "I").
  - Names for characters 1-16 come from the ELF's address-form table
    (`FUN_001695d8`, table 0x1DE1B0 per speaker). Names for the others come from section 6.
- `FUN_0015e038` concatenates the twelve slots in that fixed order, so the order is Japanese and is
  in code, not data. If the result is 97 bytes or more, `FUN_0015e160` blanks parts and rebuilds:
  first the feeling, then the place, then the time, then the opener.
- Feeling: section 11/12 when the speaker→listener politeness table
  (0x1DC9A8) is set, 13/14 otherwise. 11/13 when record +0x12 < 400, 12/14
  otherwise. The group is record +0x10 − 1.

Part masks by type: 0 and 5 everything; 1, 3 and 6 everything but the feeling; 2 nothing; 4 opener +
feeling; 7 subject/object + action + ending.

## What the player sees

- Only one call reaches the player: free roam `0x1F0BEE0` (`PROG/FREE.BIN`, loaded at 0x1F00000).
  It passes type 4 and a 128-byte buffer.
  - With no memory in the record at 0x1FB60E8, it uses "………" (0x1F929A0) instead.
- The other calls are debug views:
  - the FREE.BIN record browser `0x1F270E0` (type 0, a debug window with a printf format);
  - the ELF dump `FUN_0015db88`, called from 0x101734.
  - No other overlay calls the builder, and its address isn't stored anywhere as data.
- Type 4 is opener + feeling, and group 4 of sections 1 and 2 is empty in every file. So the player
  only ever hears one feeling line from sections 11-14, said as the whole line.
- These are complete sentences, so they translate like any other line:
  - `eva2_text.py extract` writes them to `text/MW/MW0NN.json` (ids `mw001:11:4:0` = section:group:variant).
  - Everything else stays Japanese.
- Limits:
  - A line must stay at 96 bytes or less, or the game drops it (`check` reports it).
  - It must fit one box: 3 lines of 34, no page breaks.
  - The tools pre-wrap it with line breaks because the game wraps mid-word. Whether this text path
    honours the line breaks is not verified yet.

A full English sentence generator (types 0, 5…) would need the order changed in code (`FUN_0015e038`)
and "I"/"me" handling. The player never sees those sentence types, so it isn't needed.
