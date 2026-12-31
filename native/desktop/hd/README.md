# Reviewing HD artwork

Run from the repository root. The tools use Python 3.11 or newer, Pillow, NumPy, SciPy, fontTools and lz4.
Rendering the HUD requires rsvg-convert, fontconfig, DejaVu Sans Condensed Bold, Noto Serif CJK JP
Bold and Black, Noto Sans CJK JP Medium and Bold, Noto Sans Regular and Black, and Noto Serif
Bold and Black, and Ghostscript's Nimbus fonts. The portraits also need the two upscalers listed under Portraits and a Vulkan
graphics card. All generated art, references, packs and
reports belong under build/native/hd. The game needs only a compiled pack.

```sh
out=build/native/hd
tool=native/desktop/hd
uv venv "$out/venv"
py="$out/venv/bin/python"
uv pip install --python "$py" pillow numpy scipy fonttools lz4
"$py" "$tool/test_hd.py"
"$py" "$tool/catalog.py" --disc disc
```

Open `build/native/hd/index.html` locally. No web server is required.
When HD artwork is available the gallery opens first. Pick a category
and click a thumbnail to open the HD image. Use the arrow keys to browse,
Space to switch between HD and disc, and Escape to return to the grid.
Click a picture to zoom. Thumbnails use disc pixels to keep browsing light.
Side by side opens the inspector for that picture.

In the texture inspector, use the search
field for a member, archive, registration or RGBA hash. Find copies shows identical
pixels across archives. The count on each entry refers to the base disc. Choose a
cell, zoom, drag the overlay slider or preview a PNG without changing the library.
A URL ending in `#time_num.zpt` starts on the clock. The swatches show RGB with the
original 0–128 alpha in the tooltip. The displayed image uses 0–255 alpha.

For English, generate the translation with `python3 tools/english.py` and add
`--english build/native/herz/mods/translation-en/disc` to catalog.py. English rows cover members of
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
distrobox enter ps2dev -- build/native/herz/herz --hd "$out/preview.hd" --exe eva2.elf disc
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
the local SVGs, so the viewer does not need to resolve fonts.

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
pictures and glows keep the original art.

Seen in the game: everything except sash22 (saving) and the need labels. Scenario selection
was opened with a debugger marking all 27 scenarios as cleared. The status pages of characters
other than Shinji were opened by setting the character with a debugger. The store was only
seen in English. The store, the maps and the state screen were opened from
a room with a debugger.

title_items.py draws the title menu's Extras and Quit, which are not on the disc. Without options it writes
native/desktop/title_items.inc, the pictures in the PS2's resolution that are part of the program. After changing that,
build the pack again. `title_items.py --add PACK` puts the sharp ones into a pack that does not have them yet.

Clear pixels in a pack have the disc's color, not the black that SVG rendering leaves,
because filtering can mix it into an edge.

## Story and mini-event stills

Run the following from the repository root with the catalog and other artwork
in place. The example uses the existing glyphs.bin for dynamic text.
Omit `--glyphs "$out/glyphs.bin"` for a pack without those glyphs.

```sh
"$py" "$tool/contour_stills.py"
"$py" "$tool/cards.py"
"$py" "$tool/hud.py" --glyphs "$out/glyphs.bin"
"$py" "$tool/audit_pack.py" "$out/preview.hd"
```

contour_stills.py runs the same 4× trace as the twelve-still study.
It takes the EVENT and IM entries from stills.catalog, including distinct
translations, and leaves that catalog's exclusions alone. It also takes the
three maps that are one painting (`MAPS`): the commander's office, an office
ceiling and the bath. It reserves the members in redraws.catalog for the dedicated
drawings below. Generate those separately with redraws.py.

Painted backgrounds that are no stills are traced as well: the pictures of Terminal Dogma, and those
in `SCENES`, for events, the briefing and the menus. The bath, shower and undressed stills in
stills.LEFT_ALONE stay as they are on the disc. Where the shape is in the alpha, `cut_out` traces that
too: once for a hard edge, as an emblem has, and at many levels for the lit lettering of the test plugs.
The ripples behind the title and the credits repeat, so `tiled` traces them with their neighbors around.

