# EVA2 desktop port

Our goal is a standalone desktop game for Windows and Linux, built from the
matching C source, with faithful gameplay, smooth frame pacing and editable
game data. The matching PS2 build stays intact as the reference.

The [desktop game](#the-desktop-game-2026-12-22) runs the original start-up and the
whole title overlay on Linux. An older save browser and game clock run on Linux
and Windows x64. See [Next steps](#next-steps).
The older module that runs inside PS2Recomp is frozen. Its notes are in
[NATIVE_MODULE.md](NATIVE_MODULE.md).

## Desktop roadmap

1. **Grow the standalone desktop build (current).** Run game code directly
   on the host, starting with task scheduling, controller input and the game
   loop. Introduce desktop services for files, saves, audio and graphics as
   their callers come over. Keep host pointers out of on-disc and save data.
   Keep simulation updates independent of display refresh.
2. **Remove generated dependencies.** Use the module inventory to identify
   reachable SDK routines, overlays, hardware access and callbacks. Replace
   them along a playable route. Verify a full session with no generated game
   code.
3. **Ship Windows and Linux builds.** Isolate host-specific context switching
   and memory management. Build from a clean checkout with user-supplied
   assets and no sibling repository. Verify controller and keyboard behavior,
   save interchange, scenario transitions and longer sessions on both hosts.
4. **Profile and modernize rendering.** Measure desktop frame times in heavy
   battles. Replace expensive VU, DMA
   and packet paths incrementally where measurements justify it. Compare
   pictures and keep gameplay readbacks exact. Decouple display refresh from
   simulation. Test resolution and widescreen changes separately.
5. **Support mods.** Name structures and document data formats as they are
   recovered. Provide editable dialogue, character and AI data, asset
   overrides and settings. Keep intentional gameplay changes independently
   selectable and verify the original behavior with mods disabled.

Validate throughout against the original game and matching source. Use
PCSX2 for comparison when useful. Compare mechanics under
equivalent starting conditions, responsiveness during manual play and
state at known events. Recordings are optional smoke tests for crashes
and broad progression. Draw indices, frame-perfect replay alignment and a
particular battle outcome are outside the acceptance criteria. Investigate
timing differences when they cause an independently reproducible issue.

Run `tools/ok.sh` for every decomp commit. Keep generated reports and
host executables under build/.

## Standalone desktop

### Handoff on 2026-12-19

Build from the repository root. Linux requires GCC, glibc, pkg-config,
SDL3 and zlib development files. The following example uses the local
copied card and extracted disc. Substitute your own paths as needed.

```sh
distrobox enter ps2dev -- make -f native/Makefile test desktop
distrobox enter ps2dev -- build/native/eva2-desktop build/native-audit/load02/mc0 disc/GAME/SAVE.HAR
```

The first argument is a folder containing BISLPS-25299-01 through -11
directories with like-named files. Empty slots are fine. Omit SAVE.HAR
to run without portraits. Up and Down select, Enter or Circle loads,
Tab or Start toggles the clock, Backspace or Cross returns or exits.
Escape closes the program. The clock starts paused. All changes stay in RAM.

For Windows x64, set MINGW_CC to the LLVM-MinGW x86_64-w64-mingw32-clang
executable, SDL3_DIR to the SDL3 MinGW x64 directory containing include,
lib and bin, and MINIZ_DIR to the directory containing miniz_tinfl.c and
its headers. Run these commands from the repository root.

```sh
python3 tools/desktop_windows.py
build/windows/eva2-desktop.exe CARD_DIRECTORY GAME/SAVE.HAR
```

Keep SDL3.dll beside the executable. The script limits public functions in
mixed game and SDK units in temporary LLVM IR so the compiler can remove
unused EE code before COFF linking. Add newly required files and functions to
GAME in the script. Linux uses linker section garbage collection. Neither desktop build links
PS2Recomp or requires the original ELF.

For a headless check set SDL_VIDEODRIVER=dummy and put `--smoke` before the
card directory. This selects the first available file, loads it and returns
to the picker. It requires all 16 portraits when given an archive.
The normal interactive run allows missing portraits.

### What runs

- The desktop branches of cdfile.c 0x106950 and gmmain.c 0x15C348 drive
  frame updates, tasks and mode changes. SDL pumps once per tick at a
  nominal 60 Hz. Mode transitions retain the four four-tick waits.
  Hardware synchronization, object updates and audio are still bypassed.
- Desktop handlers stand in for the overlays. The slot picker uses choose.c.
  saveload.c 0x17E950 checks size and magic on a 0x66EE8-byte game state.
  TITLE.BIN at 0x1F0013C calls 0x17F688 and selects mode 4 for kind 3,
  otherwise mode 2. The table at 0x1DC338 identifies ending and free roam.
  Both lead to a state viewer here. Neither overlay runs on the desktop yet.
- gmsave.c owns the clock and timers. The host resets timer callbacks on
  each load and copies the interval from offset 0x50C94. The original strict
  comparison advances a minute after 61 active ticks for interval 60.
  Scenario-cleared saves remain paused. No NPC or event simulation runs.
- archive.c uses HiG name lookup, raw deflate and indexed PSMT8 HGPT
  decoding. All 16 SAVE.HAR portraits matched the local Python decoder.

### Verification

Linux tests and the undefined-behavior sanitizer build passed. All eight
copied card files loaded with every byte intact. The Windows x64 scheduler,
input, archive and session tests and desktop smoke check passed under Wine.
Session tests cover bad size and magic, short reads, mode history, midnight,
pause, timer callbacks and reloading an unchanged file. Real Windows and
physical controllers remain unverified. The matching build passed. The
Linux module ELF and manifest matched the pre-loop copies byte for byte.
All 12 callable helpers in the focused apartment snapshot check matched.

### Pointer size (2026-12-22)

The game assumes 4-byte pointers. The desktop build is a normal 64-bit program
in which only game code has 4-byte pointers. `tools/gamecc.py` compiles game
files in the compiler's x32 mode (GCC on Linux, clang for Windows) and assembles
the result as ordinary 64-bit code. It also widens `long` to 8 bytes, as on EE.

| Side | Files | Pointers |
| --- | --- | --- |
| Game | `src/`, and `gamelib.c`, `tasks.c`, `menu.c`, `clock.c` in `native/desktop` | 4 bytes |
| PC | the rest of `native/desktop`, SDL, zlib or miniz | 8 bytes |

Rules for code that crosses between them (`native/desktop/platform.h`):

- Mark every crossing function and callback `CROSS` on the PC side. Use at most
  6 arguments. The Windows script stops if a mark is missing on a direct call.
  Linux does not need the mark, so build for Windows after adding a crossing.
- Pointers given to the game must be below 4 GB: static data, the stack or
  `platform_alloc`. Memory from malloc or SDL is not.
- Shared structs must not contain pointers or `long`.
- Game code cannot call the PC's C library. Library names become `game_*` and
  live in `gamelib.c`. A missing one is a link error.
- PC-side programs define `int main(int argc, char **argv)` and return from it.
  `platform.c` runs it on a low stack.

`test-pointers` runs the heap from `hhmem.c` and links the main data file
(`asm/data/cod/data.data.s`, from the player's game copy). It checks the layout
hash, 95044 compactions and all 2776 stored pointers. Separate 32-bit builds on
both systems gave the same hash. Making the game work with 8-byte pointers
instead would need about 1800 casts in 155 of 602 units changed, about 3300
pointers in main .data, and every struct or file format that contains one.

**Heap compaction bug in the original.** `func_00118D90` only works when the gap
is exactly as long as the block it moves. For a smaller gap it reads the size
from the header it has just overwritten (0x118ECC). Only `hh_mem_alloc` calls
it, when memory runs out. A larger heap would avoid it on desktop.

### The desktop game (2026-12-22)

`tools/desktop_game.py` builds `build/native/herz/herz`: the original `main()`
(`func_00100310`), every file in `src/` and `src/hahig/`, and the five overlays. Files that have not changed are not compiled again.

```sh
distrobox enter ps2dev -- python3 tools/desktop_game.py
distrobox enter ps2dev -- build/native/herz/herz --saves SAVE_FOLDER GAME_FILES
```

GAME_FILES is a disc image or a folder with the disc's files, with SLPS_252.99
in it or given with `--exe`. Without GAME_FILES the program opens the ones chosen
last time, or shows a file dialog (`choose_game` in `game.c`). Choosing SLPS_252.99
opens its folder. The choice is in `settings/game.txt` beside the save folder, and
`--choose` asks again. Keys are in "Desktop input". `--log` prints the
game's own messages. For tests: `--hidden`, `--frames N` (does not wait for real
time), `--shots N PREFIX`, `--keys "900:start 1100:circle 1300:walkup-60"` (display period,
button and how long to hold it; also keys and the mouse: `300:Space`, `400:Left_Shift-60`, `500:move@250,200`,
`600:click@250,200`, `700:back@250,200-60`, `800:wheel@0,1`, with places in PS2 pixels) and `--wav FILE` (records the sound). `--frames`
also fixes the date. The game takes its random numbers from it, so two such runs
give the same pictures. Use this to check changes to `gs.c` and `vu.c`. `--draw-from N` draws nothing before
period N, and `--draw-last N` draws only the N periods before each saved picture, so
a run reaches a late scene quickly. Use a copy of a save folder: the game writes to it.
Without a start press (`700:start`) the opening movie plays until about period 6000, and later
keys go to the wrong screens. Look at the pictures before comparing two runs.

The whole TITLE overlay runs: logos, title, menu, options, loading from the
card and scenario selection. Pictures of each screen were checked by eye. The
opening movie plays with its sound, and the start button skips it. Circle, cross or start also
skips each logo before it (`logo_show` in `opening.c`), which the PS2 game does not allow.

The FREE overlay runs. A new game plays its opening story up to the Eva's launch.
A loaded save shows its episode card and room. Walking, collision, the action menu,
items, opinions of other characters, sitting down, studying and opening the door
were tried. Not tried: talking to someone in a room, other places, saving, voices
during play, and long play.

The BATTLE overlay runs. The first battle was played from the briefing to the end:
tutorial, map, walking with the cable, cutting it, A.T. Field, the 3D attack scenes,
going berserk, the Angel's defeat, the damage report, the save screen and the start of
episode 2. Not tried: other Angels and Evas, weapons, other commands, losing, and
battles with several Evas.

ENDING and MINIGAME run. `--then ending:N` and `--then minigame` go there right after
a save is loaded. Endings 1 to 4 play into the staff roll, which runs to its last line
with its song. Saving a cleared game and loading the list again were tried. The chase
after Jet Alone was lost by playing, and its winning scene was reached by placing the
Eva with a debugger. Not tried: reaching either from the story, the other variants of
endings 1, 2 and 4 (`ending:151` is variant 15 of ending 1), and playing as someone else.

- **Data.** The program contains no game data. `desktop_ram` has the PS2's 32 MB
  layout. `game.c` loads the executable's data there, then changes the pointers
  listed in `image_map.txt` (made by `tools/image_map.py`; run it again only if
  the matching data changes). The source's `D_` symbols point into the block.
  An overlay's own C variables start over at each load. The files of FREE and BATTLE also
  hold data that no C file defines, with their own lists, `free_map.txt` and
  `battle_map.txt` (`tools/image_map.py battle`). ENDING and MINIGAME need none.
- **Missing arguments.** Some old C files called a function with fewer arguments than
  it has. That matched because the register still held the value, but on the PC the
  argument is garbage. The calls that mattered now pass it. In `func_00126F88` the
  original really leaves it out, so only the desktop build passes it. To look for
  more, compare each call with its definition when a function gets a wild value.
- **Dropped results.** The same happens with return values: a function declared `void`
  whose result is used, or an `int` one that ends without `return`. The ones that were
  used now return their value. `func_battle_01F09710` really has none, and nobody uses it.
- **Undeclared functions.** ee-gcc knows `sinf`, `fabsf` and `fabs` without a declaration.
  The PC compiler takes them to return `int`, which put the battle camera at infinity.
  `builtin.h` declares them for every game file.
- **Short arrays.** A local array guessed too small still matches when the PS2 stack has room.
  `tools/desktop_game.py --check` builds `build/native/herz-check/herz`, which prints
  `CHECK` with the place and the array's name whenever game code leaves a local array
  (`check.c`). Run new parts of the game in it. The one report left, in `func_001176C0`,
  reads 16 bytes of a 12-byte vector and is harmless.
  The same mistake with a single variable: `func_battle_01F07AE0` passed the address of a pointer where
  the callee fills two fields, which crashed after every won battle the player's character does not
  fight in. It now has the whole struct. To look for more, compile with
  `-Wincompatible-pointer-types` and compare sizes where a call passes `&local`.
- **Junk times zero.** The PS2 has no NaN or infinity, so junk * 0 is 0 there. A PC can
  give NaN. `func_001264E8` relied on this when it misplaced a one-shot animation
  key, which left arm bones without a scale. Look for this first when a model has
  spikes. New lights (`func_00117E70`) had the same problem: the colour is never set, so a
  person's unused lamp slot could turn them bright green, or any other colour, at random.
- **Fixed addresses.** `f2status.c` had the ELF's ctype table as a number, which crashed the
  status page. It was the only one: search `src` for casts of 0x00xxxxxx before adding more.
- **Fixed on purpose.** The disc cuts Arael's name in the battle status bar out 10 pixels too high, so
  the PS2 shows half of Iruel's name and half of Arael's. `func_battle_01F49A00` corrects the
  rectangle (`EVA2_DESKTOP`), in both languages.
- **Compiler assumptions.** `func_battle_01F0DA20` counts down in a pointer. gcc and clang
  assume that never reaches 0 and made an endless loop, which froze battles outside the story.
  `gamecc.py` now turns off this and similar assumptions (overflow, null checks, array ends).
  To look for such loops, list the `jmp` instructions that jump to themselves: the ones left
  are deliberate halts after an error.
- **Unset texture settings.** Line particles (sparks, `hh_particle_line_packet_create`) send
  texture registers the game never fills in, so they hold whatever was in memory. Lines use
  no texture, so `gs.c` must accept any value there. It used to stop on an unknown palette
  format, which crashed fights at random.
- **Missing functions.** The script makes a stub that stops with the function's
  name for anything not written yet. `--list` prints them.
- `kernel.c`, `libc.c`, `vector.c`, `hig.c` (game side) replace Sony's libraries.
  Transfers finish at once and threads are cooperative. `disc.c`, `card.c`,
  `sound.c`, `render.c` (PC side) do the devices.
- **Drawing.** `render.c` reads the DMA, VIF and GIF packets the game makes, `vu.c`
  runs its vector unit programs and `gs.c` draws in software. The game thread only
  copies its transfers. The "vertices" thread turns them into GIF packets, the
  "drawing" thread reads those and prepares primitives, and up to 7 "draw" threads
  fill in the pixels, 4 at a time (`span4`; `span` does the rare states). VU0 runs on
  the game thread, which reads its results at once. The original copies each finished frame to the screen one field at a
  time, with a brightness or blur step. `desktop_present` runs that copy for both
  fields and joins the lines, so the picture is 512x448 and not interlaced. The
  black lines at the top and bottom come from the original copy.
  Textures arrive on DMA path 3 while the VIF masks it. Each unmask lets one
  texture through (`waiting` in `render.c`). Without that order, models get each
  other's textures, as the game reuses video memory within a frame.
  The white grid over some story pictures (the Angel seen by cameras) is in the
  original artwork.
- **Speed.** Milliseconds for each display period, of the 16.7 available, on this PC
  (6 cores, 12 threads):

  | | before | now | now, on 2 cores |
  |---|---|---|---|
  | Shinji's room | 15.4 | 7.6 | 12.2 |
  | battle map | 11.1 | 5.6 | 9.1 |
  | 3D attack scene | 12.8 | 6.2 | 10.0 |

  `vu.c` works out the timing of each stretch of a program once and then repeats a list
  of steps. It was run next to the old interpreter for 1.3 million programs in
  three scenes: registers, memory and packets were the same to the bit. 236 pictures
  from the room, the story and the first battle are the same as before all of this.
  Packets from vertex programs are read with rounding toward zero (`run_pieces`);
  without it a few pixels change by 1 or 2. Decoded textures are kept and found
  again by a checksum of their memory.
- **Sound.** `sound.c` stands in for the IOP modules. The game still unpacks its
  banks and sends them to IOP and SPU memory, here two arrays. Volume, pan,
  pitch, vibrato and velocity rules were read from MODHSYN.IRX and the master and
  reverb scales from SKSOUND.IRX. 0-127 values become 0-128 as value * 128 / 127.
  The sequencer steps every millisecond, mixing runs at 48 kHz with 64 voices, and
  reverb is the hardware's method with the Studio C values the game selects.
  Sequence data is MIDI, except that bit 7 of an event's last byte means the next
  event has no delay, and controllers 99 and 38 mark loops. Checked with recordings:
  all 28 sequenced songs play and loop for 400 s without clipping, the title song is
  in tune, and the 3 streamed songs and 2 voice clips from the disc image decode.
  Nobody has compared it by ear with a PS2 yet. Voice clips need the disc image: a
  folder of extracted files has only the index, so voices stay silent there.
  Effect sequences (`func_001AC310`), used by one demonstration, are silent.
- **Movie.** `movie.c` decodes `MOVIE/OPENING.PSS`, the only movie: 2703 progressive
  MPEG-2 pictures of 512x448 and uncompressed sound. It handles only what that file uses
  and stops with a message at anything else. Compared with ffmpeg, no value of any
  picture differs by more than 2 before the change to RGB. It takes 2.3 ms for each picture.
  `desktop_movie` (`kernel.c`) shows one every two display periods, as the original does.
- **Not done in `gs.c`:** mipmaps, dithering, edge antialiasing and reading pictures
  back from video memory.
- **Open fidelity point.** The EE rounds floats toward zero and has no infinities.
  Game code on the PC rounds to nearest. Constants are truncated as ee-gcc did.

### Name, icon and releases (2026-12-29)

The desktop program is called **HERZ** (`herz`, `herz.exe`; the repository is `herz-eva2`). The PS2 build and tools keep
the name eva2. `native/release/VERSION` holds the version. `native/desktop/icon/icon.py` draws the icon and writes the
files for Windows and the window.

```sh
python3 tools/release.py            # both platforms, or name one: linux, windows
```

This writes `build/release/HERZ-VERSION-PLATFORM-x86_64` with these ends: `.tar.gz` (portable) and `.AppImage` for Linux, `.zip` (portable) and
`-setup.exe` for Windows. A new platform is one more
entry in `PLATFORMS` there. Both programs are built in a Debian 12 container (`native/release/Containerfile`, podman). The Linux one has
its own SDL and needs glibc 2.35. The Windows tools come from the addresses in `TOOLCHAIN` and are checked against their checksums; they
stay in `build/toolchain`, where `MINGW_CC`, `SDL3_DIR` and `MINIZ_DIR` can point too. No game files, mods or translation are in any of them.

`places.c` decides where saves, settings and mods are. With `portable.txt` beside the program, as in the releases, that is the
program's folder. Otherwise, or if that folder cannot be written to, it is `~/.local/share/herz` or `%APPDATA%\herz`. A folder with the
old name `eva2-desktop` is renamed at the first start, and a copy of its saves and settings stays in `eva2-desktop-copy`.

The installer (`native/release/windows.nsi`, NSIS) installs into `%LOCALAPPDATA%\Programs\HERZ` for one player. `/S` runs it silently: it then waits
up to 30 seconds for a running HERZ to end. The uninstaller deletes only the files the installer made, by name, so a new file has to be added in both
places. The AppImage is the program with the AppImage project's loader in front. `menu_entry.c` puts it, or the portable folder, into the
applications menu if the player wants. An entry whose program is gone is changed to the one that runs.

NSIS makes 32-bit installers. Wine copies without 32-bit support cannot run them, though they run `herz.exe`.

Checked: with the same keys, the release programs gave the same 40 pictures and sound as this PC's build, bit for bit, on Linux
and under Wine. The Linux one also ran on a bare Debian 12. Neither has run on real Windows.

On GitHub, `.github/workflows/build.yml` runs the tests that need no game files (`make -f native/Makefile check`) and builds the
downloads for every push. For a release, set `native/release/VERSION`, commit, and push a tag with the same number, such as `v0.9.0`. That
makes a draft release with the downloads, which is public only once you publish it.

#### Updates

`update.c` asks GitHub for the newest published release (`/releases/latest`; drafts and prereleases do not count) at each start, unless
"Look for updates" is off under Options, HERZ. The tab is called UPDATE while there is a newer one. Nothing is downloaded until
the player chooses it there.

- **AppImage:** the new one is written beside the old as `.part`, checked, and renamed over it. The file keeps its name, so a version in
  the name stays the old one.
- **Installed on Windows:** the installer goes to `updates` in the player's folder and runs with `/S` when the player quits. The next start deletes it.
- **Portable versions:** `unpack.c` unpacks the archive to `updates/new` in HERZ's folder, moves each old file to `updates/old` and the new one to its place.
  Windows lets a running program be moved, but not written to. If a file cannot be replaced, all old ones come back. It never touches `portable.txt`,
  saves, settings and mods. The next start deletes `updates`. The readers take what `tools/release.py` packs and refuse anything else.
- **By hand:** where the program cannot be replaced, it only opens the releases page. That is a folder that can't be written to, or a build without the licenses
  beside it. 0.9.3 and older portable versions do so too. `place_of_program` and `place_of_unpacked` in `places.c` tell the kinds apart.

Once the new version is ready, a question offers to restart (`overlay_ask_restart`): at once in the settings and on the title screen, but during the game only
when the bar opens. "Later" asks no more, but the row in the settings does. On Linux and for the portable versions HERZ starts the new one itself with the same
arguments (`update_restart`). The installer gets `/RESTART` and does it without arguments, so a disc image given on the command line is asked for again.

A download counts only if it comes from this repository's releases and has the size and SHA-256 that GitHub's answer lists. That
guards against a damaged file, not against someone who can publish releases here. The names of the downloads (`HERZ-VERSION-...`) must
not change, or older versions no longer find them.

`http.c` uses the system's libcurl or WinHTTP. Without libcurl HERZ runs, but a check fails. `make -f native/Makefile test-update` runs the
updater against a small server on this PC. To try a real update, put both files of a newer version in a folder and run
`python3 native/tests/update_server.py --serve FOLDER VERSION`, then `herz --update-server http://127.0.0.1:8123/latest`.

Checked this way from 0.9.0 to a 0.9.1: the AppImage in a Debian container and the installed version under Wine both offered it, downloaded it and
were 0.9.1 at the next start, with the save still there. Both libraries also fetched a file from a real GitHub release and refused expired and
wrong certificates and a redirection to http. With "Restart", all four kinds went from a 0.9.4 to a 0.9.5 on Linux and under Wine, also from the middle of a game,
and with a file that could not be replaced the old version was whole again. Not tried on real Windows.

### The game on Windows (2026-12-22)

```sh
python3 tools/desktop_game.py --windows     # MINGW_CC, SDL3_DIR and MINIZ_DIR as for desktop_windows.py
build/windows/herz/herz.exe GAME_FILES
```

Copy `herz.exe` and `SDL3.dll` together. The program is loaded at 0x400000. An empty 80 MB section of it lies over the device registers at
0x10000000 and 0x12000000: real Windows fills the free memory from below before `main` starts, and versions 0.9.0 and 0.9.1 ended there at
every start, though they ran under Wine. `.github/workflows/build.yml` now starts the program on real Windows too. Under Wine it drew the same 208 pictures as Linux, bit
for bit, in a room, a battle up to period 24000, an ending and the minigame, wrote the same
save and took about as long per picture. It has not run on real Windows.

What differed between the compilers and systems:

- **Alignment.** clang expects any table of 16 bytes or more from another file on a
  16-byte boundary. The PS2 layout has them on 4 or 8, so `cap_alignment` in
  `tools/gamecc.py` lowers that in the compiler's intermediate code.
- **Mathematics.** Sine, arctangent and the others came from the system's library, whose
  last digit differs between Linux and Windows and from the PS2. `math.c` has the PS2's
  own algorithms (newlib 1.10). ee-gcc cuts decimal constants off instead of rounding them,
  so newlib's constants had to be cut off too. A small interpreter ran the functions
  in SLPS_252.99 on 42000 inputs with round to nearest, and every result had the same bits.
- **Variables the game never sets.** `func_free_01F5C890` looks for the light nearest a
  character but never reads the lights' positions, so the PS2 always takes the first lit
  one. The desktop sets the position to zero for the same result. gcc's
  `-Wmaybe-uninitialized` over all game files shows no other case that is used. Smoothing
  a rotation (`func_001245C8`) also reads past a one-key track's second key, but those tracks only
  use the first key.
- **Values never returned.** The event script's 156 commands (`D_0020E158`) are void, but the
  interpreter `func_001713D8` stops the game when one leaves 0 in the return register. The
  PS2 and gcc left something else there, clang did not. On the desktop they always
  succeed. No other caller uses the value of a function that returns none.
- **The largest float.** 0x7FFFFFFF is the PS2's largest number but NaN on a PC, where every
  comparison with it is false. Eleven float constants in the data have it, all but one the
  starting value of a search for the nearest thing. In the store no entrance was chosen and the player
  stood in the shelves. `fix_largest` in `game.c` replaces them at load. The same number
  written in C becomes infinity, which compares correctly.
- **Song volume.** The game fades a song to 0 and never raises the volume for the next one:
  MODMIDI sets it to full when a track gets a new song (`bind` in `sound.c`).
  It passes volume changes on only while the song plays. After a fade the game stops the song
  and sets the volume back to full, and the notes still ending must not hear that (`heard`).
- **Arguments passed on by accident of registers.** Three functions called another without its
  argument, which was still in the right register on the PS2: the tune number of an event's
  music command (0x94), the text buffer to release and a list's arrow setting. The events were
  silent on the PC. The sources now pass them, with the same PS2 code. All direct calls were
  compared with their definitions in clang's output; the other mismatches are unused arguments.
- **Stick range.** The game shortens the stick's distance on the diagonals (`D_001D39B0`) for the
  DualShock 2 and runs from 115. `input.c` scales by 1.33 like PCSX2, so a round stick runs in
  every direction.
- **Title screen speed.** "PUSH ANY BUTTON" shows for 24 frames of every 32. A PCSX2 recording at
  normal speed ran 1896 frames of the title loop in 31.6 s, 60 a second, as the desktop does.
- **Used before declared.** clang rejects five functions gcc allows, so they have declarations
  under `EVA2_DESKTOP`.

### English (2026-12-22)

```sh
python3 tools/english.py                            # writes build/native/herz/mods/translation-en, 45 s
build/native/herz/herz --language japanese          # or english; kept for the next starts
```

With this [mod](#mods-2026-12-29) the game is English. `--frames` tests are Japanese unless
they say `--language english`. The translation has its own repository, `herz-translation-en`, which has to be at or linked from
`mods/translation-en`. Its tools are `tools/translation`.

- **Disc files.** `disc.c` serves the folder's files in place of the disc's. For a disc image
  it gives them sectors after the image's end and changes the directory records it reads.
- **Program text.** The data tables come from the player's program and are patched when loaded.
  For the C source, `japanese_texts` in `gamecc.py` moves each literal with Japanese to a
  writable place with room for twice its length and lists it, and `patches.c` replaces 1707 of the 2994.
  `__builtin_strcpy` is a real call (`builtin.h`), or short texts would be part of the code.
- **Word wrap.** The game breaks lines at any character. `desktop_wrap` in `hhtext.c` starts a
  new line before a word that does not fit. The two typewriters tell it the text that follows.
  Centred lines count their spaces, which the game leaves out. A choice (`unk_209240.c`) has
  two rows of 16 letters: `desktop_choice_lines` counts them, and a third row would write past
  the line widths. All event labels fit with every name; the longest is Fuyutsuki.
  Names of the mysteries (`im0044.c`) have a table that says after how many Japanese characters
  to break them (`func_00169A20`). A translation leaves it out and wraps like the rest.
- **Letters.** The game draws a half-width cell one pixel narrower than its step (`hhfont.c` sets
  cells to width - 1), on PS2 too. Letters must leave their last column empty: `eva2_font.py`
  moves or narrows those that need it and stops if one is left.
- **Numbers.** `desktop_ascii_numbers` makes the full-width digits the game fills into event
  text ASCII. `desktop_ascii_digits` does it for `%D` in the game's own sprintf.

Checked: 163 Japanese pictures are the same as before, bit for bit, and Linux and Wine draw the same
English pictures.

### The bar and the settings (2026-12-28)

Escape, or Select (View, Minus) on a controller, brings in a bar at the top: Options, Extras, Load, Quit. The game goes on under
it but gets no input. The mouse, the direction keys with Space, or the D-pad work it. Select no longer reaches the game, which has
no use for it. Quit asks first: main menu, desktop or cancel, with the harmless answer chosen.
The bar opens only while a scenario is played, not over the logos, the opening movie or the title's menus (`playing` in `game.c`:
the game's mode is 2 or more).

Escape or Select also leaves the load screen that the bar leads to (`at_load_screen` in `game.c`): the game gets a press of its own Back, so a
question is closed first.

The title menu also has Extras and a Quit of its own below Option (`MENU_ROWS` in `opening.c`). Quit does not ask, as nothing can be lost there.
`title_items.c` makes their textures from `title_items.inc`, which `hd/title_items.py` draws in the PS2's resolution with the weight and
the measures of the disc's items. The same tool draws the sharp one for the HD pack. A pack without it shows the PS2's.

- **Files.** `overlay.c` is the bar and its questions, `settings.c` the settings, `command.c` turns keys, buttons and the mouse into
  commands for both. `ui.c` draws them in the game's style at the window's resolution, or at the PS2's when the picture has that.
  Its letters are outlines in `ui_font.inc`. After adding Japanese texts with new letters, run
  `build/native/hd/venv/bin/python tools/ui_font.py --noto /usr/share/fonts/noto --cjk /usr/share/fonts/noto-cjk`.
- **Settings** are pages: Game, Screen, Graphics, Sound, Controls, Buttons, Keys, HERZ. A new one is a line in a table in `settings.c`.
  Opened from the bar, the game and its sound pause. They also replace the game's own option screen (`func_0017C1A8`), so the title's Option
  leads there too. No setting belongs to a save (the owner's wish): all are in `settings/options.txt` (`options.c`), which can be edited by hand.
  The original keeps four in the save (passage of time, voices, sound output, vibration). `desktop_options_frame` in `option.c` puts the port's
  in their place in every frame, so a loaded save changes none, and a new save has the values in use, as the PS2 expects. The texts are Japanese when the game is. `--frames` tests use the defaults.
- **Look and movement** follow the game's own screens; the numbers come from pictures of them and from `unk_20d4a0.c`, `unk_20d3c8.c` and
  `option.c`. All steps are display periods.
  - The gold bars wipe in over 36 periods with a soft edge, the upper one from the left, the lower one from the right (`ui_wipe`). The bar over
    the running game takes 18. The backdrop fades in with them. Its hexagons stand still, and are seen only where a diagonal
    band of light passes: 4 seconds from the lower right to the upper left, then one of rest (`light`).
  - Names slide in from the left and values from the right, each row a little later. What is not chosen has half the brightness. The chosen plate
    moves 20 units to the right in 8 periods and has the green frame, which does not pulse. Windows fade in over 8.
  - Long pages are one of the game's lists: slanted tabs, a red bar that jumps, and yellow arrows that bob where there is more. The red mark of the
    open tab is weaker while the choice is among the rows, like that of the topics under Secrets.
  - All of the game's top bars have one outline, and `ui_gold` has the same to the pixel, so the bar covers one that is there already. Its names stand on the
    gold in the slanted letters of the tabs. In widescreen they keep their places of 4:3. The chosen one is cream and glows gold (`ui_glow`: the letters' own shapes, blurred), in and out over 8 periods.
    The owner did not like buttons there, nor the tabs' red mark.
  - On a settings page the first choices begin below each other, where the longest row needs it. ON and OFF have their own place unless that is within 8 units, and
    a row with `below_on` has its first choice centred below ON.
  - Nothing is drawn beside the picture, and the hexagons end at the black lines (`within`). In widescreen all of it reaches the window's edges
    (`front_area`), as the game's picture does: at 1920x1080 the area by itself would begin half a pixel in, and the game showed there. The lower bar has no button hints (the owner's wish).
  - Questions are the game's black window with the answers at the lower right. A percentage is drawn like the A.T. gauge.
  - Order on the way in: picture and sound go dark over 30 periods, bars, rows, window. Out: rows over 16 periods, bars, then the game over 30.
- **Sound.** `sound_level` fades the game alone, over 30 periods like its own songs before the option screen; the bar's and the settings' own effects
  (`Voice.own`) stay as loud and have a reverb of their own (`own_room`). The game's reverb is faded where it comes out: fading only what goes in
  let the echo ring on and then stop dead. Coming back from the load screen starts from silence (`sound_cut`). The load screen has no song when it comes from the bar (the owner's wish).
  Master volume is the device's; voices, sounds and music have a level each in `mix` (`sound_parts`, `--levels V,S,M` in tests). Clips are voices, notes with an id
  are effects (the menus' own too), the rest of the notes, the streams and the one movie are music. At 0% the game's own voice setting is off,
  else on (`desktop_settings_game`).
- **PS2 look.** Without the pack's pictures (F10, Custom textures, or no pack) the bar and the settings are drawn in the PS2's resolution like the game's own
  menus. So the switch shows at once on the settings screen, which covers the game.
- **Text language** changes the port's menus at once. The game reads its language only when it starts, so `start_game` puts it in the wanted one (`use_mods`: texts of
  the C source, data tables, disc files) at every new start: Load, Main menu, or right after the settings close at the title, which then starts again at its
  menu (`START_MENU`). Backing out of Load goes back to the language of the game that waits. The choice is in `settings/language.txt`.
- **Load** starts the program a second time inside itself (`step_out`, `direct` and `keep_game` in `game.c`). The game's memory and what each
  part of the port knows (its `..._keep` function, on `keep.c`) are set aside, and the title screen starts at its load screen
  (`include/desktop_start.h`). Backing out puts everything back, also in the middle of a movie or a sound. Choosing a save drops it.
  **A new static variable that changes while the game runs must go into its file's `_keep` function.**
- **Main menu** goes to the title's "PUSH ANY BUTTON", once a save being written is finished. After 30 seconds without a button there the
  opening movie plays, however the title was reached. The disc shows the two logos again before it; the port leaves them out (the owner's wish).
- **Skip opening** (Game page, off at first; `--skip-opening` in tests) starts the program there as well, without logos and movie.
- **Vsync.** When the screen's rate is within 0.3 Hz of a multiple of 59.94, a display period follows
  the screen (`in_step` in `game.c`), so a 60 Hz screen does not show a picture twice now and then.
  Other screens keep to 59.94.
- **HD textures** ("Custom textures" on the Graphics page; the row is there only with a mod that has some, or `--hd FILE`): F10 switches between them and
  the originals while the game runs. The drawing thread takes it up between two pictures (`hd_switch` in `hd.c`). The choice is kept.
- **Fast-forward.** F, or the first right paddle. The game takes the same steps, never two periods at
  once, and draws every picture, because some effects reuse the one before. Voices and effects step
  with the game and are silent, so a voice ends after as many periods as at normal speed. Music plays on at its own speed (`LIVE` in
  `sound.c`): nothing in the game waits for a song to end. The staff roll's song and the opening movie's step with the picture instead, in
  silence, so that they still end with it.
  Shown is every nth step, the least n that the screen can follow: 120 pictures a second at 2x and 4x on a 144 Hz screen, 90 at 3x, 60 on
  a 60 Hz one. It was 40 to 47. When the game stays behind, n grows up to 25 ms (`shows_fast` in `game.c`), as with Advanced
  lighting in the highest resolution at 4x, which reaches 3.4x. Measured without a window with `gamescope --backend headless -r 144`.
  The icon (`fast.c`) is a small one of its own in the top right corner, above the game's displays.
  Runs with `--frames` never fast-forward; for pictures of the icon set
  `'game.c'::fast` to 1 with gdb and use `--shots 1`, as only one picture is drawn in 20 ms.
- **Confirm with Cross** swaps Circle and Cross on controllers only. The choice bubbles go by position, so
  `scePadRead` also changes their button table (`D_001DCCC8`). The right and the bottom choice change places
  (`desktop_place` in `unk_209240.c`), because the one on Cross is mostly the way out. This goes for the keyboard and the
  mouse too.
- **Vibration.** `scePadInfoAct` now reports two motors, so the original set-up step runs and a
  controller is ready one tick later, as on PS2. Byte 0 is the small motor, byte 1 the large one.
- **Bindings.** Binding a button that is in use swaps the two. The game never reads L3 and reads R3 in one place (`fcim.c`).

`test-overlay` checks the bar, the settings, their file and `keep.c`, and leaves pictures in `build/native`. To check going back, a run that opened
Load and backed out was compared with one that did not, in a room, a story scene, a battle, the Jet Alone chase and the opening movie; the settings were checked the same way in a room, a battle
and the movie. After the fade the pictures are the same, bit for bit. With advanced lighting some values differ by 1. The sound differs by at most 1.
Windows under Wine gave the same pictures and sound as Linux through Load, Settings and Quit.
In a hidden 60 Hz display the game ran at 60, 120 and 240 periods a second at normal, 2x and 4x speed.

### Mods (2026-12-29)

[MODS.md](MODS.md) describes them for players and authors. The translation and the HD textures are mods.

- **Files.** `mods.c` finds mods, reads archives and keeps the order. `mod_open` gives a file as a stream: from a folder, from inside the archive if it is stored, or from
  memory if it is packed (`inflate.c`: zlib on Linux, miniz on Windows). `disc.c` serves the replaced files and keeps eight open, since opening a packed one unpacks it.
  `change.c` puts a file together from the player's own and a mod's `.patch`.
  `patches.c` changes the data tables and the texts of the C source. `hd.c` has any number of packs.
- **When.** `running` in `game.c` is what the game uses, `wanted_mods` what the player wants. `begin` changes from one to the other between two games, and back if the player
  backs out of Load. The drawing thread takes up other packs between two pictures (`hd_packs`), and `hd_choice` makes `gs.c` look for artwork again.
- **What does not fit** is left out with a reason in the menu (`ModProblem`), and the rest is used. A `Mod` is never freed, because the running game may still use one that was
  changed or removed.
- **The page** is a list: Confirm or a click switches a mod, left and right or dragging move it.
- **Tests.** `test-mods` (archives, 64-bit ones too, the order, 1500 damaged archives) and `test-overlay` (the page). `--frames` runs use only the mods named with
  `--mod`, and the translation with `--language english`.

Checked against the version before: 40 pictures and the sound of a run in Japanese, English and English with the HD pack are the same bit for bit, with the mods
as folders and as archives, from the disc's files and from an image.

**Without the game's files (2026-12-30).** So that the mods can be shared, they no longer have originals in them: patches for files of the disc (format in
`tools/disc_patch.py`), checksums in `eva2.elf.patch` and `eva2.strings`, and fingerprints in texture packs. The translation went from 111 to 13.6 MB, the HD textures from
2685 to 2454 MB. The older forms are still read. All 413 changed files are the same as before, from an image and from a folder, and so are 268 pictures of
the title, a loaded game, the minigame and an ending. `test-disc` has small cases and 20,000 damaged patches; with a folder of game files, one of mods and one of the files that
should come out it compares those: `test-disc-run GAME MODS FILES`.

**Discover mods (2026-12-30).** `discover.c` gets the list (`index.json` of `sandrscore/herz-mods`, format in its readme) and the archives, on one thread and one after the
other. An unfinished one stays as `ID-VERSION.zip.part` for 14 days, and `http_get` goes on from its end with a range request. After five tries in a row without a new byte it
gives up. The parts of an archive are written into one file, whose SHA-256 is checked before it gets its name. The running game may still read the archive that an
update replaces, so a `.replaced` file beside it has it deleted at the next start. Entries with an unknown format show as "Not usable", broken ones are left out.
`test-discover` has a server that cuts connections, ignores ranges, sends wrong files and error pages. It also passed as a Windows program under Wine, where a lost
connection looks like the end of the file and an open file cannot be deleted. Tried in the game with both mods from this PC: got, updated from 1.0.0,
and used after a restart (textures at once).

### Keyboard and mouse (2026-12-27)

| Input | Does |
|---|---|
| WASD or arrows | Walk, move the map, choose |
| Left Shift | Run while held. While always running: walk |
| Caps Lock | Always run while it is on, or while it is off (Controls page, `caps_walks`) |
| Space, Enter, left click | Confirm, next text |
| Q, Backspace, right click | Back. Hold to skip a scene, or the credits after a second |
| Left click in a room | Walk there, or out through a door. Shift or Caps Lock runs |
| Left button held in a room | Walk towards the pointer until let go |
| Left button held in a battle | The Eva moves towards the pointer until let go |
| Right click in a room or battle | The choice bubbles, as Space does. In them: back |
| Mouse on the battle map | Is the map's cursor. Left click: Circle. The picture's edges move the view |
| Tab | Status menu (Start) |
| M | Whole map, UN forces (Triangle) |
| E | Next Eva (Square) |
| F | Fast-forward |
| Wheel | Scroll a list |
| F7 | The free camera, on and off (both sticks clicked on a controller) |
| Escape | The bar: options, extras, load, quit |

- **Actions, not buttons.** `input.c` turns keys into actions (`DO_...` in `options.h`), and actions into buttons or the
  left stick, depending on where the game is. A place that reads the stick calls `desktop_stick_read`, a room also
  `desktop_walk`. There the direction keys are the stick, at a length that walks or runs. In menus they are the D-pad.
  A key held while a menu opens does nothing until it is pressed again.
- **What can be clicked.** `include/desktop_pointer.h` is the game's side. In every frame, after `hhTaskTrans` and before it reads
  the buttons, a menu calls `desktop_hot(kind, press, x, y, w, h)` for each thing. A click presses `press`, so the
  menu's own code does the rest, with its sounds. With press 0 the call returns 2 instead. While something can be
  clicked, a click elsewhere does nothing. With nothing to click it is Circle, which is how texts go on (not in a room). A new menu
  needs these calls, or a click only confirms there.
- **Highlights.** Menus use only the game's own highlights. With the mouse a thing has its highlight only while the pointer
  is on it. With the keyboard a menu opens with nothing highlighted, and the first key only shows what is chosen. With a
  controller it is as on the PS2. Each menu asks `desktop_lit(over)` in every frame, and `desktop_menu_opens()` when it opens. What
  was already picked stays marked while its question or its buttons are open, as on the PS2. Descriptions stay on the last item.
- **Choice bubbles.** The game has no highlight for them, so the one under the pointer gets an A.T. Field (`pointer.c`) and
  the others get darker. On the keyboard each direction takes the choice that lies there with one press. Space takes the one
  under the pointer, or else the right one, as Circle does (`desktop_pick` in `unk_209240.c`). `DESKTOP_BACK(slot)` before a choice names
  the one that means no, for Q and right click. Controllers work as before.
- **Walking with the mouse (2026-12-28).** `walk.c`, with calls in `fm3dctrl.c` (`DESKTOP_WALK_...`). It only turns the stick, so
  the steps, turns, pushing, exits and events are the game's own.
  - *What is under the pointer.* In the picture after a click, `aim_at` in `hhmodel.c` looks through the models for the nearest one there. Models seen from the back are not drawn and do not count (the ceiling of Rei's
    bathroom), and `b6 >> 7` of a material says which have no back.
  - *Where a click leads* (`choose`). A person: beside them. A way out (`leaves`): the doorway, its shut door, or what is seen through it, but
    only with the camera on the room's side of it. A line of sight that merely goes through the exit's area is not enough: the classroom's front
    camera stands above the stairs, and every desk led out of the school. In a passage wider than a door the side walls do not count.
    Seen from outside (Rei's flat) the last 80 cm of floor before the door count too. The floor: there. Anything else: beside it (`stand`),
    1.6 m away at most. Of a wall or another large flat side, on the side it faces, never behind. Of small things, rather the camera's side.
    On top of tables, the nearest side, with a little for the length of the way so that nobody walks around for a few cm. Above 95 cm, as on
    the shop's shelves, always the camera's side, wherever the player is: a click on a shelf leads to the aisle in front of it. Behind
    windows: the last floor on the line of sight below 2.6 m. Ceilings and places without floor are refused. An earlier version went to the
    floor *behind* furniture if there was some and else beside it, and that felt random.
    If what was clicked can be used, the player goes on until that is possible (`useful`, `walk.use`): the areas for it (`ThingKind`, type 2)
    may reach only 1 cm over the floor, as at the toilet of Misato's flat, so one has to walk against the wall, as with the stick.
  - *Doors between the rooms of a flat* are open only while someone stands at them, and then the camera often stands above the doorway and
    looks away from it, or shows a sliver of it. So whoever opens one with the mouse goes through (`go_through`), unless they click elsewhere
    first. With the keys or a controller nothing changes. `func_free_01F42CC0` (who may enter) is not asked by the game for these doors:
    asking it had kept the mouse out of Shinji's room.
  - The goal in a way out lies well inside its area (`gate_cell`), as the game does not notice who stops at its edge. After "No" the player
    stands at that edge (`plan_from`).
  - *Held* for more than 18 pictures, the button leads (`lead`): four times a second to the place under the pointer. Once there, 1.6 m
    at a time in the direction of the pointer from the feet, so the player gets to where the camera does not look yet. After another camera takes
    over they keep the direction until the pointer moves or they cannot go on. No mark, and letting go stops.
  - *The way* goes over squares of 5 cm: the game's floor mesh without what `func_free_01F53130` pushes the player out of. Wide of walls and people if
    it can, then straightened. `func_free_01F6E460` returns 0 *inside* an outline, but the outlines of things are made so that it is not 0 in
    them. The game stops only who comes into such an area, not someone in it who leaves: the player enters the shop inside one.
    A click takes 3 ms, 11 at most.
  - *Rooms of a flat* share one plan, so a click through an open doorway goes on in the next room. Shut doors are opened with
    the bubbles, and until then there is no way behind them. The six that open by themselves (`fmupdate.c`) do not count as shut. The way out to map 5 leads to map 3 at times (`leads_to`).
  - *It ends* there, at any key or stick for walking, when bubbles, a question or an event take over (`DESKTOP_WALK_STOP`, or no
    `desktop_walk_frame` for 4 pictures) or when the player cannot get on. A click that leads nowhere plays the sound of a choice that is not
    available (0x3E) and leaves the old goal.
  - *The mark* is the choice bubbles' A.T. Field, a `hhPrim` on the floor. It writes no depth, so the lighting does not see it. When the
    place may be out of sight, a second one shows through what hides it. That is drawn after the models (0x80, see-through ones 0x7E).
    `hhPrim` does not clip: a mark behind the camera covered the picture with orange polygons, so `mark_ahead` leaves it out.
  - Usable things: the player was sent to all 112 areas in 17 rooms, and got into each. All 5 doors between rooms were opened with the mouse, some from both
    sides, and led through.
  - Exits: 40 clicks on doors, their frames and what is seen through them, in the 11 rooms that have one, walking and running. All brought up
    the question. Not tested: someone starting a conversation on the way.
  - Checked with random walks to about 500 places in all 19 rooms, walking and running, with and without people, and from the 53 places where the game puts who comes in: all reached. The clickable places were
    compared with pictures of 12 rooms.
- **Battles (2026-12-28).** All in `btviewer.c`.
  - *Steering.* `DESKTOP_STEER` stands where the player's Eva reads the stick (`bt35.c`). While the left button is down it gives the direction from
    the Eva to the ground under the pointer, pushed all the way. The keys and the stick win. Only a click that began on the field
    steers, not one on a text or a bubble (`desktop_click_held`). `desktop_walk(2)` tells `input.c` that a left click presses nothing there and
    a right click is Circle. While an attack comes the game does not let the player move, so there a left click is Circle again and blocks.
  - *The map.* With the mouse the pointer is the game's own cursor and the arrow is not drawn (`HOT_MAP`). `MAP_AIM` puts the cursor on the ground
    under the pointer in every frame, in the whole map, the deployment before a battle, when placing a unit and in the
    commander's battles. A click is Circle, so the game does the rest. On the PS2 the view follows the cursor (`func_battle_01F0CC70`). With the mouse it
    has to stay, so `MAP_VIEW` holds it, and the edges of the picture move it with the stick's speed and limits. When a key, a controller or the
    game moves the cursor, the view glides back to it.
  - *The panel* that names what is under the cursor stands at a fixed place on the PS2, beside the middle. `panel_follow` keeps it as far from the
    cursor as there, and puts it on the other side where it would leave the picture on the right or at the bottom.
  - The marker that points to an Angel out of view goes by the middle of the view, not the cursor (`func_battle_01F0FA20`).
  - Tested with the mouse alone: the first battle up to its end, the commander's lessons in "Women's Battle" with an order to move, and an
    Eva placed before a battle. That screen comes in no early battle, so gdb went from `func_battle_01F06DA8` to `func_battle_01F04E68` instead.
- **Prompts.** See "Button prompts" below.
- **Pointer.** It hides when a key (not Shift or Caps Lock) or a controller is used, and after a while without moving. Only moving the mouse brings it
  back. A click while it is hidden moves a text on, but chooses nothing in a menu.
- **Settings file.** The lines are now `keyboard Confirm = Space`. The old `key Circle = ...` lines are ignored.

#### Saves by scenario

There is no memory card screen. The saves folder has a folder for each scenario, with up to 99 saves in it:
`scenario 01/BISLPS-25299-01/BISLPS-25299-01`. The save files are the PS2's.

- **The scenario's number** is its place in the title's selection (1 to 27, `func_0017B428`, byte 0x58726 of a
  save). `chara` in the head of a save is something else: the number of its painted name, with 4/5 and 7/8/9 in
  another order and 12 for all of 12 to 27.
- **Loading** starts with a list of the scenarios that have saves, in the window of the old card menu. A player
  who has not unlocked anything goes straight to the first scenario's saves. **Saving** goes straight to the
  list of the scenario being played, on the file loaded or saved last or else the first empty one.
- **The lists** go round after 99. Left and right move by 10. Only the files in sight have sprites, because
  there are 16 text boxes. All of this is in `saveload.c` behind `EVA2_DESKTOP`, with its own arrays: the PS2's
  work area has room for 11 files and cannot grow.
- **FILE 10 to 99** are made of the painted digits of FILE 01 to 09. These lean over each other, so each is cut
  out in two halves (`make_number`).
- **The bar at the bottom** has the scenario's painted name instead of the card's number (`desktop_bar_blank`).
- **Older saves** lie directly in the saves folder. At the start `card.c` moves them to the end of their
  scenario's list, in order, and the first time copies them all to `backup`. PS2 saves can be added the same
  way. `make -f native/Makefile test-card` tests this.
- What saves have unlocked is collected from all of them at the start, as on the PS2.
- The newest save goes by the date of the save file. The folder's date does not change when one is overwritten.

#### Button prompts

Settings, Controls, "Buttons shown": Automatic, PlayStation, Xbox (coloured letters), Steam and Switch (white letters) or
Keyboard. Automatic follows what was used last: keys, the mouse, or the kind of controller that SDL reports. Unknown
controllers count as Xbox. The choice is `button prompts` in `options.txt`, and `--prompts N` for pictures.

- `prompts.c` picks the style and names the buttons, also for the settings. `pointer.c` draws the symbols over the finished picture.
- There are two sets, and `game.c` says which for each picture, so F10 switches them with the textures. With the HD pack on,
  `pointer.c` draws sharp shapes at the window's resolution. Without it, and with software drawing, `symbols.c` draws them like the PS2's own:
  21 by 21 PS2 pixels, the same disc, one flat colour, lines two pixels wide (one for names of three letters). Upright and level lines lie on
  whole pixels, slanted ones are blended. They are enlarged softly like the game's textures, or as square pixels at the PS2's
  resolution with Scaling set to Sharp. At that resolution the plates of the bubbles land half a pixel further right and down (`arrow`).
- Only two things in the game show buttons: the symbols in texts (`func_00131AF8` in `hhtext.c`) and the choice bubbles
  (`desktop_pick_symbols` in `unk_209240.c`). The triangle in `fvmenu.c` is never shown on the PS2 either.
- A symbol in a text stands for what it does, so it follows "Confirm with" and the bindings. A symbol on a bubble stands for its place,
  so it follows only the bindings. If the PlayStation symbol is already right, nothing is drawn.
- With the mouse, Circle in a text is the left button on the battle map and the Confirm key elsewhere, in battles too: the help about
  the choice bubbles would be wrong with a left click (`desktop_input_walks`).
- What the game draws reaches the picture two frames after it says where it is, so the symbols wait as long. With one frame less
  the PS2 symbol shows for a moment when a text goes away.
- The word START in the submenu lesson becomes MENU, + or the key (`desktop_start` in `unk_2110a0.c`). The spoken lessons
  still say "left stick", because the voices do.

Placing a unit during deployment crashed on desktop, with a controller too: `func_battle_01F03BD0` copies a whole
unit into a 96-byte array and relies on the PS2 stack behind it. It now has a full `BtUnit` there.

Looked at, in English and mostly 16:9: title menu, scenarios, load, options, rooms, bubbles, status, items, secrets, shop,
opinions, Tokyo-3 map, both battle maps, attack list, briefing, deployment, credits, a skipped movie and the Jet Alone
chase, which only the keys steer. Not looked at: the mission result pages, and a real Windows PC.

### Drawing on the graphics card (2026-12-25)

The game now draws on the graphics card by default ("Drawn by" on the Graphics page).
`gs.c` still reads the registers, takes uploads and decodes textures. `gpu.c` gets its states and
primitives and draws them with SDL's GPU interface (Vulkan, on Windows too). Without a usable card the
game says so and the processor draws, as before. The choice can change at any frame.

- **Only what the game uses.** Counted over 107000 display periods of menus, story, battle, minigame and
  an ending: pictures at pages 0 (shown), 0x38 (scene) and 0x118 (cutscenes), one depth buffer at 0xA8,
  three blend modes, no destination alpha, and two copies between pictures (0x118 to 0x38, 0x38 to 0).
  `gs.c` prints `Graphics card: ... is not drawn exactly` once if a scene asks for anything else. Look for
  that line when a picture is wrong.
- **Rounding.** The PS2 rounds blends down and the card to the nearest, so `prim.frag` takes 0.42 off
  first. 0.498 made exact results one too low, because of the card's own small errors.
- **Alpha test.** Pixels that fail but still draw without depth take a second round, unless they
  are fully clear. Within one run of primitives they therefore come after all the others.
- **Lines** become slanted boxes one pixel thick.
- **Textures** drawn from the scene are the card's own pictures; everything else is uploaded once.
- **Building** needs `glslc` (shaderc). The shaders become numbers in the build folder.
- **Testing.** `--card` with `--frames` draws on the card, also with `--hidden`. Compare with the same run
  without it. Copy saves with `cp -a`: the game goes by their dates, and other dates change where the
  keys lead. Card pictures can differ by 1 between two runs.

Compared with the processor in 14 scripted runs (menus, rooms with people, city map, items, story,
launch, battle map, minigame, endings 1 to 4): most pictures are within 2 of 255 everywhere. The rest differ
in a few pixels on outlines and map lines, seen only when amplified. Runs took 2 to 11 times less time. On
the battle map the "vertices" thread (`vu.c`) is now the limit, at about 4 ms a period; elsewhere a
period takes about 1 ms or less. Not compared: the 3D attack scenes, other battles, and Windows other
than under Wine, where it drew the same as on Linux.

### Higher resolutions (2026-12-25)

"Resolution" on the Graphics page: Original, 2x, 3x, 4x, or Match screen (the default), which takes the
first whole number that is not smaller than the window, up to 8. `gpu_scale` in `gpu.c` makes the pictures
larger; `gs.c` still gives all places in PS2 pixels. Original draws the same as before, pixel for pixel.
Above Original these things are different on purpose:

- **The last copy is skipped.** The PS2 halves the 448 lines into two fields and mixes neighbouring lines
  and columns against flicker (`func_00142158`; its other two versions are only chosen in the debug menu).
  `find_scene` finds the picture it reads and shows that, with the same black lines above and below.
- **Edges of 2D pictures.** The new pixels past a rectangle's last PS2 pixel would read what lies next to it
  in the texture: thin lines around windows. `read_within` in `gs.c` limits sprites and upright
  rectangles made of triangles to what the PS2 reads.
- **Rims.** Clear texture pixels have colors of their own. The PS2 reads most 2D pictures exactly on
  their pixels and never shows them; `prim.frag` leaves them out when it reads in between.
- **The blur** behind menus and dialogues (`func_00142430`) mixes two copies of the scene up to 2.4 pixels
  apart. Drawn sharp that is a double image, so `blurred` in `prim.frag` averages as large an area as on
  the PS2.
- **Small triangles** that miss every PS2 pixel are kept, as they can cover some of the new ones.

Letters and drawn portraits stay as coarse as their textures. `--scale N` with `--card` tests this. Checked at 3x
on five routes and two rooms: 62 pictures, made smaller again, show the same as Original. On the battle
map a period takes about 4.7 ms from 1x to 5x and 7 ms at 8x.

### Widescreen (2026-12-26)

"Widescreen" on the Screen page (on by default) lets the picture follow the window between 4:3 and 32:9. It
needs the graphics card. The game's camera and projection are untouched: the card keeps `margin` more PS2
pixels left and right of the 512 (`gpu_size`; 86 for 16:9, 204 for 21:9, 428 for 32:9). `view_width` in
`game.c` turns the window's shape into that margin.

**Flat pictures** go where the game's source says. `include/desktop_place.h` has the places: an edge, the HUD's
edge, a bar whose ends go on, stretched, repeated, or an enlarged still. New objects take the last `PLACE(...)`;
`hhprim.c` sends it to the renderer as register 0x7E, which the PS2 does not have, and `gs.c` (`card_draw`)
moves the picture. Without a mark a picture stays in the middle. An earlier version guessed from the
coordinates, and pictures that touched the 4:3 edge while sliding were smeared to the side for a frame.

- HUD (A.T. bars, clock, notices, action prompts, pilot portraits, small map, LIVE and area signs): the edges of the picture, or
  the 4:3 area with "HUD in widescreen" on the Screen page.
- Menus: the background and the gold bars fill the width, the panels stay in the middle. The NERV emblem's
  black surroundings go on, so the emblem keeps its shape. Dialogue keeps its width, in the middle.
- The battle's two status bars are each a bar with a panel, a silhouette and texts on it (`btstat.c`). The bar goes
  on at both ends and the panel at its outer end. The silhouette and its label are HUD: at the picture's edge,
  whole. Stretching the silhouette's last column made a flat block. Gauges and names stay in the middle.
- The area screens (Tokyo-3 and NERV, `fmcatgor.c`) hold the names and the photo just outside the 4:3 picture
  while the background fades in. `BESIDE_WIDTH` starts them outside the wider one, in the same number of frames.
- Story pictures (`native/desktop/stills.c`) are 512 wide. The stills, 256 high, are wider than 16:9: they
  reach both sides, whole, with black above and below. The owner does not want them cut. Backgrounds, 384 or
  448 high, fill the picture and lose 6% or 13% at the top and bottom in 16:9, at most a quarter in wider
  windows, which then get black sides. Since 2026-12-30 that is only with "Story backgrounds" on "Fill screen" (`--fill-stills` in tests):
  the owner wants them whole for new players, with black sides. Options files from before keep what they say. Four pictures have black bars of their own, which do not count
  (`PLACE_BLACK`). The danger sign is stretched. The scene's black bars are only drawn in
  4:3 (PLACE_NARROW). Cards with lettering continue their near-black to the sides. The NERV logo of the
  opening is fitted like a still. The message window opens 42 lines lower than in the rooms
  (`PLACE_LOWER`), where the gauges and the clock end that a scene does not have. The buttons in its text go with it: the game makes their pictures
  while the text appears, so `hhTextLinkTexAdd` gives them the place of the text. Movies and other full-size 4:3 pictures have black sides.
- The backdrop of the title and of the credits is a mesh that ends beside 4:3; `backdrop.c` continues it.
- A sprite reads its texture only as far as the PS2's first and last pixels of it do, because another picture can
  be next to it there. The mouths and eyes on a face are cut from the same drawing and go on in it, so they are
  read up to their corners (`PLACE_PIECE`). Without that a face at 2/3 size had breaks around a moving mouth.
- A frame with nothing wide in it is shown as a 4:3 one, with black sides (`world` in `gs.c`). A flash over the whole
  screen counts as wide: when a scene is skipped, its picture is gone before the flash ends.
- The Alfa System logo is a white picture with a line across it. Both go on to the sides (`PLACE_BAR`).

**Rooms** end just past the 4:3 picture, in six ways:

- The game hides pieces a camera cannot see, and rooms behind doors that are out of sight. The wider picture
  can. `HHObject.beside` marks a hidden object to draw only then; the game's own flags stay as they are.
  `fvarea.c` runs the doorway test again with the wider angle, `fvmapcam.c` has a short table of pieces.
- The "is it on screen" tests skip what is beside 512 pixels. `BESIDE_SCREEN` widens them.
- The vertex program drops a triangle with a corner over 1000 pixels from the middle, nearer than 0.1 (Q over
  10, where the depth no longer fits 24 bits) or behind the camera. With a margin the native one keeps them all
  (`vu.keep_all`), and `world_draw` in `gs.c` sorts them: what the PS2 drops as an effect stays out of the 4:3
  part, and walls are cut at 0.1. A wall that would then reach more than 40 pixels into the 4:3 part stays
  dropped. Before that rule, a wall almost touching the camera covered the whole picture for a frame now and
  then: 30 times in 5600 frames of moving through the kitchen, and never since. No void came back.
- The program also decides from the screen which side of a triangle is seen. A corner behind the camera turns
  the triangle around, and the answer with it, so `gs.c` turns it back.
- Some cameras stand outside a room and look in past a wall that is left out. The other walls, the floor and the
  ceiling all stop in that wall's plane, and the lit room behind shows. `desktop_model_continue` (`hhmodel.c`)
  makes a mesh that carries a model's edges in such a plane straight on, with their texture, colours and
  lights. It is made at the first draw and drawn only with a margin. `show_continued` in `fvmapcam.c` lists the
  cameras, planes and pieces. Edges must follow the plane's direction: Shinji's closet (M014) has slanted small
  parts that turn into stripes, so it is not in the list. The clothesline in the bathroom (M028) ends a little
  before the missing wall, at z 3.396. A line that thin goes on in its own direction (`continued_wire`), or its
  three sides would spread. Its plane in the list is 3.383, so that the laundry basket's corners stay out.
- The classroom's windows have two photos behind them, town and trees, which meet just beside the 4:3 picture.
  There the photo the camera looks at goes on in front of the other, moved towards the camera (`closer`). Its
  two sides do not fit together (the disc's own tree photo starts again 8 pixels beside 4:3), so where it ends
  it goes on mirrored, lit as at the mirrored place. This needs the camera's place, and the first picture after
  a cut is still the last camera's, so the new part waits until the picture is taken from its own camera.

What is left: corners the disc has no model for, mostly in 21:9 and 32:9. Two things look like holes and are the
original's: the dark area beside the closet in Misato's room is the inside of an open closet, coloured nearly
black on the disc, and the white patch over the trees outside the classroom is in the photo (4:3 shows it too).
When the bathroom's camera changes, the original draws one picture from the old camera with the new camera's
pieces, which leaves a black area for that picture, in 4:3 as well.

**Random numbers.** The first version (c8b679e) let `HahiGModelDraw` draw models that only the wider picture
shows, and such a model could take a number from the game's generator. So what happened by chance could differ
from 4:3. Those models now use their own generator (`beside_rand`). Checked in two rooms' play (117000
numbers) and the first battle (72000): the same count at the same frame every 50 numbers, in 4:3 and 16:9.

`--card --margin N`, `--hud-middle` and `--fill-stills` test this. In 4:3, 235 pictures of two rooms and the first battle are
the same as before. In 16:9 the middle is the 4:3 picture except in its outer columns, where a wall the
PS2 leaves out can reach in: 1 pixel in most views, 34 at worst (dining room). Looked at in 16:9: all apartment rooms and the school from
several places each, each frame of the menus and HUD sliding in and out, the load, option, scenario, item, status,
secrets and state pages, the Tokyo-3 map, the battle map and attack scenes. In 21:9 and 32:9 some of
these. Windows under Wine draws the same as Linux. Not looked at: the shop, the mission result pages, other
places and battles.

### Enhanced lighting (2026-12-28, a pilot)

On the graphics card the Graphics page offers Original (the default), Enhanced and Advanced. F9 cycles through them
while the game runs, and is saved like the setting (`lighting_key` in `game.c`). The light of
the rooms and the city is painted into their models, so that stays. It adds the shadows of people (in place of the round spot under them),
Evas, angels and what they hold, sunlight through the windows and hard floors that mirror a little, and smooths the
game's light and highlights on Evas and angels. Original looks as before: in 29 pictures of four attack scenes at most
3 pixels differ, by one step of 255, since the shader that draws the models is compiled anew.

- **Where.** `light.c` runs after the last draw in the 3D world that writes both color and depth
  (`gpu_world`), so later effects, the HUD and the menus are not darkened. In attack scenes the glows
  that only add light come between solid parts, so `gpu_submit` draws them after it.
- **What the game gives** (`include/desktop_light.h`): `HahiGModelDraw` passes the camera's matrix and each
  posed model with its lamps. `fvCharaSummonArchive` marks which models are people and which is the spot.
  In attack scenes (`desktop_light_attack`, set in btdemo.c) every model with lamps casts a shadow, also
  outside the picture, except see-through ones (mesh flag 1). The city has its lamps switched off.
- **What shines** is never darkened and darkens nothing: models with a glow around them (`i400`: eyes, blades), and
  the sky and the views from windows, known by their shape (`light_is_sky`). Without that the seams of the
  sky show as dark lines.
- **One picture later.** The game shows a picture, then sends what it drew for the next. The camera and
  models wait in `render.c` for the first transfer after `desktop_present`. Sent at once they are a
  picture early, and people running towards the camera get their own shadow on their face.
- **Bones** are made in the middle of `HahiGModelDraw`. Read before that they are two pictures old, which
  gives moving angels dark patches, so `light_model` makes them first.
- **Shadows.** In attack scenes shadows fall away from the lamps, weighted by brightness and steepened
  (`steep`). Evas and angels shade themselves. They share one map of everything and a finer one of what
  the picture shows. For people in rooms see below. A giant's own shadow follows the round shape that the corners'
  directions stand for (`turn.frag` draws them), not the flat polygons, which gave every polygon its own shade. A
  polygon can be turned away from a lamp where the round shape is not. There `giants_by` leaves out what is less than 1
  behind the place, which is the far side of the same fin or blade, or the whole polygon goes dark.
- **Light and highlights in every pixel.** The vertex programs add up a model's lamps at its corners only, and mix in
  between, which gives bands and diamonds on Evas and angels. Highlights are on models with mesh flag 4, which is all of
  an Eva's armour: (half . normal)^16, or ^32 for mesh kinds 5 and up, with one half vector per model from its first lamp
  and the camera. The model fades to the fog color by that much, white by day and dark grey at night.
  `HahiGModelDraw` marks models with lamps in a free word of the programs' memory (`LIGHT_HIGHLIGHT` in word 30),
  `highlights` in `render.c` reads the lamps, the corners' own colors and which way they face from the same memory,
  and `prim.frag` does both sums in every pixel, with the lamps in a table (`gpu_lamps`). The directions are not of length 1,
  and the light needs their length. In the programs with bones and no highlight, the bones already have the lamps in
  them, so there a corner's direction is how far it faces each lamp. At the corners the light is the game's own to within
  one step of 255, checked for over 5 million corners in four scenes. Attack scenes only.
- **Limits.** Up to 16 people a picture. No shadow from a person outside the picture, or from things
  that are not part of the body, such as glasses. Buildings cast none.

- **Cost.** Measured on this PC (Steam Machine) by drawing one picture 60 times, in 16:9, before and after
  the change below. At 5x, about 4K, an attack scene took 5.6 ms on the card without the lighting and 17.8
  with it, now 10.9. At 8x: 13, 58 and 26, still too long for 60 pictures a second. A room with five or six
  people at 5x: 2.7 and now 8 to 10. The processor needs up to 0.2 ms more in that attack scene.
- **No soft dark in corners.** The first version had ambient occlusion. The owner said it looks like a generic ReShade
  effect, and the painted light has its own dark corners, so it is gone from rooms and attack scenes. Don't bring
  it back. The costs above and below were measured with it, and it was most of them, so they are lower now.

- **Textures before commands.** The first lit picture used to be lost and the one before it stayed for a
  frame, because its textures were made after the picture's commands were begun (making them alone was
  enough; SDL moving memory is a guess). `light_prepare` now makes them first.

- **Sunlight in rooms.** The owner found the shadows alone too little to notice, and asked for sun through the
  windows that follows the clock. `send_sun` (fvmaplgt.c) passes the room, the minute and the game's own levels for
  dawn, day and evening. The clock steps once a second or so and the owner could see the light jump, so the minute
  comes with its fraction from the clock's own frame counter (`D_003176E0`) and the levels follow evenly. `sun_at` makes the direction (5:00 to 19:30, from -z to +z), the colour and the
  strength, so it fades with the room's own colours. `windows` in `light.c` has the openings: Misato's flat,
  the offices, the classroom and the store. The room's models (LIGHT_ROOM) and the people are drawn once from the
  sun, so frames, curtains, desks and people cast its shadows. Outside scenery casts none (`out`): a balcony
  wall kept a low sun out, and a plant's flat leaves made a jagged edge. The rest
  of the room used to get 8% darker. The owner found that it dulls the mood, so now the sun only adds light and all it does not reach keeps
  the game's brightness. Keep it so: compare the median with Original.
- **Hard floors mirror** a little (`mirror.frag`, `floors`): it looks things up in the finished picture, so what
  the picture does not show is missing. In the cage it is what Unit-01 stands in. `floors` says where on the map the hard
  floor is and which mats lie on it. Paper lies 5 mm higher, which is how `is_hard` leaves it out. By height alone
  the mats, the street and the carpet in the next room mirrored too. A floor gives up only as much of its own light as
  a usual wall gives back (`wall`), or it gets darker as a whole: the kitchen's did, by 5%.
  Neighbouring pixels trace slightly different directions around the reflected ray, so the floor softens distant
  shapes more than nearby ones. A foreground object used to shift the search sideways by up to a quarter of the
  picture. Now each ray stays on course and fades at uncertain depth crossings, at screen edges and at long range.
  Missing rays contribute nothing. The result can still lose detail behind foreground objects.
- **The light on people comes partly from the windows.** The game gives each person one main light, and in every room with people
  it hangs on the camera (`relative` 2 in the table `func_free_01F6D630` reads). `place_main_light` (fvchrlgt.c) turns it 25 to 60%
  towards the windows by day, more near them. At night and in rooms without windows it stays the game's. An earlier version put it
  at the ceiling there, and the owner saw people lose the room's tone, like the green in Unit-01's cage. Colours stay the
  game's. The map models also have lamps with places, about 50 in Misato's flat, but each room lights only
  one or none, so choosing the nearest (`func_free_01F5C890`) would change nothing.
- **People's shadows.** Only the sun map casts a long silhouette through a window. For diffuse room light,
  the person's tile is drawn straight down with depth reversed, so it stores the underside of the posed model.
  This lets feet shade the floor even below shoulders. `lit_by` blends three disc sizes by height above the
  surface. The shadow widens and fades as a foot lifts. Held objects and the person's own body are excluded.
- **Highlights in rooms.** `light.frag` uses the brightest painted channel to taper added sun and panel light.
  Check the white tiles and the face at the store entrance in the morning. Also checked the apartment entrance
  at night with people standing and walking, at 2x with 80 pixels of margin. The Windows build compiled.
- **What shines in a room** (`panels` in light.c): the offices' whole ceiling and the fronts of the drink machines, at all
  hours. `shone_on` in `light.frag` sums the panel in 36 parts. Under a ceiling the room is drawn once more from above, into the half of
  the shadows that giants use, so it stays dark under desks. It only adds: offices get 10 to 18% brighter. All rooms were looked at in the
  morning, by day and at night for more. The food in the cafeteria and the store have theirs painted in, and the
  flats and the classroom have no lamp that is on.
- **Faces.** Some people's faces are models of their own (LIGHT_PART), without bones. They were not known to belong to the
  person, so Misato's hair threw a grey patch on hers. Now the mark has the person's number.
- A wall far from its model's middle was taken for the sky (`light_is_sky`) and got no shadows. Fixed.

`--lighting` with `--card` tests this. Looked at: all 19 rooms on the disc (the other numbers have none, 25 is
empty), two spots for each camera, and five of them with three to five people; 28 attack scenes with most Evas and
angels, two of them in the evening and two at night. That was with the soft dark and before the sunlight. Since then: all rooms at 6:15, 13:45 and 21:15, and one attack scene. Story scenes are drawings: eight events were the same byte for byte. The fire behind the
credits is a 3D model, so the lighting runs there, and changes 0.1% of the pixels by 1 of 255. The Windows
version builds, but was not run with it.

To visit rooms, build with a patch that sets the map in `func_free_01F43868` and everyone's with
`func_00152EB0`, then moves people with `fmCharaPosSet`. Not everyone has clothes for every room, and the game
stops without them.

### Advanced lighting (2026-12-28)

Choose Advanced in Picture or use `--advanced --card` with `--frames`. The existing settings key
`enhanced lighting` takes 0, 1 or 2. The choice travels with the camera in `LightRoom` so it reaches
the drawing thread with the matching geometry.

- Rooms with windows or local sources use the Enhanced passes plus 64 by 64 by 12 light probes
  at 20 cm spacing, up to 29 cm in larger rooms. `set_grid` anchors them in world coordinates. `draw_overhead` draws furniture and people
  into the bottom right quarter of the shadow atlas. Unprofiled maps, attacks and
  scenes with more than eight people keep Enhanced lighting.
- `probes.frag` recomputes two of the grid's twelve slices each step, only where the picture can show them (`look_around`), and all of it in another room, after a pause or
  while the power of a lamp changes. Up to three steps without a picture are no pause. It samples the sky through six patches per opening
  or eighteen for the wide storefront.
  For each patch it follows the sun direction into the room using the sun shadow map. The first
  surface hit returns warm light to nearby probes. A separate opening carries diffuse light through
  the kitchen doorway. The overhead depth map estimates which paths are clear. It represents only
  the highest surface at each point, so narrow walls can leak light and tables can block too much.
- The apartment has approximate area lights above the occupied room. In the kitchen, switching the
  lights off took level 4 from 1 to 0 and level 0 from 0 to 1. Use level 4 for their power.
- `indirect.frag` interpolates the probes, keeping the game's shading on people and adding light
  before reflections. The low table at 0.33 m and dining table at 0.70 m have different finishes.
  The low table has a broad sheen from the balcony and lamps. Only hard floors and the cage pool
  use screen pixels for reflections of objects. Bounce colour is an estimate, and the original painted illumination remains.
- Checked the living room and kitchen in the morning, the apartment entrance with lights on and off
  at night, and the store in the morning. At period 4200 on the walk to the balcony, Original and
  Enhanced each matched its own pre-Advanced frame byte for byte. F9 during drawing switched Enhanced
  to Advanced. Windows compiled. The menu test covers cycling and saving the selection.

The first pass could only brighten the painted scene. The owner saw little beyond that and the
table reflection. Advanced now reserves part of the painted brightness for directional light.
Enhanced keeps its original treatment. Both modes use the same two smoothing passes. In Advanced,
the second writes the filtered channels to `light[0]` and `indirect.frag` combines them with the
painted scene and the probes. This keeps direct sunlight warm and skylight cooler in shade, with
less change on faces and at the back of the room. The exterior beyond the window wall is excluded.

`draw_lamp` draws the room from each active local source into a 1024 square
in the lower left of the atlas. The offices use this space for their ceiling instead.
`fixture` in `light.frag` measures distance to the blocker to soften the shadow. Only upward
facing surfaces take detailed lamp shadows. On walls the game's flat cards for leaves cast solid
rectangles, so walls use diffuse lamp falloff and the probes. Checked the walk past the dining
table at night, the light switch, the balcony and the morning store. Original and Enhanced each
still matched their earlier period 4200 capture.

The `sources` table in light.c places diffuse daylight near openings and electric light near
ceiling fixtures. Channel 4 powers the fixtures except in the store, whose strips stay on.
The second shadow tile fades between the daylight source and an auxiliary bulb where needed.
Keep the office panels separate from these tiles. The cage uses spill from the catwalk and pool
heights directly. The shader follows the game's dawn and dusk weights. Its colours and the
positions of the lights are estimates. The doorway spill only knows the current room's state.

Compared Original with Advanced using a separate test build with fixed map and clock at dawn,
day, evening and night on maps 1–7, 9–12, 14, 15, 19–21, 23, 26 and 27. Checked the balcony
walk, the kitchen at night and the switch with ordinary game input. The table no longer traces
screen reflections, which shimmered when people crossed the windows.

On map 23 the sliding frame could cover a probe ray and abruptly dim the register and shelves
for a few frames. `on_door_track` identifies the thin moving frames by the track bounds. Advanced
samples the stationary sun depth map first, then loads it again to add doors and people for direct
sunlight. The overhead map still sees people. The sun projection includes the pavement, where
both modes subtract occluded sunlight from the painted surface. Advanced fades the indoor light
at the threshold and keeps contact shadows outside, including at night.

Checked the morning store walk at 2-period intervals, entering and returning to the door. In the
register crop the green average dropped from 129.8 to 123.5 on reopening and recovered two
captures later. After the fix it stayed within 0.1 over the same interval. Checked pavement
shadows using a test build with a second character positioned outside the store.

The owner then found three faults in Advanced, now fixed:

- **The cage** was darker than Original: a flat quarter was taken from the painted light and the spill gave it back only near
  the catwalk and the pool. Now nothing is taken. The pool's red spill stays low, as higher up it took the green out of the walls.
- **The flat with its lamps on** looked white. The lamps' warmth is painted in, and a blue shade with orange light over it came
  out pinkish grey. Both are now near neutral (`electric` in `indirect.frag`). Compare the walls' blue over red with
  Original's: the living room had 0.84 and Advanced 1.01.
- **Fridges and drink machines** (`glows` in light.c) shine and light what is before them: the drinks along the store's back wall,
  the open case along its side, and the machines on maps 14 and 15. The casing stays dark (`frame`). Shelves are not looked up,
  so the light ends at `reach`. The owner found the first strengths far too much: keep it faint. A test of which way a surface faces made dashes on the open case's thin shelves: leave it out there.

- **Washed out colours.** Light was added to each channel by itself, which lifts the weakest most, and dimming what is painted
  white made it grey. Saturation fell by 7 to 11% in the store, the drink machines' room and the offices. `lighten` in
  `indirect.frag` keeps the surface's hue, and bright paint is not dimmed. Compare saturation with Original's in all rooms.

To stand anywhere on a map, call `fmCharaPosSet` in every frame, as in `send_sun`. The entrance overrides one call.

### Frame interpolation (2026-12-28)

The game takes 59.94 steps a second and draws a picture for each. "Frame interpolation" on the Graphics page (F8, off by
default) draws more pictures in between for screens above 62 Hz, with the graphics card only. The game's steps, input and
sound do not change. The idea is that of the Twilight Princess port Dusklight: keep the last two steps and draw what lies
between them. The code is our own.

- `motion_send` in `hhobject.c` sends each object's number and the camera matrix along with the drawing, as writes to
  registers the GS does not have (`desktop_motion.h`).
- `motion.c` keeps every corner of the 3D world before its division by the distance, for two steps. The same object has
  the same corners in the same order. What was not there before stands still in the world. Flat shapes go along if they
  show the same and moved less than 64 pixels. One that suddenly moves more than 8 pixels, over 4 times the step before,
  hops as on the PS2, like the highlight of a menu. Sudden changes of its color are not mixed either (`shape_from`).
- A triangle cut at the camera (`cut_near`) has corners partway along an edge. One step before, the cut was elsewhere on that
  edge, so place and texture go from one cut to the other. The depth goes by the corner in front, as in `cut_near`. The one
  behind had its depth 16 times too large at first, so walls beside the free camera flickered even when nothing moved, and in
  widescreen so did the plant behind the window of Shinji's room.
  When a corner passes the camera within a step, the pictures in between can still be off for that one step.
- After a cut everything is shown where it is. A cut is a camera move of more than 110 pixels on average, or of more
  than 24 and 4 times the step before (`is_jump`). A shaking camera reaches 200, so its fastest steps count as cuts.
- `gpu_between` draws the kept lists again with `move.vert`, into targets of its own. Where the game blurs by drawing
  over its last picture, the last two of those are mixed (`mix.frag`), or the blur would pulse.
- `light.c` keeps the models of two steps as well, so shadows and reflections move along. The light samples of Advanced
  belong to the room and are gathered once a step.
- `show_between` in `game.c` spaces the pictures evenly at the screen's rate. The picture lags by up to one step (16.7 ms)
  more than without. The step's own picture is not drawn unless the next one needs it (`gpu_put_off`).

Measured on a 144 Hz screen at 1080p, walking in Misato's kitchen: 144 pictures a second with Original and Advanced, at
most 7.6 ms apart with Advanced. That was before the lighting got faster (next section). Not measured: speed on the
screen in attack scenes and other rooms.

`--between N` with `--shots` also saves N pictures per step. The one at 0 must look like the finished one before. Checked
that way: the kitchen in 4:3 and 16:9 and all three lightings, attack scene 20 with its shakes and blur, a launch on the
way to a battle and a story still. Finished pictures are the same as before the change, bit for bit.

### Faster lighting (2026-12-28)

What cannot change the picture is no longer worked out:

- `haze` finds the part of the way to a pixel that is in a window's light and samples only that.
- When all samples of the search for something in the way are hidden, the finer ones are left out (`sun_visibility`,
  `giants_by`, `fixture`, `below`). With nothing near, the sun takes 8 fine ones instead of 24.
- `smooth.frag` leaves places alone that have no grain (`even`).
- `lit_by` skips surfaces where its result does not count, and the panel those that are painted too bright for it.
- The offices' ceiling takes 12 and 16 samples instead of 24 and 24. With 8 and 12 differences begin to show.
- The light samples of Advanced are renewed some at a time (see there).

The lighting's time on the card for one picture, in ms, at 3x (1080p) with 86 pixels of margin, one person in the room:

| | Enhanced before | now | Advanced before | now |
|---|---|---|---|---|
| Kitchen, day | 2.22 | 1.14 | 4.10 | 2.04 |
| Kitchen, night | 1.48 | 0.83 | 2.98 | 1.79 |
| Store | 1.81 | 0.92 | 3.64 | 2.09 |
| Office | 3.75 | 2.70 | 4.14 | 3.05 |
| Classroom | 2.15 | 1.51 | 2.88 | 2.31 |
| Drink machines (14) | 2.00 | 1.56 | 2.85 | 2.25 |
| Attack scene 20 | 1.64 | 1.04 | | |

The rest of the picture takes 0.8 to 1.6 ms there and 2.8 in the attack scene. At 5x the kitchen's lighting went from 7.7
to 4.6 with Advanced, the office's from 10.4 to 7.5, the attack scene's from 4.6 to 3.0.

Compared with before in 26 views of 17 rooms at different hours in both modes, and in 328 pictures of a walk, the store and
the attack scene: at most 0.13 of 255 apart on average, and at most 0.06% of the pixels by more than 4.

### Faster still (2026-12-30)

The whole picture on the card, in ms, on this PC. 3x with 86 pixels of margin unless it says otherwise:

| | Before | Now |
|---|---|---|
| Kitchen, Advanced | 3.05 | 2.1 |
| Kitchen, Advanced, 5x | 7.1 | 4.4 |
| Kitchen, Advanced, 1x | 1.07 | 0.85 |
| Office, Advanced | 3.85 | 2.6 |
| Store, Advanced | 3.55 | 2.5 |
| Store, Enhanced | 2.55 | 1.57 |
| Store, Original | 1.35 | 0.9 |
| Attack scene 20, Enhanced | 3.84 | 2.3 |

- **Light for fewer places.** `light.frag` runs for one place in 2 by 2 pixels or more (`places`). `rough.frag` gives a pixel
  the light of the four places around it if they lie on the same surface and agree to within 2.5 of 255, and marks it in a
  depth buffer (`settle`). Only the pixels left over, at edges, run the full shader. The office's papers looked lighter until
  the weight for painted light was averaged over a small neighbourhood.
- **The scene.** `whole.frag` is `prim.frag` without the alpha test (both include `prim.glsl`). The card can then check the depth
  before the shader runs. `gpu.c` uses it when the test cannot fail, and drops blending where the alpha is always 128.
- **Fewer passes.** Marks and the giants' facing are drawn together, the finished picture is no longer copied where nothing
  mirrors, and `add.frag` writes it directly otherwise.
- **Fewer samples** where more made no difference: a ceiling over 1.5 m away, lamps over 1.2 m away, a person's shadow once a
  ring finds nothing of them, narrow openings over 3 m away. An opening as wide as the office's 6 m window needs all of its columns.
- **Repeated textures.** Nearly everything the game uploads is what it sent a step before. With the card, `gs_image` knows an upload of
  whole pages by its checksum and only notes in `later` what the pages should have. `bring_page` writes it once something
  reads the memory itself. Whatever new code reads or writes `memory` must call it first.
- **Models for the lighting.** Which way corners face is only worked out for giants and clicks. On the kitchen walk with Advanced the
  processor needs 24 million cycles for a step instead of 28.

Compared with before in 26 views of the rooms in both modes at 2x and 3x: at most 0.74 of 255 apart on average, in the office,
where 1.2% of the pixels differ by more than 4. Elsewhere it is under 0.7%. In 83 pictures of attack scenes at most 0.03 apart.
Every picture of a walk, with interpolation too, and of a fast flight of the free camera was compared for flicker: none.
Timings only mean something with one program on the card at a time and enough work to keep it at full speed. Not measured
on a slower PC.

### Lighting buffers and filters (2026-12-30)

- `light_draw` uses `air[0]` and `air[1]` first for the coarse light, then for reflections. Once both axes
  of the full-size filter have finished, `light[0]` holds the light and Advanced can put the lit scene
  in `light[1]`. When neither reflections nor sunlit air follow, it exchanges this texture with the
  caller's target. Both must have the same dimensions, format and usage. Read the target again after the call.
- Only the full-size pass above 1x needs a depth buffer to mark pixels already lit. Passes that write
  every pixel skip the initial clear. With no sun the renderer skips the sun map pass. With interpolation
  the store only splits that pass when gathering probes.
- At 86 pixels of margin this saves 22.5 MiB at 3x and 46.4 MiB at 5x in either mode, counting texture
  data before driver overhead. Count all 512 rows of the render target. The savings are one full-size
  RGBA8 texture, three coarse RGBA8 textures and a coarse D16 buffer. At 1x the full-size D16 goes too.
- `smooth.frag` reuses the four colours from the grain test and the two neighbouring depths from the
  slope test. That saves six reads per axis for filtered pixels away from the border. The panel samples
  run in rows to avoid integer division per sample. Filter weights and sample counts stay the same.

Checked 350 captures on Linux, including the apartment walk at 1x through 3x and 5x, battle, offices,
the classroom, drink machines, the store and interpolated pictures. 349 matched byte for byte. In one
interpolated store picture with Enhanced, six pixels went from 6 to 7 in red. Windows built. No timing run.

### Lag in attack scenes (2026-12-28)

In the first battle the game lost steps after the angel's laser and in the scene with the glowing eye: the card needed 9.0 and
14.7 ms for one picture at 3x with Advanced lighting and the HD pack. Drawing the scene took most of it, not the lighting.

- What the PS2 draws without its depth when it fails the alpha test takes a second round. Nearly every surface has that
  test, but in most either all pixels pass or none do. `alpha_range` works that out from the least and greatest alpha
  of the texture (`GpuState.low`, `high`) and of the corners (`Draw.low`, `high`), and `draw` leaves out the empty round. For
  pictures in between, the corners' alpha one step before counts too (`widen_ranges`). The glow is 10,000 squares over
  each other, 11 times the screen: 9.4 ms before, 1.4 now.
- `prim.frag` works out the columns and rows of four neighbouring texels once, without divisions.
- HD artwork with the same alpha everywhere, drawn smaller than it is, is read with the card's filter: 4 reads for 16 texels
  (`averaged_fast`). The others still need `averaged`, or clear texels would lend their color.
- `show_between` leaves a picture in between out while the card still has the last two to draw (`gpu_behind`).
  Before, they piled up and the game had to wait.

| Live, 1080p at 144 Hz | Laser before | now | Glowing eye before | now |
|---|---|---|---|---|
| One picture, ms | 9.0 | 5.1 | 14.7 | 5.1 |
| Steps lost | 37 of 320 | 1 | 73 of 260 | 0 |

The step still lost is the one that loads the explosion's artwork (20 ms). The first two points do not change a single pixel. With
the third, pictures of the first battle and the kitchen are at most 0.19 of 255 apart on average.

### Processor and memory (2026-12-28)

| At 3x with Advanced lighting, frame interpolation and the HD pack | Kitchen before | now | First battle before | now |
|---|---|---|---|---|
| Processor, million cycles for one step of the game | 72 | 44 | 39 | 25 |
| of these the vertex programs | 26 | 8 | 12 | 5 |
| Memory, MB, hidden run | 271 | 185 | 367 | 148 |

146 pictures of both places, the laser and the glowing eye are the same to the pixel.

- **Vertex programs are compiled.** `tools/vu_blocks.py` makes C of the stretches in `vu_blocks.txt` during the build, and
  `find_made` finds each one by a hash of its steps. A stretch that is not in the list runs in `interpret` as before,
  three to four times slower, with the same results. The list has 125: the first battle, the rooms, and all 68 attack scenes
  of `D_battle_01F5E508`. To add more, play with `eva2 --vu-blocks FILE`, run `tools/vu_blocks.py --add FILE` and
  build. Compiled and interpreted were run on the same input 314 million times without a difference. That check
  is not one of the tests, so repeat it after a change to the generator or to `interpret`: run both in `vu_run` and
  compare the registers, the data, q, i and the clip flags.
- **Texture uploads** are written a block of 256 bytes at a time (`put_blocks`). A palette that did not change is not read again.
- **Decoded textures** are freed once the card has them. `texels` decodes one again if it is needed, but only
  while it is the texture in use: later the PS2's memory may hold something else. Font sheets keep theirs for `hd_glyph`.
- **The HD pack** keeps the keys of its letters and checksums of the sample rows. The shape of a letter is read at its first use.
- **Commands between the threads** share their memory (`spare_take`), instead of 32 that each grow to the largest size.
- Corners that neighbouring triangles share are worked out once for frame interpolation (`motion_finish`).

Looked at and left alone: starting takes 0.05 s; the HD artwork for a new scene takes about 22 ms for 70 MB, on several threads;
`-O3` saves 5% in the kitchen and nothing in battle. Without lighting nothing is reserved for it: at 1x without the pack the
game needs 110 MB of memory and 125 to 270 MB on the card. What is left is spread out and mostly copying the 4 MB of textures
that the game sends for every step.

### A PC that is too slow (2026-12-29)

The owner's test of 0.9.2 on four PCs showed Advanced lighting flashing in Misato's apartment on three of them, and more lag than the
drawing alone explains, some of it for a while after a battle scene.

- **Both had one cause.** The PS2's display interrupt (`func_00106EC0` in `cdfile.c`) draws the present picture again in every
  period. When a PC was late, `vblank` in `kernel.c` ran the interrupt once for each period missed, all at once. The lights go with a picture's
  first drawing only, so the second one had none: a picture without lighting. And each missed period cost the drawing of
  another picture, which made the PC later still. Now the interrupt only counts the missed periods (`desktop_catching_up`), and a picture is never drawn twice.
- **Pictures are left out** when the game is late and the card still has the last one to draw (`gpu_leave_out`), at most three in
  a row. The game then keeps its speed instead of going into slow motion. If a later picture needs one that was left out, as for blur, it is drawn
  first (`needs_last`, `draw_owed`).
- **Software drawing** leaves pictures out too (`gs_late`, since 2026-12-30). In battle three quarters of the processor time goes to filling pixels, so only that is
  saved. The shapes are put aside (`held`) and dropped once the next picture has painted over all of their pages. If something reads or draws on one of them
  before, they are drawn after all, in order.
- **Motion blur** in the attack scenes mixes each picture with the one before, so by that rule none could be left out. If a late picture uses what it drew itself
  as a texture just as the last drawn one did, on the same pages, it goes for good (`goes`). The blur then has the last picture that was drawn and trails a little longer.
  Whatever is new, as a scene that keeps a picture for later, is still drawn exactly. The graphics card has no such rule, so there blurred scenes are always drawn.

| Walking in the apartment, live | 0.9.2 | now |
|---|---|---|
| One processor core, software drawing | 28% of full speed, 190 ms at worst | 58%, 37 ms |
| First attack scenes, software drawing with the time of one processor core (now: 2026-12-30) | 35% | 69% |
| The same with 60% of a core | 18% | 37% |
| Advanced at 1080p, each picture drawn 12 times to imitate a slow card | 23% | 100%, 4 of 10 pictures left out |

Checked with 1111 pictures of the walk in each lighting: with one to three periods passing at random they are the same to the pixel as
without delays. Those of a PC in time did not change, except that Advanced renews the quarters of its light samples in another order (at
most 3 of 255). With 2 of 5 pictures left out at random, all others are the same, in the walk
with Enhanced and Advanced and in 1100 pictures of the first battle.

Software drawing with 4 of 10 left out at random: all 657 others of the walk and all 1367 after the battle are the same, and in the story and the battle all but those with
blur (14 of 1278, 219 of 1029). `test-gs` checks the rules with small pictures.

To see it again, have `desktop_vblank_wait` return 2 or 3 now and then in a run with `--frames`.

### The developers' debug menus (2026-12-30)

All of them are still in the game. In a copy with the flag set, the free roam menu ran in HERZ: the teleport list, everybody's present action, the item list and a story event.

- **Free roam:** `func_free_01F202B0` (`freedbg.c`), opened with Select by `func_free_01F1E438` once `D_001D3910 & 0x1000` is set. HERZ keeps Select for its bar
  (`input.c`). 22 entries, ten of them submenus with 170 more (tables from `D_free_01F7F7D0`), and 27 in `func_free_01F3FF70` (`fcdebug.c`).
- **Events** (`unk_1f6ea0.c`): story events `func_001026C8` (table `D_001D29A0`, 93), endings `func_00102B80`, Angels appearing `func_00102FF0`,
  battles only by result `func_00103460`, battle events `func_00103888`, scenario starts `func_00103CE8`. The developers warn that free roam may not be right afterwards.
- **Battle:** switches in `D_001DC368`, names in `D_battle_01F62640` (`func_battle_01F42338`): no death of Evas (2) or Angels (4), no shutdown (0x20), no berserk (0x8000),
  Evas (0x100), Angels (0x200), UN (0x400) or armed buildings (0x800) stand still, Angel visible (0x80), J.A. 2 appears (0x2000), and no demos or events
  (1, 8, 0x40, 0x1000, 0x4000). With 0x80000000 Select opens a menu in battle (`func_battle_01F17E40`). `func_battle_01F59600` sets up a battle: Angel, episode, units, city, player.
- **Title:** `func_title_01F027C0` starts any of the 27 scenarios as any of 16 characters.
- **Setters:** money `func_00165810(character, yen)`, skills `func_00165A88`, items `func_00165E08`, Eva health `func_0015D190`, new Eva `func_0015D5F8`, new weapons
  `func_0015D5D0`, cleared scenarios `func_0017F710`, needs `free_01F26B00`, secrets `func_00167170`, a switch of the story `func_00164C18`.

### Extras (2026-12-30)

A page like the settings, always in the bar and in the title menu. It begins with the achievements (next section) and the mods. "Cheats / debug" below the mods (`options.extras`, off at first) adds
the other pages: information, cheats, and scenes and battles to look at. Off, it also ends what they keep on, and turning it on begins without any of it, so that only a
cheat used from then on marks the playthrough. If it is not marked yet, turning it on asks first (`overlay_ask_cheats`), and then not again until a file has been
loaded or saved (`desktop_file_used`, called in `saveload.c`). Loading a game or beginning a scenario turns off the rules and the clock speed (`desktop_cheats_off`); the switch
itself and the scenes to skip stay. The switch is off at every start of the program and is not in the options file. The title menu leads to the same page (`desktop_extras_run`),
but there it only has the first two tabs, and the switch is dark and cannot be chosen (`foot_shut`), as all the rest is about a running game.

- **Files.** `pages.h` describes a page with tabs (a `Book`), and `settings.c` draws and works all of them. `extras.c` has the tables of this one, on the PC side.
  `cheats.c` is game code (in `GAME` in `desktop_game.py`) and changes the game with its own functions. A new entry is a row in `extras.c`. New Japanese letters need
  `tools/ui_font.py`.
- **A.T. and feelings** follow from what somebody remembers and cannot be set. A cheat adds one memory of the kind that raises or lowers the value, as weak as is enough
  (`feel`), and holds the A.T. where it was when a feeling changes.
- **Teleport, passing time, places open to all and the developers' menu** wait for the free roam loop (`desktop_cheats_wait` in `anno.c`) and need the player to stand free.
- **Battle switches** are the game's own in `D_001DC368`, set in every step, and are kept in the options. The three messages about skipped scenes in `btdebug.c` are left out.
- **The mark.** The first cheat sets story bit 0x1FFF, the last one, which nothing else uses. Saves carry it and a new scenario clears it. Skipping scenes does not set it.
  No achievement counts once `cheat_used()` is true.
- **Scenes and battles** run in a game of their own (`HOLD_AND_SHOW` in `game.c`, `START_SHOW`, `cheat_show`), which begins with a copy of all that a save of the running
  game would hold. The running game waits as it does for the load screen, and comes back when the scene ends, when the battle hands over to another mode, or with "Return to game".
- **Another character, another scenario** (`SHOW_SWITCH`, `SHOW_SCENARIO`, `another_game`) take the place of the running game (`START_OTHER` in `game.c`). Free roam starts
  again from the copy, as after loading a save, only with another player. That is why nobody's action survives, and why nothing in free roam has to be told of it. Only those
  who are around can be switched to. A scenario can start as anybody, who is then put into the story and, if they were on their way, into a room of theirs. As in the
  developers' list, scenarios 1 and 5 then go without their opening. Starting one also unlocks it, since the load screen looks for other scenarios' saves only after that.
- **Angels:** the flags, the next one (`free.next_angel`) and its time are the game's own. At 0 hours it comes with the next minute, and a defeated one can come again.
- **Info** only reads (`cheat_look`). Names of actions come from the game's tables (`imtitle.c`), so they are in English with the translation mod. They are Shift-JIS, and
  `ui_from_game` turns them into letters of `ui_font.inc`, which has all that `imtitle.c` uses.
- **Free camera** (`look_around`): the developers' one with other controls (`desktop_fly` in `input.c`). It starts with the angle and the zoom of the camera that is on. The
  game's people are paused, and the pad reads as untouched. It is no cheat, so F7 or a click on both sticks (`camera_key` in `game.c`) works without the cheats, too.
  Where the player's character is not standing free, that plays the sound of an empty choice bubble (0x3E).
  While it is on (`desktop_flies`), nothing is left out that it could see. The game's rules are made for its own cameras, and walls, floors and rooms came and went:
  - The PS2 drops a triangle with a corner too near, behind or far beside the camera. The renderer cuts it instead, as it does beside 4:3, but in the whole picture (`gs_whole`).
  - The table of rooms and doorways (`fvarea.c`; Misato's flat and one other place have one) knows no tilt and hides walls by the compass. All its pieces are shown.
    Hiding only what the walls hide was tried and given up: the table's outlines are looser than the walls and some ceilings are listed with the wrong rooms, and it saved little.
  - The test whether a model is in the picture is too strict near the edges (`out_of_sight` in `hhmodel.c`).
  Black areas that stay are real: most models have only the sides that the game's cameras see, and the Commander's office is a flat picture.
  In the flat a picture takes 3.3 ms there, and 2.1 in play (1.7 before, with the gaps). Other places cost the same as before.
- **Moved textures.** The game sends its textures again to other places in the PS2's memory all the time. `texture_find` in `gs.c` knows one by its content wherever it is. Before,
  each place counted as a new texture, until the store was full and all of them were decoded again in every picture.
- **A setting below a list** is the tab's `foot`; the list is two lines shorter then.

### Achievements (2026-12-30)

40, in the first tab of Extras. `achievements.c` (PC side) has the table, in the order of the page: name, goal, a hint if it is hidden, and what counts. Each is a set of numbers of one kind (enemies,
scenes, endings, scenarios, items, single deeds) or a highest number (secrets). `achievements.txt` in the settings folder keeps them for all saves together, so loading an older
save or deleting a file takes nothing away.

- **Looks.** The tab is a grid (`cards` in `Tab`, `draw_cards` in `settings.c`), two columns of gold cards, darker until they are earned, the picture too.
  `achievement_card` draws them, also the one that slides in at the lower right, where the game has its clock. It stays for 3 seconds. "Achievement pop-ups" under Options, HERZ switches it off.
- **Hidden ones** (19) are "???" with a hint and a black picture, and come after all others (`achievement_at`) until they are earned. "Fresh from the GeoFront" is shown from the
  scene in which Kaji arrives (14) and "Look What I Found" from the one with Kaworu (41): `.known` in the table, " shown" in the file. `notice_frame` also looks for these two in
  the story's switches, as anybody whose scenario begins after them has met the two. "Ten Stories" is shown as soon as a scenario besides Angel Attack can be chosen (`func_0017F700`), "A Hopeless Situation" with Shibamuratic Balance,
  and "Every Way It Ends" as soon as an achievement for one of the endings is earned (`saw_ending`). A game over does not show it, though it plays ending 0.
- **The cards' pictures are cut from the player's own disc** when a card that is not hidden is first drawn (one per frame, `ready`). The repository only has a file, a member and a rectangle
  for each (`.art` in the table), never a picture. They have to be square on the screen: 6/7 as wide as high in the disc's pixels. `disc_file` reads a whole file from the folder, the
  image or a mod, `desktop_picture` decodes it and `ui_picture` scales it down. A picture that cannot be read leaves a hexagon. Loose `.ZPT` files are a size and raw deflate data.
- **Hooks.** `desktop_notice.h` lists what is reported. Most of it goes through `notice.c` (game side); the calls in the game's source are behind `EVA2_DESKTOP`. Nothing counts
  with `cheat_used()` or while a scene or battle from the Extras page runs (`overlay_viewing`).
- **Don't look at the story's switches for past events.** Scenarios begin with many scenes seen and enemies defeated. Only secrets, items, money and who has been met are read from the state,
  once a second in free roam, so they also count for older saves.
- **Enemies** count where the battle is won (`btflow.c`), Iruel where its scenes mark it (`func_00174BC0`), Jet Alone where the chase is won. The story defeats Gaghiel and Leliel in
  the first minutes of scenarios 2 and 3, so "Get in the Robot" wants a battle fought as a pilot. The same script command also marks enemies that only stop coming (scene 89).
- **Ending 0 is also the one after any game over.** "I Mean It This Time" is noticed where the pilot quits (`im_join.c`, and `btflow.c` when refusing to fight).
- **Assassins.** Scenes 24 to 28: only the rescue lets a day pass. 63 to 66 and 82 to 85: rescued if nobody has died in the scene.
- **Scene 42**, before the last battle, always kills one of Misato, Ritsuko, Maya, Makoto and Shigeru. "Everyone Goes Home" allows that death and Kaworu's.
- **New weapons and new Evas** come in scenes 90 and 89 at the start of a free roam turn (`func_free_01F1FC80` and after, `system.c`). The weapons need Ritsuko's A.T. to have reached 75 less one for each
  turn. The Evas need the S2 engine (0xA02), Units 00, 01 and 02, and ten people well (state 1). Unit-01 takes the engine in scene 4 of the battles, the second time it goes berserk (`func_battle_01F3E1E8`):
  mood 8, below half its health or without power, its pilot's A.T. at least 100 less 4 for each turn (25 at the least), the player's 30. "Angel Food" is reported by `notice_victory`, when the
  damage report begins, so that its card does not cover that scene or the story told after it. It is reported first, or it could come as late as the save screen. Tried in the first battle with a private build.
- **Forged trip plans** are remembered in story bits 0x1FFA to 0x1FFE, which nothing else uses. Forging is the only source of plans that was found.
- **Item 61**, the custom plugsuit, has no source in the game, so 61 of the 62 items are needed.
- **Ending 4** (after a victory) is Instrumentality all the same: Rei visits everybody with "let's go back", and says "welcome back". The picture of the hands belongs to ending 2.
- **Tried in the running game:** a won battle and a won final battle, the chase, endings 1 and 3 to 5, scenes, both kinds of rescue, a kiss, running away, hacking, quitting and two forged trips, most of them
  started by a private build. The openings of all 27 scenarios earn nothing. **Not tried:** Iruel, ending 2, finishing a scenario, and everything over a whole playthrough.
- **Testing an action by force:** only those with bit 0 in `D_0038DAF4` may start by themselves. Others (113, 362) must follow in a running conversation, or they crash without `imInit`.
- **Tabs:** if they are too many for the page, arrows beside them lead to the rest (`tabs_seen` in `settings.c`).
- **Developers' menu:** `developers' menu = 1` in the options file adds it to the end of the Scenes page. Choosing "never mind" in its teleport list stops the program with
  the game's own assertion (`fmmapdb.c`, map 0).
- **Tests:** `--extras BITS` turns all its pages and that menu on, with those battle switches. All 136 scenes ran to their end and back, and all 17 battles began,
  with pilots, Misato and Gendo. Gaghiel, Sandalphon, Sahaquiel, Leliel, Arael, Tabris and Jet Alone have no battle map in the original either.
  All 27 scenarios began, each as its own hero and as four others, and a save made after switching loads with the mark.

### Discord status (2026-12-30)

`presence.c` (PC side, a thread of its own) talks to the Discord app on the same PC: `discord-ipc-0` to 9, a named pipe on Windows and a socket in `XDG_RUNTIME_DIR` on Linux, also inside the folders of the
Flatpak and the Snap. No library of Discord's is used. HERZ itself sends nothing over the internet for it. "Discord status" under Options, HERZ switches it off, and it is on for new players.

- The application belongs to the owner's Discord account. Its number is public. The picture is `native/desktop/icon/herz.png` from GitHub's master branch, loaded by Discord, so that file must stay in its place.
- `tell_friends` in `game.c` asks the game once a second (`cheat_now`, `cheat_look`), and `describe` makes the two lines. Changes go out at most every 4 seconds, as Discord takes 5 in 20.
- **Nothing that gives the story away:** scenes and endings are "a story scene". Bardiel, Tabris and the Mass Production Evas are not named. Kaworu's room and Central Dogma are "NERV".
- `notice_battle` is called at the start of a battle's flow and at its end. `notice_scene_begins` and `notice_scenes_end` say when a scene runs (event types 0, 1, 6, 7 and 8).
- `test-presence` has a stand-in for the app. Tried with the real app on Linux in a scripted game up to the second free roam, and the pipe with a stand-in under Wine. Not tried on real Windows.

### Next steps

1. `gs_far` stays on when drawing changes from the graphics card to software during a run, which garbles rooms in widescreen.
   Players cannot do that: the setting is only read at the start.

The save browser (`make desktop`) stays as a test fixture.

## Standalone tasks (2026-12-19)

Run `make -f native/Makefile test` on Linux with GCC, glibc, pkg-config
and SDL3 and zlib development files. This needs
neither the original executable nor PS2Recomp. For the scheduler alone use
`test-tasks`. The same target passes with
`CFLAGS="-fsanitize=undefined -fno-sanitize-recover=all"`.

`native/desktop/tasks.c` builds the scheduler section of `src/hahig/hhtask.c`
with `EVA2_DESKTOP_TASKS`. The game maintains the priority list, free slots,
sleep counts and scratch reservations. In place of EE register saves the
desktop switches contexts with `platform_context_switch` in `platform.c`, on a
single game thread with a separate 256 KiB stack per slot. Call
desktop_tasks_shutdown() on the game thread when finished. Task handles are
opaque. The task debug page and EE cache flush are disabled here.

Call `desktop_tasks_init()` before creating tasks and `func_00137250()` once
per simulation frame. Use `hhTaskKill` to cancel another task. Returning
from an entry or calling `func_00137630` ends the current task. The desktop
path retains the next runnable candidate before the free list reuses the
link. The tests cover equal priority ordering, nested yields, sleep,
suspend and wake, exit, cancellation and 100 passes through all 32 slots.
They also run the real `func_0015C5D0` controller wait from `src/gmmain.c`
with scripted device responses for connection and timeout.

## Desktop input

```sh
distrobox enter ps2dev -- make -f native/Makefile test-input input-monitor
distrobox enter ps2dev -- build/native/input-monitor
```

The monitor runs the standalone scheduler at 60 ticks per second. F1 and F2
select the displayed port. Escape closes the window. F3 or gamepad Start
opens a stick-mode selector. Navigate with port 1, use Circle to apply or
Cross to cancel. The setting applies to both ports for the session.

The selector runs the original `func_0014DDF8` from `src/choose.c` as a
HiG task. It owns repeat, wrapping, confirmation, cancellation and restoring
the previous pad mode. SDL draws the choice records using diagnostic text.
The settings and labels are specific to this monitor. Original window art,
fonts and menu sounds are outside this build.

For a headless check
use `SDL_VIDEODRIVER=dummy build/native/input-monitor --smoke` inside
the build environment.

The keys and the mouse are described under [Keyboard and mouse](#keyboard-and-mouse-2026-12-27).
In the monitor the direction keys are the D-pad.

SDL gamepads use physical button positions. The keyboard shares port 1
with the first gamepad and keeps it connected when that pad is removed.
The monitor enables left stick as D-pad. The adapter latches digital
presses between ticks, clears keyboard state on focus loss and maps the
full signed axis range to 0–255. The [settings](#the-bar-and-the-settings-2026-12-28)
changes the keys and buttons.

After SDL initialization call `desktop_input_init(true)`, forward SDL
events to `desktop_input_event` and call `desktop_input_step` once before
each task frame. Close with `desktop_input_close` before SDL shutdown.
The adapter initializes the two pad records and guard words, supplies
type 7 packets and uses the original stick calibration table. The port
state machine and button globals come from `src/debug.c`. The original
`src/pad.c` processes sticks, edges and repeats. The connection check
in `src/gmmain.c` runs as a task.

`test-input` uses synthetic keyboard events and two SDL virtual gamepads.
It covers walking and running, clicks and the wheel, hotplugging, independent ports, all 256 horizontal axis values,
trigger buttons, focus loss, short taps and repeat timing observed by a
scheduled task. Menu tests cover wrap, apply and cancel. It also passed with undefined-behavior sanitization.
Physical controller testing and validation on Windows hardware remain open.
