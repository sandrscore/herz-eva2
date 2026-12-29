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

1. Download the archive for your system from the Releases page and unpack it to a folder you can write to.
2. Start `herz.exe` on Windows or `herz` on Linux.
3. Choose the disc image (`.iso`) of your game when it asks.

Saves, settings and mods stay in that folder. It needs 64-bit Windows 10 or 11, or a 64-bit Linux with glibc 2.35 or newer.

Mods go into the `mods` folder as they are, zipped or not, and are switched on under Options, Mods. [How to make
one](notes/MODS.md).

## Building

With Python 3.12 or newer and podman, this builds both downloads into `build/release`. It fetches all else it needs:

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
