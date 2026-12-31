<p align="center"><img src="native/desktop/icon/herz.png" width="128" alt=""></p>
<h1 align="center">HERZ</h1>
<p align="center">
An unofficial PC port of <i>Shin Seiki Evangelion 2</i> (PlayStation 2, 2003) for Windows and Linux.<br>
Playable in English, in HD and in widescreen.
</p>
<p align="center">
<a href="https://github.com/sandrscore/herz-eva2/releases/latest"><b>Download</b></a> ·
<a href="#getting-started">Getting started</a> ·
<a href="#english-and-hd-textures">English and HD</a> ·
<a href="notes/MODS.md">Make a mod</a>
</p>

![An attack scene: Unit-01 and Sachiel fight at night](docs/attack.jpg)

> [!IMPORTANT]
> You need your own copy of the game (SLPS-25299) as a disc image. HERZ does not come with one.

## Features

- **The whole game, running natively.** No emulator. It is rebuilt from a complete decompilation, and plays like the original.
- **A sharper picture.** Widescreen, the resolution of your screen, and smooth motion above 60 Hz.
- **New lighting.** Sunlight, shadows and bounced light in the rooms, or the original look.
- **Keyboard and mouse, or a controller.** Every button can be changed, and the prompts on screen match what you use.
- **Mods.** Find, install and update them inside the game.
- **Extras.** 40 achievements, a free camera, fast-forward, cheats and Discord status.

![The same classroom on the PS2 and in HERZ](docs/compare.jpg)
<p align="center"><sub>Left: the original picture. Right: HERZ with HD textures and Advanced lighting, as in the other pictures here.</sub></p>

<p align="center">
<img src="docs/battle.jpg" width="49%" alt="A battle, with Misato giving orders in English"> <img src="docs/story.jpg" width="49%" alt="A story scene in English">
<img src="docs/room.jpg" width="49%" alt="Misato's office in the afternoon sun"> <img src="docs/achievements.jpg" width="49%" alt="The achievements">
</p>

## Getting started

1. Get HERZ from the [latest release](https://github.com/sandrscore/herz-eva2/releases/latest):

   | | Installed | Portable |
   |---|---|---|
   | **Windows** 10 or 11 | `setup.exe` | `.zip`: unpack it, start `herz.exe` |
   | **Linux** (glibc 2.35 or newer) | `.AppImage`: allow it to run, then start it | `.tar.gz`: unpack it, start `herz` |

2. Start it, and choose the `.iso` of your game when it asks.

HERZ is not signed, so Windows may warn you about it. Choose **More info**, then **Run anyway**.

Later versions install from inside the game, under **Options → HERZ**. Your saves, settings and mods stay.

## English and HD textures

The game is in Japanese until you add the translation. Both mods are in the game's own list:

1. Open **Extras** in the title menu, then **Mods → Discover mods**.
2. Choose **English translation** (14 MB), **HD textures** (2.5 GB), or both.

The translation covers the story, battles, menus and pictures. The voices stay Japanese. If you install it while playing, it starts the next time
you load a save or return to the title. HD textures show at once, and F10 switches them on and off.

<p align="center"><img src="docs/mods.jpg" width="70%" alt="Discover mods, with the English translation and the HD textures"></p>

You can also download them [by hand](https://github.com/sandrscore/herz-mods), or [make your own](notes/MODS.md).

## Good to know

| | |
|---|---|
| **Escape**, or **Select** on a controller | The menu bar: Options, Extras, Load |
| **F7**, or both sticks | Free camera while you walk around |
| **F8**, **F9**, **F10**, **F11** | Smooth motion, lighting, HD textures, fullscreen |

Smooth motion and the new lighting are off at first. You can also switch them on under **Options → Graphics**.

If the game runs slowly, set **Lighting** back to Original there, or lower the **Resolution**.

## Building

With Python 3.12 or newer and podman, `python3 tools/release.py` builds all downloads into `build/release`.
To work on the port on Linux, install GCC, SDL3, zlib, pkg-config and glslc, and run `python3 tools/desktop_game.py`.

[How the port works](notes/NATIVE_PORT.md) · [The build that matches the PS2 game byte for byte](notes/PS2_BUILD.md)

## Licence

The port, its tools and notes are under the [MIT licence](LICENSE). This does not cover the decompiled game code and data, which belong to their owners.
Fonts and libraries are listed in [THIRD_PARTY.md](THIRD_PARTY.md).

HERZ is a fan project. It is not connected with or endorsed by the makers or owners of the game or of Evangelion.
