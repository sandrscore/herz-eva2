# Reviewing HD artwork

Run from the repository root. The tools use Python 3.11 or newer, Pillow, NumPy and fontTools.
Rendering the HUD requires rsvg-convert, fontconfig, DejaVu Sans Condensed Bold, Noto Serif CJK JP
Bold and Black, Noto Sans CJK JP Medium and Bold, Noto Sans Regular and Black, and Noto Serif
Bold and Black. The portraits also need the two upscalers listed under Portraits and a Vulkan
graphics card. All generated art, references, packs and
reports belong under build/native/hd. The game needs only a compiled pack.

```sh
out=build/native/hd
tool=native/desktop/hd
uv venv "$out/venv"
py="$out/venv/bin/python"
uv pip install --python "$py" pillow numpy fonttools
"$py" "$tool/test_hd.py"
"$py" "$tool/catalog.py" --disc disc
```

Open `build/native/hd/index.html` locally. No web server is required. Use the search
field for a member, archive, registration or RGBA hash. Find copies shows identical
pixels across archives. The count on each entry refers to the base disc. Choose a
cell, zoom, drag the overlay slider or preview a PNG without changing the library.
A URL ending in `#time_num.zpt` starts on the clock. The swatches show RGB with the
original 0–128 alpha in the tooltip. The displayed image uses 0–255 alpha.

For English, generate the translation with `python3 tools/english.py` and add
`--english build/native/eva2/english` to catalog.py. English rows cover members of
overridden files, including unchanged members. Unchanged archives use the base rows.

Start each restoration from the disc artwork. Previous HD work is for comparison only.
Use the Compare archived pack filter to see it. Keep the old title logo out of previews.