The places of the two travel menus (`nmap` and `wmap`) and the dim pictures behind them are
traced too, at the owner's request. A place has a frame, which the trace would wash out and bleed
into the painting. `framed` traces the painting alone and draws the rings in the disc's colors.
To see the menus, send a free-roam task to func_free_01F45918 (city) or func_free_01F45C00 (NERV)
under gdb.

The tracer reads RGB directly from each disc image and, except for frames and cut-out shapes, repeats the
original alpha mask exactly across each 4×4 block. Files in `contours/`
are named by member and reference hash. Rerun to resume, or use
`--rebuild` after changing the tracer. Set `--workers N` to limit memory
use. hud.py includes completed files only. Check the render has finished
before compiling a full pack. In the audit CSV, look for `contours/`
and check lost, gained and alpha are zero, except for frames and cut-out shapes.

## The maker's logo and a spare ring

`"$py" "$tool/maker.py"` draws the Alfa System logo of the game's start and a faint ring, `title02`, in
2 seconds. The logo is flat, so its large letters are arcs, curves and straight sides, with numbers fitted
to how much of every disc pixel they cover. The brushed あ is traced. The small print is DejaVu Sans
Condensed, a relative of the disc's typeface, word by word at the disc's place, size and weight; its spelling
("deveropment") is the disc's. The ring is drawn from its shade by distance from the middle. No code asks
for it: the title draws its rings with lines. In widescreen
the logo's white and its line go on to the sides (`PLACE_SPRITE` in opening.c).

## The loading screen

`"$py" "$tool/loading.py"` draws the small logo and the running strip in 2 seconds. The logo is logo.py's title
logo at the small one's place and size, with a slightly stronger white outline, as on the disc. The strip repeats
one word. Its V, A and N have thin and very thick strokes that no typeface has, so they are built from strokes and
serifs. The other letters are Noto Serif. Every place and width was fitted to the disc's pixels.

## The street map of the Jet Alone minigame

`"$py" "$tool/ja_map.py"` draws the eight tiles as one map, so nothing breaks where they meet. Only its
lines have red in them. Those along the pixels are copied. Slanted ones are fitted, drawn as straight lines
and joined at their corners. The green glow under them is the disc's, enlarged softly. It takes 10 seconds.

## Text cards

cards.py draws the 654 text cards: Angel names, episode titles, battle reports, place names and the
quotes of the heart labyrinth. The owner compared a trace of the disc's lettering with the closest free
font (Noto Serif CJK Black) on six cards and chose the trace. The font changed the shapes of the letters.

A card is flat ink on a flat ground, so a pixel's grey is the share that a letter covers. outlines.py
uses that. It makes straight sides, corners and long curves and moves them until they cover the same share
of every pixel, then drops the points that the pixels do not ask for. That keeps a straight stroke
straight, which a plain contour does not. Gaps thinner than a pixel, as in 獲, get a step of their own,
because the first outline loses them. The contour trace for stills would merge such strokes.
Strokes thinner than a pixel, as in 覚, are put back the same way.

Two kinds of card have their own settings. f013_14a and the MYTELOP test cards have no grey edges, so
their steps are smoothed and they measure further from the disc than the rest. The stripes and large
letters of the red ALERT screens (ev099) have noisy edges and are drawn with as few points as possible.

Each different letter is traced once, into `cards/letters/`. The cards become `cards/NAME-KEY.svg` and
`.png`. English lines are set in Noto Serif Bold, which drew the translation's layers, and must
repeat the layer in mods/translation-en at the disc's size or the tool stops. The clear cards have a thin
even black rim. On the disc that rim is a broken line of dark pixels, so the audit counts some lost and
gained pixels for them.

Rerun to resume, or use `--rebuild` after changing the tracer. `cards/report.csv` compares every card
with the disc at the disc's size, the furthest off first. test_cards.py checks the tracer on shapes with
known outlines.

## Lettering and panels

`panels.py` draws the result screens, lessons, episode titles, day cards
and eyecatches at 4x. `INKS` names every picture and its flat colors. Pictures that are not listed keep the
disc's art.

```sh
"$py" "$tool/panels.py" --workers 10          # everything: several minutes the first time
"$py" "$tool/panels.py" study04 tutorial      # only these
```

Each picture is split into the share of every pixel that an ink covers and the ground under the inks.

