<p align="center"><img src="native/desktop/icon/herz.png" width="160" alt="HERZ"></p>

# HERZ

An unofficial PC port of *Shin Seiki Evangelion 2* (PlayStation 2, 2003) for Windows and Linux, built from a matching
decompilation of the game.

> This readme is a placeholder. Screenshots and a proper introduction are to come.

**You need your own copy of the game** (SLPS-25299). Neither this repository nor the downloads contain its disc image or files.

## Features

- The whole game as a native program, with the gameplay of the original
- Widescreen, higher resolutions and smooth motion
- Keyboard and mouse, or a controller
- Mods: translations, texture packs and more

## Playing

Get HERZ from the Releases page. It needs 64-bit Windows 10 or 11, or a 64-bit Linux with glibc 2.35 or newer.

| | Installed | Portable |
|---|---|---|
| Windows | `...-setup.exe`: run it. No administrator rights needed. | `....zip`: unpack it and start `herz.exe` |
| Linux | `....AppImage`: allow it to run in its properties and start it. Options, HERZ can add it to the applications menu. | `....tar.gz`: unpack it and start `herz` |

Choose the disc image (`.iso`) of your game when it asks. Windows may warn that the program is not signed: choose "More info", then
"Run anyway".

The portable versions keep saves, settings and mods in their own folder. The others keep them in `%APPDATA%\herz` on Windows and
`~/.local/share/herz` on Linux, where they stay when HERZ is updated or removed.

HERZ looks for a new version when it starts and shows it under Options, HERZ. There you can also download it, or switch this off.

Mods are switched on under Extras, which is in the title menu and, while you play, in the bar (Escape, or Select on a controller).
"Discover mods" there lists some to download.
Another button opens the folder to put your own into, zipped or not. [How to make one](notes/MODS.md).

If the Discord app is running, your status there shows whom you play, the scenario, and the place or battle you are in. It leaves out what
would give the story away. Options, HERZ switches it off.

Extras also lists 40 achievements. They belong to HERZ and not to a save, and end for a playthrough in which cheats are used.

While you play, "Cheats / debug" below the mods in Extras adds more pages: information, cheats, scenes and battles. F7, or clicking both sticks, is a free camera while you walk about.

## Building

With Python 3.12 or newer and podman, this builds the downloads into `build/release`. It fetches all else it needs:

```sh
python3 tools/release.py            # or name one: linux, windows
```

To work on the port on Linux, install GCC, SDL3, zlib, pkg-config and glslc, then:

```sh
python3 tools/desktop_game.py                       # build/native/herz/herz
make -f native/Makefile check                       # tests that need no game files
```

## Finding your way

| | |
|---|---|
| `src`, `include`, `config` | the decompiled game |
| `native/desktop` | the PC side: graphics, sound, input, menus, mods |
| `native/release`, `tools/release.py` | the downloads |
| [notes/NATIVE_PORT.md](notes/NATIVE_PORT.md) | how the port works |
| [notes/PS2_BUILD.md](notes/PS2_BUILD.md) | the build that matches the PS2 game byte for byte |

## Licence

The original work in this repository, such as the PC port, its tools and notes, is under the [MIT licence](LICENSE). This does not cover
the decompiled game code and data, which belong to their owners. Fonts and libraries have licences of their own, listed in
[THIRD_PARTY.md](THIRD_PARTY.md).

This is a fan project. It is not connected with or endorsed by the makers or owners of the game or of Evangelion.