The optional `--pack DIR` imports a prior review directory with art-handoff.json,
selection.json and art/*.png. Use `--audit PATH` for its historical findings.json.
Pass both language trees to check both variants. An entry is verified when the
reference pixels, member, size and candidate file agree with the manifest. It still
needs visual review. A withdrawal in an earlier audit is attached to the artwork
revision when the file is available. Keep previous selections and source files intact.

The scan covers HGPT and HGMT members of HAR archives and loose ZPT files. It shows
the top mip level. It does not discover procedurally generated textures, font files,
video, or arbitrary images embedded in other formats. Cell records are explicit game
metadata. A sheet without records may still be cropped by code at draw time.

## Build the HUD preview

```sh
"$py" "$tool/hud.py"
distrobox enter ps2dev -- python3 tools/desktop_game.py
distrobox enter ps2dev -- build/native/eva2/eva2 --hd "$out/preview.hd" --exe eva2.elf disc
```

The build reads GAME/SCREEN.HAR from the catalog. It does
not need an archived pack. It writes SVG masters, 4× PNGs, masters.js and
preview.hd. Select New HD artwork in the browser or open
`index.html#new/time_bar.zpt` to compare the clock. Each language entry uses the
same art when the visible pixels agree. Edit the curves in clock.py and hud.py
and rebuild. Generated SVG and PNG files are overwritten.

The clock frame uses 33 visible rows in a 34-row texture. Its fill has native
alpha 100. The four action windows share a 193 × 57 frame with alpha 77.
The symbols rotate independently of their housings so they remain upright.
The game still supplies the descriptions inside the windows.

The A.T. gauge has separate Japanese and English nameplates. Generate the
catalog with the English tree to include the translated sheet. Labels on the
English sheet use the translations from mods/translation-en/textures/ui.json.
Their placement follows the source ink extents. Font outlines are embedded in
the local SVGs, so the viewer does not need to resolve fonts. The separate
duel-test.hd contains only the opponent sheets awaiting visual verification.

For a single replacement, copy the full RGBA hash from the browser and supply
one `--replace HASH PNG` per texture. For example, to try only the digits, run

```sh
id=$("$py" "$tool/clock.py")
"$py" "$tool/pack.py" --replace "$id" "$out/digits.png" "$out/digits.hd"
```

The compiler accepts uniform 2×, 3× and 4× images. It writes a JSON review sheet beside
the pack. Check the dominant opaque colors, changed empty cells, shifted ink bounds
and isolated edges. Dominant color is omitted for high-color images and images without
opaque pixels. These are diagnostics. Inspect the actual picture at display size,
including selected and dimmed states. Keep editable masters for corrections.

## Menus

menus.py draws the lettering, sashes and buttons of these screens, and hud.py adds them
to preview.hd:

- title menu, loading, saving, options, scenario selection and the honeycomb behind them
- status page of all sixteen characters, items and secrets
- store, state of the Evas and the city, need labels in free roam
- maps of Tokyo-3 and NERV, with their KEEP OUT signs

The words are tables in menus.py, or come from the translation. Each one is fitted to the
bounds of its ink on the disc sheet, with the partly covered outer pixels counted as
fractions. Gradients follow the disc's colors and transparency without its 256-color
bands. No font has the proportions of KEEP OUT, so those letters are traced. The English
sheets are drawn whole, so the specks of Japanese and the seams that the translation's
patches leave are gone. A sheet with a patch that has no place in the drawing is an error.

logo.py draws the title logo and the copyright lines. The logo is flat, so tracing.py finds
the outlines of its strokes and Latin letters in the disc image at build time. Edges become
straight lines that meet in sharp corners, or curves in the lettering. The letters are
traced by their dark rims, since many of their lines are thinner than a pixel. 新世紀 is
type, because its thin strokes are lost on the disc.

All 27 scenario plates are redrawn (PLATES in menus.py; see Portraits for their faces). The
translated plates keep specks of the Japanese titles, which the redrawn ones leave out. Map
pictures, glows and the loading strip keep the original art.

Seen in the game: everything except sash22 (saving) and the need labels. Scenario selection
was opened with a debugger marking all 27 scenarios as cleared. The status pages of characters
other than Shinji were opened by setting the character with a debugger. The store was only
seen in English. The store, the maps and the state screen were opened from
a room with a debugger.

Clear pixels in a pack have the disc's color, not the black that SVG rendering leaves,
because filtering can mix it into an edge.

## Portraits

portraits.py enlarges the sixteen status portraits, and the faces on the scenario plates, with
upscalers trained on anime line art. hud.py then adds them to preview.hd. Give names, such as
`plate01`, to redo only those.

```sh
"$py" "$tool/portraits.py"
"$py" "$tool/hud.py" --glyphs "$out/glyphs.bin"
```

Unpack these releases into `build/native/hd/upscalers/esr` and `upscalers/w2x`. They run
locally and are not part of the game.

- Real-ESRGAN v0.2.5.0, `realesrgan-ncnn-vulkan-20220424-ubuntu.zip` from
  github.com/xinntao/Real-ESRGAN, SHA-256
  `e5aa6eb131234b87c0c51f82b89390f5e3e642b7b70f2b9bbe95b6a285a40c96`
- waifu2x 20250915, `waifu2x-ncnn-vulkan-20250915-linux.zip` from
  github.com/nihui/waifu2x-ncnn-vulkan, SHA-256
  `848e0fba55657d34da90b775b8139e9806dc754798b029f95e106ba8850a731f`

Three models draw every portrait:

- `sharp`, Real-ESRGAN's anime model, has the cleanest lines and is the base. It guesses at
  details of a few pixels, drops very faint lines and brightens thin light ones.
- `soft`, Real-ESRGAN's anime video model, invents less.
- `close`, waifu2x without noise removal, keeps the most, with the disc's rough edges.

The tool puts the disc's colors back, and FIXES names the boxes that come from `soft` or
`close`: eyes, buckles, zippers, seams. The outlines are drawn over a near-black ground and
cut by a separately enlarged alpha. Filling the clear pixels from their neighbors instead
breaks the outline into dashes.

The owner approved this look on Shinji's portrait. For new art, compare the face, small
metal parts, dark seams and the outline on black with the disc, and add a box where the
sharp model is wrong. Thin lines look darker than on the disc because the same ink covers
less width, and that is right. The small print on Pen Pen's name plate is three pixels high
on the disc and stays unreadable.

The owner found a plain upscale of the first plate wrong at the shadows under the eyebrows, the
nose and an eyebrow's end: the models add red edges, spikes and stray lines there. retouch.py
draws those parts by hand as outlines measured in disc pixels. Check brows, eyelid creases,
noses, freckles and line ends on every new face.

The 27 plates show 16 characters. SAME in portraits.py names the plates that repeat a face pixel for
pixel. Toji, Kaji, Kaworu and Gendo each have a second plate with the face one or two pixels to the
side, so its boxes (`moved`) and outlines (PLACED in retouch.py) move with it.

The status portraits show the same drawings at about 90% of that size, so PLACED also carries the
outlines over to them. Inside a face, `soft` is the best start (INNER) and `close` draws the nose
without the red edges of the other two. Zippers and pendants also come from those models: `sharp`
turns their brown lines black and gray metal white. Rei's nose has a white halo on the disc, which
every model takes for a shape, so it is drawn by hand. The disc's eyelid creases on Kaji's portrait
are a smudge. Their lines come from the larger plate.

A sharpening filter was tried first and rejected: thin ink lines became thick and gray, broke
where they meet, and left a halo on black.

The game draws pure black in a 24-bit picture as clear, so pack.py stores such references that
way and the plates have clear corners.

## Runtime

`--hd FILE` opts in for that launch on the graphics card. Restart after replacing a
pack. The CPU renderer continues to draw the originals. The loader checks the full
visible rectangle against the decoded GS texture, including colors under transparent
pixels. It expects power-of-two padding to the right and below. It leaves picture
buffers alone. Ambiguous matches, different palettes, bad checksums or missing packs
fall back to original pixels. Identical visible references share artwork across uses.
A dynamically altered atlas or an upload with a different layout can miss. Verify
the match messages on stderr and inspect captures before counting coverage.

EVA2HD01 starts with those eight ASCII bytes and a little-endian u32 entry count.
Each entry has five little-endian u32 values (width, height, scale, reference CRC32,
art CRC32), then packed RGBA reference and artwork rows with PS2 alpha. Bounds are
4096 entries, 256 MiB total reference data and 1024×1024 per native texture.
The GPU cache reads art on demand. There is no game data in the source tree.

## Dynamic text

Build the glyph dictionary after generating the translation. Install Noto Sans
CJK JP Bold alongside the serif font. For a disc-only build omit --english.

```sh
"$py" "$tool/glyphs.py" --english build/native/eva2/english
"$py" "$tool/hud.py" --glyphs "$out/glyphs.bin"
```

The 16px Gothic and 22px Mincho sheets change while the game runs. The builder
reads the code mapping and exact bitmap keys from the two HGFT files. It sets
Japanese text from the corresponding Noto faces and translated ASCII from the
translation's IBM Plex Mono Bold. The original bitmaps supply placement and
identity. The game controls advance, color, wrapping and animation. Different
codes that use the very same letterform can share a key. Ambiguous patterns and
unrecognized cells keep the original drawing. The local glyphs.json lists the
characters represented by each size.

The 22px font does not always draw what a code says. Eight Greek and Cyrillic places
hold the game's own signs: A. and T. (as in A.T. Field), J. (as in J.A.), N² and S². They
are listed in COMBINED in glyphs.py. Every other glyph is compared with its bitmap, and
one with more than 40% of its ink out of place keeps the original drawing, as does a
character the typeface lacks. The builder prints those. They should only be rare signs
and box lines.

EVA2HD02 uses the same texture records as EVA2HD01 and appends glyphs.bin.
Three little-endian u32 fields give record count, payload size and payload
CRC32. Each record starts with one byte for the native cell side (16 or 22),
then its 1-bit square packed MSB first with only the last byte padded, then
a 4× coverage square with one 0–128 byte per output pixel. The renderer checks
the source cell before mapping a triangle onto a glyph page. It uploads each
matching letter once on demand.

The preview also includes the shared window01 sheet. Its nine frame pieces
stretch separately. The page indicator and scroll markers occupy the remaining
cells. The four button symbols and seven direction arrows in controls-test.hd
are separate until reviewed during play.