- Letters and frames are traced with `outlines.py`, like the text cards. The shapes are kept in
  `panels/letters`, so a second run only traces new ones. `--rebuild` traces all of them again.
- Words up to 20 pixels high that no outline fits closely are too small to trace. Their edges are followed
  at many tones instead, which keeps the disc's shapes and the narrow gaps inside a kanji.
- The ground is enlarged along its own edges, without the bands of the 256-color palette.
- The red card of the Bandai logo is drawn as a rounded rectangle (`CARDS`), round on the screen.
- The English was set in fonts by `tools/translation/eva2_ui.py`. The same code draws it again at 4x over
  the panel without its words. Every run checks that the panel and the words at the disc's size make the
  translation's picture.

`panels/report.csv` lists how far each picture is from the disc when it is shrunk to the disc's size.
Look at the pictures too, because a letter can be close in every pixel and still have a wrong corner.

## Credits

`credits.py` sets the credits in fonts at 4x. Traced from the disc their small letters looked enlarged, and
the owner asked for real fonts. `WORDS` has every line, in the order of the cells of its sheet.

- The names are in Noto Serif CJK Black, Latin letters in SemiBold, the headings in Noto Sans CJK Medium.
- `hud_letters.fit` finds where the disc has every letter. The Japanese then gets one size and an even pitch,
  as the disc's typesetter had it. The fits are kept in `hud/letters`; the first run takes several minutes.
- The glow is blurred again from the new letters. `BLUR`, `GLOW` and `BLUE` were measured on the disc.

## The battle display

`battle_hud.py` draws the display over a battle anew: name plates, tags, bubbles, bars, gauges, icons and all
their words. Traced lettering of 8 to 16 pixels looked sloppy there, and the owner asked for a rework.
`battle_menus.py` does the same for the briefing, sortie and operation menus (BRIEF, MISSIO and OPERAT), and
`battle_hud.py` runs it too. Both draw with `hud_picture.py`.

```sh
"$py" "$tool/battle_hud.py"               # everything, about a minute
"$py" "$tool/battle_hud.py" b_f00 ic      # only these
```

- Frames, plates, digits of seven segments and icons are exact shapes in the disc's pixels. Their colors are
  sampled from the disc, without the bands of its palette.
- A word is set in real letters, and `hud_letters.py` lays them over the disc's word: first the whole word, then
  every letter, which may move and widen a little, and the weight. Results are kept in `hud/letters`. Delete
  that folder after a change to the fit.
- The large Japanese letters come from the text cards, whose typeface is the same, and the katakana names of the
  Angels are whole lines of the Angels' cards. Noto Serif and Sans CJK have the rest.
- In Japanese, pilots, tags and gauges are Helvetica (Nimbus Sans), narrow or wide. EVA, J.A. and the round
  digits are Times Bold. No font has the square letters of "EVA 01 TEST TYPE" and "3RD ANGEL", so `STROKES` draws them.
- The words of the English translation come from its own renderer at four times the size (`translated`), so font,
  size and place are those of ui.json. Another typeface there looked wrong to the owner.
- All digits of a readout have one height, and the bare ends of 1, 4 and 7 reach as far as a full digit's corners.
- OPERAT has no English version in the translation, so the operation menu stays Japanese in English play.
- To see the menus, run the game under gdb with a new game's keys, stop at func_battle_01F06DA8 and continue at
  func_battle_01F06070 (briefing and sortie) or func_battle_01F04E68 (operation).
- A silhouette is enlarged smoothly. Traced, it got corners that the disc does not have. Where a name lies on a
  head, the head comes from the sheet that shows it without the name.
- The small map's ground goes through the models. Its frame, letters and marks are drawn.

Compare a change with the disc at the same scale before keeping it. Neighbors that slide into each other and a
letter that covers the tip of the next word are the usual faults.

## Redrawn stills

The owner decided against upscaling models and image generators for this pack. They smooth lines on
purpose, distort small lettering and leave a waxy look, and touching up only fixes what someone
notices. Every edge, line and letter is drawn. What is only soft paint on the disc, such as clouds and
shading, may be the disc's own, enlarged evenly between the drawn edges. The owner approved this mix on
the blue Angel (a002_01a). A picture that is not better that way keeps the disc's pixels.

redraws.py holds the story stills drawn so far:

