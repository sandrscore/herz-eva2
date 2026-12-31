# Mods for the desktop game

A mod is a folder or a `.zip` archive. Put it into a mods folder and switch it on under Extras, in the title menu or in the bar while you play:

- the player's own: `~/.local/share/herz/mods` on Linux, `%APPDATA%\herz\mods` on Windows
  ("Open the mods folder" shows it)
- `mods` beside the program. With `portable.txt` there, as in the releases, it is the only one

New mods are on and come first. Where two mods change the same thing, the one higher in the list counts. Textures change at
once, everything else when the next game starts: Load, Main menu, or right away at the title. The list is kept in
`settings/mods.txt`. If a mod stops the game from starting, `--no-mods` starts without any.

Mods hold data, no code. The game reads that data as trustingly as it reads the disc, so only use mods from people you trust.

## What is in one

```
mod.json
disc/EVENT/F042.HAR     any file of the disc, whole, by its folder and name
textures.hd             a texture pack
eva2.elf.patch          changes to the program's data tables
eva2.strings            texts in the program's code
eva2.runtime            word-wrap, ascii-numbers: a line each
```

Only `mod.json` is needed. Capitals in names do not matter. The files may also be in one folder inside the archive.

```json
{
  "format": 1,
  "id": "my-mod",
  "name": "My mod",
  "version": "1.0.0",
  "author": "Me",
  "description": "Two lines are shown in the menu.",
  "translation": false
}
```

- `id` stays the same between versions: the player's order and choice go by it. Of two mods with one id the first found is used:
  `--mod`, then beside the program, then the player's folder, each by name.
- `translation`: the mod is used only while the text language is English.
- The menu's letters are Latin ones and the Japanese ones the port itself uses. Others show as `?`.

## Files of the disc

Files may have any size. A replaced file counts as a whole, so two mods that change different parts of one archive do not add up. What the disc
does not have is reported on stderr. SLPS_252.99 cannot be replaced, as its code is part of the program.

## Textures

`native/desktop/hd/README.md` describes how packs are made, `native/desktop/hd/packfile.py` the format. A picture replaces the texture whose pixels are the
same as its reference. The first pack in the list that has a picture for a texture counts, so a small pack above a large one changes a few pictures.

## Program data and texts

`tools/translation/eva2_mod.py` writes the three `eva2.` files from the sources of a mod, see `mods/translation-en/README.md`. A patch has the
original bytes too. If they are not the game's, the mod does not fit and is left out.

## Trying and packing

```sh
build/native/herz/herz --mod path/to/folder         # besides those in the mods folders, first in the list
python3 tools/pack_mod.py path/to/folder            # writes ID-VERSION.zip
```

The game notices changed files when the options or the extras open. If you change the mods from the title menu, it starts again there. Changed while you play, they
are used from the next loaded game or the main menu.

Any zip program will do for the archive, with deflate or no compression and without a password. A compressed file is unpacked in memory when
it is opened, so `textures.hd` and movies should be stored without compression, as `pack_mod.py` does. Archives may be larger than 4 GB.

## Ours

The English translation and the HD textures are mods like any other. They hold parts of the game's files, so they are not in the repository.
The source of the translation is in its own, `herz-translation-en`, without any. The tools look for it in `mods/translation-en`:

```sh
mkdir -p mods && ln -s ../../herz-translation-en mods/translation-en    # with both repositories side by side
```

This builds the mods:

```sh
python3 tools/english.py        # mods/translation-en beside the program
mkdir -p build/native/herz/mods/hd-textures
cp native/desktop/hd/mod.json build/native/herz/mods/hd-textures
ln -s ../../../hd/preview.hd build/native/herz/mods/hd-textures/textures.hd
```