- F013, DANGER (four pictures that blink its parts on and off)
- BS094, the password screen, in Japanese and English
- BS006, the EMERGENCY honeycomb (alert_art.py)
- IM033111, Shinji's face with closed eyes
- a002_01a, e and n, the blue Angel by day, in the evening and at night

```sh
"$py" "$tool/redraws.py"               # or only some, by member: f013_11a
```

How the graphics are made:

1. Look at it close up and decide what it consists of: typeface, strokes, corners, light. DANGER
   and PASSWORD are Helvetica, squeezed. No typeface matches 危険, 希望 and ALERT, so those are drawn
   stroke by stroke in the disc's coordinates (`fitting.drawn`).
2. fitting.py moves these outlines until they cover the disc's pixels as on the disc. Straight
   edges stay straight and curves smooth. It cannot add a shape. A wrong typeface or a missing
   stroke shows as a difference that does not go away. A start more than about three pixels off
   collapses the letter, so look at the result.
3. Colors are read from flat places on the disc. For light, `glow` solves how strong each width of
   blur is.
4. render prints how far the result, reduced to the disc's size, is from the disc. DANGER is at
   0.05 of 255. The lit pictures are at 2 to 3, because their edges are meant to be sharper than on the
   disc. The number does not replace looking at both pictures side by side.

The fonts are Ghostscript's Nimbus Sans (`/usr/share/ghostscript/Resource/Font`) and DejaVu Sans.
EMERGENCY repeats one tile through a perspective, crisp in front and out of focus at the far end.

**Faces and scenes** are drawings in the folder drawings, one text file each, and painting.py
explains the format. PAINTED in redraws.py lists them. What matters:

- Trace the disc under rulers at 8x to 14x, to about half a pixel. The solver corrects that much. It
  slides small lines elsewhere if they start far off, so compare eyes and mouths first and hold points with =.
- Get the disc's glow right before judging lines. IM033111 is 30% crisp drawing under 70% of a glow
  2.6 pixels wide. Taken for evenly blurred, its ink came out 60% too heavy. The Angel has no glow.
- `@` areas keep the disc's paint. Straight things made by hand need `set stiff 0.3`, or they lean.
- `set texture` lays back what the drawing leaves out. Without it wood grain and the marks on books are lost.
- A fold or shadow that is soft on the disc stays undrawn. With an edge it gets a light rim.
- Scenes under the white grid are drawn without it. grid.py then draws its lines, sharp.
- The day, evening and night versions of a scene share one drawing. Only the colors are found again.

Seen in the game: two of the four DANGER pictures, the English password screen, EMERGENCY, Shinji's face
and the three Angels, placed over a room with a debugger, not in their own scenes.

### Trying an automatic trace on a crop

Run `"$py" "$tool/trace_study.py"` after cataloging the disc. Open
`build/native/hd/trace-study/index.html` for six comparisons. The HTML embeds
all images and drawing instructions. Click an image to toggle full size.
The separate painting.py drawings use crop coordinates. Copy each elsewhere before editing
because the next run writes the same files. No pack is built.

To try another crop, select a preset and supply the left, top, right and
bottom coordinates in disc pixels. Right and bottom are exclusive.

```sh
"$py" "$tool/trace_study.py" --case lid --members IM033111 --box 224 205 306 306
"$py" "$tool/test_trace_study.py"
```

Open `trace-study/custom.html`. The first member supplies the geometry.
Additional members reuse it and fit their own colors. Check alignment first.

- `lid` finds isolated dark shapes on a flat light background. It skips
  shapes touching the crop boundary and shapes with holes. It can turn
  rounded edges into points, as on the nose. Check the tips at 4x.
  Both eyelids and the nose keep IM033111's original 70% wide glow
  in the finished drawing. The soft edges are intentional.
- `coat` follows thin dark strokes that cross the crop from left to right.
  Keep junctions outside the selection. The two shoulder seams in e001_05a
  and f048_02a fit one drawing despite the change in lighting.
- `door` expects a dark vertical post over a horizontal stripe. It fits
  straight sides across the crossing. The stripe gets one flat color.

The presets include assumptions about the original blur. The last panel
shows absolute RGB error multiplied by six after rendering at 1x with
that blur. Inspect the 4x result separately. Earlier drawings,
when available, are used only in the comparison.

### Full-frame cel study

Run `"$py" "$tool/cel_study.py"` after cataloging the disc, then open
`build/native/hd/cel-study/index.html`. The page embeds the disc, the
4x trace, a 1x error view and, if available, the earlier IM033111 drawing.
Select a view and use the arrow keys to compare the same spot at full size.
This study leaves the preview pack and drawings folder alone.

The palette, stacking order and broad limits on each paint were chosen
for this still. The tool estimates colors under the glow, then uses the
surrounding paint to estimate ink coverage. Restricting the background
blues to the sides keeps them from breaking the thin mouth line.
The SVG holds filled curves and two gradients. One short hand-drawn
path joins the ear and cheek on the left. Check hair tips, the right
ear and the ends of thin strokes against the earlier drawing.

Keep a copy of `face.svg` before editing. A fresh trace overwrites it.
The SVG shows the underlying paint. To see the finished picture with
the original glow, render an edited copy with
`"$py" "$tool/cel_study.py" --render path/to/edited.svg`. This updates
the gallery, face.png and error.png. The tests in test_cel_study.py
use synthetic colors and require rsvg-convert.

### Two characters in color and sepia

The hand-drawn version changed the expressions and proportions. For a
direct trace run `"$py" "$tool/pair_contours.py"`. Open
`build/native/hd/pair-contours/faces/index.html` to check the two faces
at fixed positions and magnification. The full scene is in
`build/native/hd/pair-contours/index.html`. Color and Sepia are the new
studies. Disc shows the originals. Redraw shows the earlier hand drawing
if available. The pack stays unchanged.

Trace each picture independently. Estimate the paint beneath the glow,
then follow brightness contours with quadratic curves. Use the disc's
local colors and retain soft gradients away from the ink. No feature
coordinates are supplied to the tracer. The two rectangles in faces()
only crop the finished pictures for review. Compare the sideways glance,
the angles of the brows, the ends of both smiles and the jawlines.
test_pair_contours.py checks stroke placement and crop alignment.

#### Twelve more stills

Run `"$py" "$tool/contour_batch.py"` to apply the same 4× trace to
twelve stills without tuning. In `build/native/hd/contour-batch/`,
open `details.html` for aligned crops or `index.html` for whole frames.
Both pages embed all their images. Use the arrows to change frames,
click to zoom, and press 1 (trace), 2 (browser smoothing) or 3 (disc
pixels) to compare the same spot. Use `--gallery-only` to rebuild the
pages from existing PNGs. The coordinates in CASES only select crops
after rendering. These RGB previews stay outside the pack.

Check the profile lashes and cat whiskers for cleaner lines, the small
press conference face for changes to the eyes, and the alert lettering
for merged strokes. The shoreline and glowing armor show how close
the trace can look to ordinary smoothing.

#### Earlier hand drawing

For the hand-drawn version run `"$py" "$tool/pair_layers.py"` and open
`build/native/hd/pair-layers/index.html`. The viewer includes the two
disc stills and the previous trace if it exists in pair-study. Both
studies stay out of the pack.

Edit drawings/pair.paths in disc coordinates, back to front. Each row
has a paint name, stroke width (zero fills the shape) and SVG path data.
An @ region samples the visible interior separately in each still.
The seams follow local lighting. Other colors are pairs in COLORS.
The renderer adds the glow and transfers broad shading from the disc.
Putting the full pixel difference back made the eyes and seams look
rough even though it improved the error at 1x. Inspect the eyelids,
chin marks, hair tips and lapels at full size. Run test_pair_layers.py
to check for color bleeding and dither.

#### Earlier automatic trace

Run `"$py" "$tool/pair_study.py"` and open `build/native/hd/pair-study/index.html`.
The standalone page includes both originals, the 4x studies and the earlier
color study if present in pilot/pair-new.png. For before-and-after review,
save the old PNGs under pair-study/previous with the same names before
running the script. It leaves the pack unchanged.

The two disc pictures e001_05a and f048_02a line up. Trace eight nested
contours from their combined brightness and sample each picture's own paint
within the resulting bands. This keeps the bright sky and sepia falloff
separate. Thin seams and facial features need more guidance. DETAILS gives
starting strokes for twelve regions. Fit them to the color picture, then solve
the paint again for sepia with those coordinates fixed. Hold the short marks
on the chin and the hair highlights in place so they cannot spread into a
neighboring shadow.

The first trace lost fine contrast even at disc size. Restore missing
detail separately from each original by averaging each 4x4 block, then
applying the remaining difference in two passes. The disc has a colored
checkerboard pattern, particularly on the red sweater. Suppress it in the
correction while retaining the wider glow. Check the eyes, stubble, hair
highlights and seams at full size. Some edges still show the disc grain.
The method assumes the same composition in both pictures. Tests in
test_pair_study.py cover contours touching the frame and paint separation.

## Characters

faces.py prepares conversation portraits. copies.py draws smaller pictures from them. bodies.py
prepares the close-ups and standing figures that slide past in some scenes (BODY). All three use
upscaling models. The owner looked at them and wants them kept: a redraw of the portraits was worse.

rooms.py prepares places, one at a time: the rooms, furniture and props, and the people who are seen
there, whose skins models.py enlarges. The owner approved this after a pilot in Shinji's room. The
pack has every place that can be walked through: Misato's and Rei's apartments, the school, the store
and NERV (`nerv` is all of its rooms). It also has the 3D attack scenes: `battle` was the pilot (Eva-01,
Sachiel, the city at night, and Kaworu in Terminal Dogma), then came `evas`, `angels`, `city` and
`effects`, and `map`, the green map between the attacks with the Geofront and the main shaft. A place is done when every picture has been looked at beside the disc's, because the models
drop faint detail, bend straight frames and misspell small print. See "Rooms" below.

Everything else enlarged that way stays out of preview.hd: the story stills (stills.py) and the skins
of people who are not seen in a finished place. The loader identifies textures by their
pixels, so hud.py also leaves out full-screen EVENT and IM references that other families share.

```sh
"$py" "$tool/faces.py"
"$py" "$tool/copies.py"
"$py" "$tool/bodies.py"
"$py" "$tool/models.py"
"$py" "$tool/rooms.py" apartment
"$py" "$tool/rooms.py" school
"$py" "$tool/rooms.py" store
"$py" "$tool/rooms.py" rei
"$py" "$tool/rooms.py" nerv
"$py" "$tool/rooms.py" battle
"$py" "$tool/rooms.py" evas
"$py" "$tool/rooms.py" angels
"$py" "$tool/rooms.py" city
"$py" "$tool/rooms.py" effects
"$py" "$tool/rooms.py" living
"$py" "$tool/rooms.py" map
"$py" "$tool/battle_hud.py"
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

upscale.py runs three models and puts the disc's colors back:

- `soft`, Real-ESRGAN's anime video model, follows the disc best.
- `sharp`, Real-ESRGAN's anime model, has the cleanest lines but guesses at details of a few
  pixels, turns thin brown lines black and adds red edges around noses.
- `close`, waifu2x without noise removal, keeps the most, with the disc's rough edges.

The outlines are drawn over a near-black ground and cut by a separately enlarged alpha. Filling
the clear pixels from their neighbors instead breaks the outline into dashes.

### Rooms

Tracing contours does not work here. Most of these pictures are 64 to 256 pixels wide, and the trace
came out no sharper than the disc and turned print into dots. What rooms.py does instead:

- `soft` draws edges and shading, and `close` is used where `soft` wiped out something faint, such as
  the holes of a wall socket, a cupboard's seams or strands of hair (`mix` in upscale.py).
- Carpets, wallpaper and paper doors keep the disc's own speckle, with finer speckle of the same color
  and strength over it. It averages to nothing at the disc's size.
- English signs are drawn again from the translation's font. The models made "Coms" of "Come".
- The kitchen's calendar and the store's ice cream sign fill much of the screen when the light switch or the
  freezer is used. prints.py draws them again in the disc's typeface, a wide and heavy Helvetica, with the
  same digits in every number.
- The television keeps the disc's straight frame, so that it does not move between states. Computer
  screens keep their plain blocks.
- Leaves and food have clear pixels filled from the nearest color, or they get a dark rim.
- Windows keep the disc's straight outlines. The models see invented colors in the clear panes, and
  bent the bars at every corner (`FRAMES`).
- Letters that lie on their side on the sheet are enlarged upright and turned back (`TURNED`).
- The subjects in the school's timetable are ten pixels wide. The models and tracing both garble them,
  so they stay the disc's, enlarged evenly, as do some straight parts a pixel or two wide (`PLAIN`).
- From the store on, each model draws a picture turned and mirrored in all eight ways, and the average
  is used (`steady` in upscale.py). One pass bends straight lines and makes rows of dots uneven. The
  apartment and the school were approved before this and keep their single pass (`ONE_PASS`).
- The store's packets, magazines and price labels have rows of dots for words. An even blend of the two
  models keeps the dots apart without bending the packets (`PRINT`). It also suits the crossed threads
  in the metal of the Eva's cage and the glow of the lamps on the drink machines.
- NERV and Rei's apartment have much print of a pixel or two: Ritsuko's papers, flyers, cans and the
  names on the MAGI. The models turn it into scribble, so it stays the disc's, enlarged evenly (`PLAIN`).
- In battle, `soft` loses thin light lines: the trim of Eva-01's spine and the lit rims of the holes in
  its chest and in Sachiel's mask. `close` keeps them (`CLOSE`, `PRINT`). The other Evas have the same
  drawings in other colors and the same repairs. Two faint lines across Eva-01's jaw are gone on purpose: they were the stair steps of the black
  eye socket beside it in the picture.
- Fire, smoke, sparks and A.T. Fields fade out at the edge, and the models give them the edge of cut
  paper. In `SMOKE` the models draw the paint only and the fade is the disc's, enlarged evenly. Letting them
  draw the fade as well puts an outline around the smoke. Explosions, smoke, blood and the teeth of a saw are
  done this way. Pure glows are the disc's, enlarged evenly (`GLOWS`): A.T. Fields, sparks, a shockwave and the
  light on two Angels. The models lose the fields' streaks and make firm shapes of the rest. Bands that repeat
  sideways are enlarged with their other end beside them (`BANDS`). Muzzle flashes, impacts, beams and
  lightning have firm edges and are enlarged as usual.
- The game has the developers' viewer for attack scenes, which shows any Eva, Angel, weapon and time of
  day. To film scenes, run the game under gdb with a new game's keys up to the first battle: stop in
  func_battle_01F28368 and set the first word of its argument to 0 (load everything), stop in
  func_battle_01F287F0, move the stack pointer down 4 KB and continue at func_battle_01F24720 with a
  pointer to four zeros and 1. At every stop in func_battle_01F24DB0, write the scene to show to its
  second argument: scene, side, angle, Eva, second Eva, Angel, map, 0, 0, 1, 0, time of day (0 to 2).
  D_battle_01F5E508 lists the scenes and who can be in them. Other pairs crash.
- Shadows, skies, the light of televisions, chopsticks, two cans and a pen are also in `GLOWS`: they are too
  soft or too small for the models. Pictures of one plain color and static are left to the disc (`LEAVE`).

To add a place, name its archives at the end of `PLACES`, render it, and compare every picture. What an
earlier place has too is not drawn again (`shared`), so approved pictures stay as they are. MAPOBJ archives
repeat the skins of everyone who can appear in that place.

**Start from the largest drawing.** `FACE/fNN_EE_1` (384 by 672) holds the drawings that the
status portraits, scenario plates, save files and menu cards were reduced from. Enlarging the
small ones needed hand-drawn noses and eyelids. The large ones need none. SOURCES in copies.py
places each small picture on its drawing. The gold frames of the dialogue's and the menu's cards are
drawn as true curves (`framed`), because the models keep the disc's stair steps in the corners.

- Conversation portraits are 3x, since the game shows them at up to 1.33 times their size. `soft`
  draws them. It narrows round pupils to a V, so the eyes are its average with `sharp`.
- `fNN_EE_2` holds three mouths and three pairs of eyes. The game draws them over the body at the
  place in the last cell. They are enlarged in place on the body, so no seam shows.
- Most menu cards have a straight mouth that no large drawing has. Theirs comes from the card.
  Two cards also have other clothes (CLOTHES).
- The 65 drawings of BODY are 4x and drawn by `soft` alone. Their pupils are large enough to stay
  round, and `sharp` adds lines to the whites of the eyes.
- The battle portraits (BTFACE, FACEPLT) are other drawings and are enlarged directly, like the
  cards of people without a large drawing. `close` keeps the lettering behind the cards.

The tools for skins and scenes, kept for comparison only, work like this:

- The skins (CHARA, with copies in the maps) are soft paintings. `soft` draws them, since `sharp`
  adds ink lines, with the average of both around the eyes.
- The scenes (EVENT, IM) are 3x and drawn by `soft` alone, which suits line art, paintings and
  screen lettering. CLOSE lists six scenes that mix in `close`, for worn metal, cloth and small
  writing. LEFT_ALONE lists scenes of bathing and undressed characters, which stay as they are.
  The 512 by 448 text cards and the lettering of IM033101 are not included yet.
- Many scenes lie under a white grid, whose lines the upscaler thins and breaks. grid.py takes it
  off by its exact opacity, so the drawing is enlarged whole, and lays it back on top. A few
  scenes have a grid that does not match (b094_02a, e and n, f071_01a, n004_01a, n010_02a). They
  are enlarged with it.
- `soft` removes the film grain of the brown flashbacks. They get finer grain back, as strong as
  the disc's in each part of the picture: it is weak on the faces and strong toward the edges.

The shader averages HD artwork that is drawn at less than its size, such as a face across the
room or any 4x picture at the PS2's resolution. Otherwise thin lines would break and shimmer.

For new art, compare brows, eyelids, pupils, noses, mouths and line ends with the disc up close,
also with the art reduced to the disc's size. The owner rejects small inventions there. A
sharpening filter was tried first and rejected: thin ink lines became thick and gray, broke
where they meet, and left a halo on black.

The game draws pure black in a 24-bit picture as clear, so pack.py stores such references that
way and the plates have clear corners.

## Runtime

`--hd FILE` opts in for that launch on the graphics card. F10 switches between the originals
and the pack, letters included, while the game runs. Restart after replacing a pack. The CPU renderer continues to draw the originals. The loader checks a fingerprint of the full
visible rectangle of the decoded GS texture, including colors under transparent
pixels. It expects power-of-two padding to the right and below. It leaves picture
buffers alone. Ambiguous matches, different palettes or missing packs
fall back to original pixels. Identical visible references share artwork across uses.
A dynamically altered atlas or an upload with a different layout can miss. Verify
the match messages on stderr and inspect captures before counting coverage.

The format is EVA2HD04, described in packfile.py. Pictures are compressed without loss, to about a
fifth, and building the preview pack takes about two minutes. Bounds are 16384
entries and 1024×1024 per native texture. A pack has none of the original pictures and letters, only 64-bit
fingerprints of them. The game still reads EVA2HD03, which had the originals. Packs in older formats must be built again. There is
no game data in the source tree.

The game reads the index at the start. A texture is compared by the fingerprints of three of its rows first, and then
by that of all of it. Artwork is unpacked by up to six threads, straight
into the memory that goes to the card. It has one texture for each picture, without the power-of-two
padding, and keeps up to 256 MB of them. Other uploads often change what is around a picture in the GS
memory. That does not load it again. What reads the texture more than a pixel outside the
artwork gets the original. The game checks sizes but no checksums, which would take 0.4 s at the
start. audit_pack.py checks them. `make -f native/Makefile test-hd` tests the loader, also with
damaged packs.

In 9000 periods of a loaded save (episode card, story, conversations) loading took 2 ms in a
typical picture that needed new artwork and 3.5 ms at worst. The budget is 16.7 ms.

## Dynamic text

Build the glyph dictionary after generating the translation. Install Noto Sans
CJK JP Bold alongside the serif font. For a disc-only build omit --english.

```sh
"$py" "$tool/glyphs.py" --english build/native/herz/mods/translation-en/disc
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

A pack with fonts has glyphs.bin after the pictures.
Three little-endian u32 fields give record count, payload size and payload
CRC32. Each record starts with one byte for the native cell side (16 or 22),
then its 1-bit square packed MSB first with only the last byte padded, then
a 4× coverage square with one 0–128 byte per output pixel. The renderer checks
the source cell before mapping a triangle onto a glyph page. It uploads each
matching letter once on demand.

The preview also includes the shared window01 sheet. Its nine frame pieces
stretch separately. The page indicator and scroll markers occupy the remaining
cells. The four button symbols and seven direction arrows are drawn as well.
