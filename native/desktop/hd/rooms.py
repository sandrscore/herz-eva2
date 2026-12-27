"""Enlarge what is seen in a place to 4x: its rooms, furniture and props, and the people in it.

Two models draw the rooms. `soft` has the best edges and shading but wipes out whatever is faint,
such as the holes of a socket or the speckle of wallpaper. `close` keeps that and spoils the edges.
So `close` is used only where the disc has detail that `soft` lost (see `mix` in upscale.py). Each
model draws a picture eight ways and the average is used (`steady`), except in the first two places.
The rest are repairs for pictures that neither model draws well. Look at every picture of a new place
beside the disc.
"""

import argparse
import json
from pathlib import Path

import models
import numpy as np
import panels
import prints
from copies import original
from pack import load_catalog
from PIL import Image, ImageDraw
from scipy.ndimage import distance_transform_edt, gaussian_filter, median_filter
from upscale import MARGIN, SCALE, enlarge, mix, picture, pixels, shrink, steady, upscale

REPO = Path(__file__).resolve().parents[3]
# MAPGMK00 has the changing parts of several places, such as lit walls and window frames.
PLACES = {
    "apartment": ("MAP/MANSION.HAR", "MAP/MAPOBJ01.HAR", "MAP/MAPGMK00.HAR"),
    "school": ("MAP/X_21.HAR", "MAP/MAPOBJ21.HAR"),
    "store": ("MAP/X_23.HAR", "MAP/MAPOBJ23.HAR"),
    "rei": ("MAP/X_19.HAR", "MAP/MAPOBJ19.HAR"),
    # The command room, then the laboratory, canteen, offices, halls and the Eva's cage.
    "nerv": ("MAP/ISSUE.HAR",)
    + tuple(f"MAP/X_{n}.HAR" for n in (10, 11, 12, 14, 15, 25, 27, 40))
    + tuple(f"MAP/MAPOBJ{n}.HAR" for n in ("09", 10, 11, 12, 14, 15, 26)),
    # The first battle, with Eva-01, Sachiel and the city at night, and Kaworu's in Terminal Dogma.
    "battle": ("BTLDEMO/EVA01A.HAR", "BTLDEMO/SACHIEL.HAR", "BTLDEMO/NIGHTN.HAR", "BTLDEMO/TABRIS.HAR"),
    # The attack scenes. Eva-01 has several files for its states, S is with the launch bay, and ETC has all Evas.
    "evas": tuple(
        f"BTLDEMO/{name}.HAR"
        for name in "EVA00 EVA00S EVA01 EVA01S EVA01B EVA01C EVA01F EVA01FS EVA02 EVA02S EVA02B".split()
        + "EVA03 EVA03S EVA04 EVA04S EVA E_DOLL1F RYOUSAN JA2 ETC".split()
    ),
    "angels": tuple(
        f"BTLDEMO/{name}.HAR"
        for name in "SHAMSHEL RAMIEL ISRAFEL ISRAFELA ISRAFELB MATRIEL BARDIEL ZERUEL ARMISAEL TABRISA ANGEL".split()
    ),
    "city": tuple(
        f"BTLDEMO/{name}.HAR"
        for name in "DAY DAYG DAYN DAYS EVENING EVENINGG EVENINGN EVENINGS NIGHT NIGHTG NIGHTS SORA P_SNIP".split()
        + "MAP BMAP LAUNCH CATAPULT SETUP_01 SETUP_02 DOME".split()
    ),
    "effects": tuple(
        f"BTLDEMO/{name}.HAR" for name in "WEAPON BDEMO EFFECT CROSS SLASER SWAVE NOISE FREEDEMO".split()
    ),
    # The green map of a battle: the city, the Geofront, the main shaft, its explosions and the simulation.
    "map": tuple(f"BTL/{name}.HAR" for name in "NEWTOKYO GEOFRONT AROUND B_SHAFT EXPLO SIMULA".split()),
    # Another set of Misato's living room: the television lighting up, the stereo and the back of a set.
    "living": ("GAME/GMKOBJ1.HAR",),
}
# These were drawn and approved before `steady`. They stay as they are.
ONE_PASS = {"apartment", "school"}

# Everything below is named by the first six digits of its reference.
# Pictures of one plain color, which cannot look better, and static, whose squares are meant to be seen.
LEAVE = set("691376 14d25c 3deffd 2d58b6 72d4f3 54bbb3 25f716 a645d6 19b25f e7d2ac e53438 26461b".split())
LEAVE |= set("3bdab5 869044 b8c294 5341e6 6ea619 bd1e78 095acb".split())
# Two marks on the battle map that battle_hud.py draws.
LEAVE |= {"c5e076", "91d199"}
# Bands that repeat sideways only: two A.T. Fields and the teeth of a saw.
BANDS = {"b34163", "db895b", "f3fde3"}
# Pictures that repeat across a floor or wall, so the models must see past the edge.
TILES = set("0ea7d5 f1eaf0 3775e0 1fe394 539ff5 3e606e bb81f9 f329c1 334ea4 89d64c e55150 4863e1 8cf94d".split())
TILES |= set("fa226d 9ee754 8fa779 fdf763 7060ae 06f823".split())
TILES |= set("d2e1eb a8a75d 3abae4 4fa1c7 0dcdd4 914665 1ba0db 4a908a 635b59 f8d810 1badd0 9246ee f7950d 668442".split())
# The battlefield's roads, grass, woods, hills and night sky.
TILES |= set("7ca5de 5f73be e0e70c d8217d e37d56 8f0411 329980 4c5ce0 9e411a 536294 770afe 731884 8b2355".split())
TILES |= set("e04d6c 287381 26520b aeac30 aaf349 1f86b7 150563 de3801".split())
# Skies, woods, an Angel's skin, a beam and the rays, waves and fire of the effects.
TILES |= set("8dccf6 be691d f20873 d32693 6968e7 28bc66 87f88d d3b6e5 5cd63b 010809".split())
TILES |= set("83cd1c 942543 c2670d 3174e4 7ff2dd dc1226 ba3260 77df9a 7184db 81fc48".split())
# Of those, the ones that are nothing but speckle: {name: (blur, strength)} of the finer speckle.
SPECKLE = {
    "3775e0": (0.75, 1.0),
    "0ea7d5": (0.75, 1.0),
    "f1eaf0": (0.9, 0.7),
    "bb81f9": (0.8, 0.7),
    "f329c1": (0.8, 0.7),
    "539ff5": (0.8, 0.7),
    "3e606e": (0.8, 0.7),
    "1fe394": (0.8, 0.25),
    "89d64c": (0.8, 0.7),
    "4863e1": (0.8, 0.7),
    "9ee754": (0.8, 0.7),
    "7060ae": (0.8, 0.7),
    "0dcdd4": (0.8, 0.7),
    "914665": (0.8, 0.7),
    "a2309a": (0.8, 0.7),
    "4818fb": (0.8, 0.7),
    "e4edd0": (0.8, 0.7),
    # Grass.
    "e0e70c": (0.8, 0.7),
    "e04d6c": (0.8, 0.7),
}
# Paper doors and plaster beside other things.
PAPER = set("565347 765543 1cfce9 dc36ca b584ba 2b0e89 0baea9 0e6325 add293 e12084 b8d3f9 4c5345".split())
PAPER |= set("8cf94d 859a03 1a089a e55150 e4748c 8fa779 fa226d bfe4b3".split())
# The store's floor and the street outside have the same speckle, but are darker than any paper.
DARK = {"fa226d": 90, "bfe4b3": 80}
# Computer screens and paving stones are made of plain blocks. The models outline or blur them.
SCREENS = set("b04b85 d275a0 2e2fa2 8b3ffc 06135b 413aa3 f043bc 56ecf2 0648f7 757e8f 00bb53 fdf763".split())
# NERV has another screen and a wire mesh of plain blocks.
SCREENS |= {"198f71", "2d5a31", "761d40", "d4ca1e"}
# A gray square with a white frame
SCREENS |= {"61a830"}
# The television's frame must not move while its picture changes. This box is the picture.
TELEVISION = set("00fcd6 941011 74742a a480cd 17c3a0 166386 7963a2".split())
TELEVISION |= set("d60398 7ccd4f 27cc3d 14dcad e2c1a3 cfefab d21e9b a85e7d 781ff7".split())
PICTURE = 12, 8, 118, 50
# Small print that `soft` runs together.
PRINT = set("01d8f3 dd1167 556a7b 8a9516".split())
# The store's packets, magazines and price labels have rows of dots for words.
PRINT |= set("4fdda8 566940 77fa33 ae5bf6 122038 333ea6 52fd51 81161d 97d345 ab9a33 b85fc3 83fe93 f92551".split())
# The crossed threads in the metal of the cage, the glow of the lamps on the drink machines, the command
# room's relief map and the specks on Rei's wall.
PRINT |= set("9246ee a25849 53a93c 240b21 d31ca8 0926a7 b042f1 5a2d8d 1b2286 d927a7 4c746d".split())
PRINT |= set("540382 d93322 de79a6 485a13 73ca47".split())
# The light on the rims of the holes in Sachiel's mask and ribs.
PRINT |= {"3408ac", "04624b", "d32693"}
# The rays of the effects
PRINT |= set("83cd1c 563db1 44cd60 13d3ba cdd648 bbdbe1 d57c32 31b067 dd0313".split())
PRINT |= set("651bde 3b0252 96f335 66c12f 299835 d8f7bc e99f9c 16b9bb".split())
BOOKSHELF = "9e48bd"
# Windows and a desk seen from afar: straight bars around clear panes.
FRAMES = set("94d5b8 1a089a e0d4b2 223390 4fdda8".split())
# A railing and the strings of a guitar.
FRAMES |= {"9637d8", "8b33de"}
# Fire, smoke, drops, sparks and A.T. Fields fade out, and the models give them the hard edge of cut paper.
# So the fade is the disc's. Everything else with holes is there or not, pixel by pixel.
SMOKE = set("aeb25b de9d26 714fed af8d5b 4cb2f3 f482a8 d427bb f3fde3 5c0fa0".split())
# Glows are the disc's, enlarged evenly: A.T. Fields, a drop, sparks, a shockwave, the bands of light on Ramiel
# and the green of Matriel. The models lose the streaks of the fields and make firm shapes of the rest.
GLOWS = set("b34163 db895b 06f823 26fd8a c5ba3b 26e2ec f99e2e d6e0e7 c2d38c".split())
# So are shadows, the light of televisions, a lamp, skies and other even shades.
GLOWS |= set("1b9a46 33829b f2421a d31a4c c67f33 65525f 531127 2824af 3675dd 467798 20a8db 5661b4".split())
GLOWS |= {"96b48d", "a44874", "ff06a1"}
# And two cans with words of a few pixels, which the models garble, the grain of chopsticks, and a pen 12 pixels
# wide that the models give stripes.
GLOWS |= {"67afc5", "45c940", "fad088", "eeb841"}
# Holes, rivets and dots that `soft` joins or fades, and the broken ring around NERV's leaf.
CLOSE = {
    "50771f": [(31, 111, 42, 122), (12, 104, 25, 123)],
    "1ff8e2": [(0, 0, 64, 64)],
    "3abae4": [(0, 0, 64, 64)],
    "6d097e": [(40, 16, 50, 26), (24, 50, 50, 60)],
    "3673df": [(159, 44, 179, 104), (178, 44, 185, 50)],
    # Eva-01: the holes in its chest, the joints at its neck, its mouth guard and the trim of its spine.
    "766e4b": [(0, 0, 64, 64)],
    "6a7ffe": [(102, 21, 123, 39), (102, 56, 123, 74)],
    "34bb5e": [(0, 0, 128, 35)],
    "08bcc6": [(0, 65, 128, 98), (0, 100, 29, 128)],
    "12dd7d": [(0, 0, 128, 35)],
}
CLOSE |= {
    "9457a1": [(20, 26, 49, 42)],
    "33bcc4": [(0, 0, 64, 64)],
    "8d7e1c": [(66, 60, 128, 140)],
    "40f5f6": [(70, 74, 152, 142)],
    # Print on the weapons
    "83dc91": [(88, 0, 118, 14), (80, 68, 136, 81)],
    "76dd73": [(18, 0, 44, 8)],
    "a39fb6": [(4, 0, 38, 8)],
    "df64ef": [(193, 8, 208, 16), (193, 25, 208, 32)],
    "b6878e": [(119, 94, 128, 106)],
    # NERV JAPAN, EVA 01 and PROJECT EVA on Eva-01's F-type armor
    "a75763": [(142, 10, 196, 52), (26, 128, 66, 204), (156, 128, 196, 204)],
}
NERV_JAPAN = [(48, 58, 106, 68), (92, 86, 126, 112), (126, 80, 152, 102), (0, 115, 64, 152)]
CLOSE |= dict.fromkeys(["31cce3", "997788"], NERV_JAPAN)
CLOSE |= dict.fromkeys(["d0c62e", "990684"], [(46, 140, 76, 190), (180, 140, 210, 190)])
# The neck and spine of the other Evas are the same drawings in other colors.
CLOSE |= dict.fromkeys("81b2c0 b930c5 e01728 908be1 13a02b".split(), CLOSE["6a7ffe"])
CLOSE |= dict.fromkeys("f2b43d 65c2a0 4b8e8a e0c291 0e9729".split(), CLOSE["08bcc6"])
# Lettering that lies on its side: (box, degrees that turn it upright, model). The models know letters upright.
TURNED = {
    "b8dc92": [((0, 150, 80, 205), 270, "soft")],
    "86abd3": [((1, 6, 24, 56), 90, "soft")],
    "b46d62": [((163, 4, 180, 51), 90, "soft")],
    "50771f": [((46, 88, 58, 122), 270, "close")],
    "4fdda8": [((0, 50, 25, 184), 90, "soft")],
}
# Boxes that stay the disc's, enlarged evenly. The title and the subjects of the school's timetable
# are too dense for the models and for tracing. The models bend the metal beside the toilet signs,
# and a laptop's keys, a desk's hook and a bag's handle, which are a pixel or two wide. In the store,
# they bend the bars around the price board, grain a white line on the road and make "Curry" "Qurry".
# In NERV and at Rei's, papers, cans, flyers and the names on the MAGI have print of a pixel or two that
# turns to scribble, and pipes, strips and rows of slots go thin or crooked.
TIMETABLE = [(x, y, x + 9, y + 8) for x in range(19, 79, 10) for y in (153, 162, 171, 180, 189)]
PLAIN = {
    # The vents of a television
    "6dbd39": [(8, 1, 120, 42)],
    "b8dc92": [(0, 150, 9, 205)] + [box for box in TIMETABLE if box[:2] != (69, 162)],
    "86abd3": [(24, 0, 35, 50), (65, 0, 88, 50), (118, 0, 128, 50)],
    "5fdbd3": [(1, 39, 60, 61)],
    "b43cc9": [(31, 43, 40, 54)],
    "d65d21": [(31, 43, 40, 54)],
    "d4d1d7": [(18, 38, 33, 67)],
    "76f5b7": [(0, 114, 52, 121), (0, 190, 52, 196)],
    "4fdda8": [(25, 50, 106, 68), (25, 117, 106, 148)],
    "bfe4b3": [(0, 118, 64, 128)],
    "1eea14": [(21, 89, 65, 106), (1, 98, 20, 106)],
    # All but the chemical formulas.
    "bc15fc": [(78, 51, 140, 60), (78, 76, 140, 137), (140, 51, 256, 137), (192, 137, 256, 200), (140, 152, 191, 198)],
    "cf153a": [(0, 0, 128, 84)],
    "57c7ab": [(0, 0, 128, 128)],
    "247769": [(0, 0, 64, 64)],
    # All but the pictures.
    "034560": [(50, 8, 62, 40), (50, 44, 72, 80), (88, 3, 128, 80), (0, 76, 46, 103), (46, 76, 128, 128)],
    "e72575": [(40, 15, 64, 41)],
    "cacfa1": [(0, 45, 128, 63)],
    "a2938a": [(39, 115, 128, 128)],
    "ab6fc4": [(39, 115, 128, 128)],
    "1f3799": [(2, 3, 8, 10), (54, 0, 60, 44), (9, 12, 28, 44)],
    "910256": [(0, 0, 64, 7), (0, 55, 64, 64)],
    "bbf4fd": [(0, 11, 43, 41)],
    "14b60b": [(0, 13, 128, 29)],
    "122038": [(49, 97, 64, 112), (32, 98, 47, 111), (0, 64, 15, 97), (33, 64, 64, 97)],
}


def catalog(folder, place):
    """{reference: name in the archive} of the rooms and props, without the people."""
    people = models.catalog(folder)
    found = {}
    for row in load_catalog(folder):
        key = row.get("rgba")
        if key and row["archive"] in PLACES[place] and key not in people and key[:6] not in LEAVE:
            found.setdefault(key, f"{row['archive']}:{row['member']}")
    return found


def shared(folder, place):
    """References that an earlier place has too. They are drawn there, and stay as they were approved."""
    earlier = list(PLACES)[: list(PLACES).index(place)]
    return {key for other in earlier for key in catalog(folder, other)}


def file_of(folder, key):
    return folder / "rooms" / f"{key[:8]}.png"


def around(name, image):
    """A repeating picture with what lies beside it."""
    sides = (MARGIN,) * 2
    wide = np.pad(np.asarray(image), ((0, 0), sides, (0, 0)), mode="wrap")
    return Image.fromarray(np.pad(wide, (sides, (0, 0), (0, 0)), mode="edge" if name in BANDS else "wrap"))


def inside(art):
    """The enlarged picture without what lies beside it."""
    edge = MARGIN * SCALE
    return art.crop((edge, edge, art.width - edge, art.height - edge))


def evenly(name, image):
    """The disc's paint and fade, enlarged without the models."""
    source = pixels(opaque(image))
    source[..., 3] = pixels(image)[..., 3]
    if name in TILES | BANDS:
        return inside(picture(enlarge(pixels(around(name, picture(source))))))
    return picture(enlarge(source))


def noise(key, shape, blur):
    """Speckle that repeats, changes nothing at the disc's size and is the same on every run."""
    fine = np.random.default_rng(int(key[:6], 16)).standard_normal(shape)
    fine = gaussian_filter(fine, blur, mode="wrap")
    fine -= shrink(fine[..., None])[..., 0].repeat(SCALE, 0).repeat(SCALE, 1)
    return (fine / fine.std()).clip(-2.5, 2.5)


def speckled(key, image):
    """The disc's paint enlarged evenly, with finer speckle of the same color and strength."""
    blur, strength = SPECKLE[key[:6]]
    source = pixels(image)
    pad = 8
    wide = np.pad(source[..., :3], ((pad, pad), (pad, pad), (0, 0)), mode="wrap")
    art = enlarge(wide)[pad * SCALE : -pad * SCALE, pad * SCALE : -pad * SCALE]
    rest = source[..., :3] - gaussian_filter(source[..., :3], (1.5, 1.5, 0), mode="wrap")
    size, axes = np.linalg.eigh(np.cov(rest.reshape(-1, 3).T))
    color = axes[:, -1] * np.sqrt(size[-1]) * np.sign(axes[:, -1].sum())
    art += noise(key, art.shape[:2], blur)[..., None] * color * strength
    return picture(np.dstack([art, np.full(art.shape[:2], 255.0)]))


def papered(key, image, soft, art):
    """Put the speckle of paper and plaster back between the edges that `soft` drew. `close` turns
    it into little worms, so that is used only beside the paper."""
    source, soft, art = pixels(image)[..., :3], pixels(soft), pixels(art)
    flat = np.dstack([median_filter(source[..., c], 5) for c in range(3)])
    red, blue = flat[..., 0], flat[..., 2]
    stripe = (blue > red + 30) & (blue > 100) & (blue < 175)
    paper = ((flat.min(2) > DARK.get(key[:6], 135)) | stripe) & (np.abs(source - flat).max(2) < 14)
    # Two pixels away from everything else.
    paper = distance_transform_edt(np.pad(paper, 3, mode="edge"))[3:-3, 3:-3] > 2
    if not paper.any():
        return picture(art)
    rest = (source - shrink(soft)[..., :3]).clip(-14, 14) * paper[..., None]
    grain = noise(key, soft.shape[:2], 0.9) * (source - flat)[paper].std() * 0.6
    where = enlarge(paper.astype(float), 1)[..., None]
    soft[..., :3] += enlarge(rest) + grain[..., None] * where
    return picture(art * (1 - where) + soft * where)


def television(image, art):
    """The disc's straight frame in every state, around the model's picture."""
    frame = image.resize(art.size, Image.Resampling.NEAREST)
    box = tuple(v * SCALE for v in PICTURE)
    frame.paste(art.crop(box), box[:2])
    return frame


def doll(image, art):
    """The small doll on Shinji's shelf. Its face is two dots and a mouth, one pixel each."""
    source, art = pixels(image), pixels(art)
    x0, y0, x1, y1 = 85, 36, 91, 41
    skin = np.mean([source[38, 87:89, :3].mean(0), source[38, 86, :3], source[38, 90, :3]], 0)
    chin = source[40, 86:91, :3].mean(0)
    rows = ((np.arange(y0 * SCALE, y1 * SCALE) / SCALE - y0) / 4.5).clip(0, 1)[:, None, None]
    art[y0 * SCALE : y1 * SCALE, x0 * SCALE : x1 * SCALE, :3] = skin * (1 - rows) + chin * rows
    art = picture(art)
    left, top, size, unit = 80, 30, 16, 64
    head = art.crop([v * SCALE for v in (left, top, left + size, top + size)])
    head = head.resize((size * unit, size * unit), Image.Resampling.BICUBIC)
    draw = ImageDraw.Draw(head)
    for eye in (86, 89.5):
        x = (eye - left) * unit
        draw.rounded_rectangle((x + 4, 7 * unit, x + unit - 4, 8 * unit), 18, fill=(12, 10, 10, 255))
    draw.rounded_rectangle((7 * unit, 9 * unit + 8, 9 * unit, 10 * unit - 8), 16, fill=(12, 10, 10, 255))
    art.paste(head.resize((size * SCALE, size * SCALE), Image.Resampling.LANCZOS), (left * SCALE, top * SCALE))
    return art


def framed(image, art):
    """Straight bars. Beside a clear pane the models see invented colors, and bend the corners."""
    alpha = pixels(image)[..., 3]
    near = distance_transform_edt(np.pad(alpha > 0, 3, constant_values=True))[3:-3, 3:-3] <= 3
    where = enlarge(near.astype(float), 1).clip(0, 1)[..., None]
    done = pixels(art) * (1 - where) + enlarge(pixels(opaque(image)), 1) * where
    done[..., 3] = alpha.repeat(SCALE, 0).repeat(SCALE, 1)
    return picture(done)


def patched(art, other, boxes):
    """`other` in these boxes, with a soft edge."""
    if not boxes:
        return art
    where = np.zeros((art.height // SCALE, art.width // SCALE))
    for x0, y0, x1, y1 in boxes:
        where[y0:y1, x0:x1] = 1
    where = enlarge(where, 1).clip(0, 1)[..., None]
    return picture(pixels(art) * (1 - where) + pixels(other) * where)


def opaque(image):
    """Clear pixels take the nearest color, or the models would give leaves a dark rim."""
    a = np.asarray(image.convert("RGBA")).copy()
    y, x = distance_transform_edt(a[..., 3] == 0, return_distances=False, return_indices=True)
    a[..., :3] = a[y, x, :3]
    a[..., 3] = 255
    return Image.fromarray(a, "RGBA")


def cut(art, alpha):
    """Firm edges: the game shows a pixel of these pictures or it does not."""
    art = pixels(art)
    art[..., 3] = (pixels(alpha)[..., 3] - 128) * 3 + 128
    return picture(art)


def translations():
    """{member: its patches} of the English signs."""
    spec = json.loads((REPO / "mods/translation-en/textures/ui.json").read_text())
    return {member: sheet["patches"] for sheet in spec["textures"] for member in sheet["members"]}


def signs(folder, place, known):
    """{English reference: (Japanese reference, patches)}. Their letters are drawn, not enlarged."""
    patches, japanese, found = translations(), {}, {}
    rows = [r for r in load_catalog(folder) if r.get("rgba") in known and r["archive"] in PLACES[place]]
    for row in rows:
        if row["lang"] != "en":
            japanese[f"{row['archive']}:{row['member']}"] = row["rgba"]
    for row in rows:
        member = f"{row['archive']}:{row['member']}"
        if row["lang"] == "en" and member in patches:
            found[row["rgba"]] = japanese[member], patches[member]
    return found


def render(folder, tools, place, names=()):
    known = catalog(folder, place)
    if any(not any(k.startswith(n) for k in known) for n in names):
        raise ValueError("unknown picture")
    keys = [k for k in known if not names or k.startswith(tuple(names))]
    others = shared(folder, place)
    keys = [k for k in keys if k not in others]
    (folder / "rooms").mkdir(exist_ok=True)
    for key in keys:
        if key[:6] in GLOWS:
            evenly(key[:6], original(folder, key).convert("RGBA")).save(file_of(folder, key), compress_level=1)
    keys = [k for k in keys if k[:6] not in GLOWS]
    if not keys:
        return
    written = signs(folder, place, known)
    disc, small, clear = {}, {}, {}
    for key in keys:
        disc[key] = image = original(folder, key).convert("RGBA")
        if key in written:
            # The sign without its words goes through the models. The words are drawn on it.
            base, patches = written[key]
            image = panels.english(original(folder, base), patches).convert("RGBA")
        if image.getextrema()[3][0] < 255:
            clear[key], image = image, opaque(image)
        if key[:6] in TILES | BANDS:
            image = around(key[:6], image)
        small[key] = image
    for key in keys:
        for i, (box, turn, _) in enumerate(TURNED.get(key[:6], ())):
            small[f"{key}-{i}"] = disc[key].crop(box).rotate(turn, expand=True)
    draw = upscale if place in ONE_PASS else steady
    cuts = draw(clear, tools, ["soft"]) if clear else {}
    drawn = draw(small, tools, ["soft", "close"])
    for key in keys:
        art = drawn[key]
        name, image, source = key[:6], small[key], disc[key]
        done = mix(image, art["soft"], art["close"])
        if name in PRINT:
            done = Image.blend(art["soft"], art["close"], 0.5)
        soft, close = art["soft"], art["close"]
        if name in TILES | BANDS:
            done, soft, close = (inside(i) for i in (done, soft, close))
        if name in SPECKLE:
            done = speckled(key, source)
        elif name in PAPER:
            done = papered(key, source, soft, done)
        elif name in SCREENS:
            done = source.resize(done.size, Image.Resampling.NEAREST)
        elif name in TELEVISION:
            done = television(source, done)
        elif name == BOOKSHELF:
            done = doll(source, done)
        done = patched(done, close, CLOSE.get(name, ()))
        for i, (box, turn, model) in enumerate(TURNED.get(name, ())):
            done.paste(drawn[f"{key}-{i}"][model].rotate(-turn, expand=True), tuple(v * SCALE for v in box[:2]))
        done = patched(done, picture(enlarge(pixels(source))), PLAIN.get(name, ()))
        if key in written:
            for patch in written[key][1]:
                data, size = panels.words(patch, SCALE)
                done.alpha_composite(Image.frombytes("RGBA", size, data), tuple(v * SCALE for v in patch["rect"][:2]))
        if name in FRAMES:
            done = framed(source, done)
        elif name in SMOKE:
            fade = picture(enlarge(pixels(around(name, source) if name in BANDS else source)))
            done.putalpha((inside(fade) if name in BANDS else fade).getchannel("A"))
        elif key in cuts:
            done = cut(done, cuts[key]["soft"])
        if name in prints.PRINTS:
            done = prints.drawn(name, source, done)
        done.save(file_of(folder, key), compress_level=1)


def finished(folder):
    """(reference, file) pairs for a pack: rendered rooms and the people who are seen in them."""
    pairs = {}
    people = dict(models.finished(folder))
    for place, archives in PLACES.items():
        for key in catalog(folder, place):
            if file_of(folder, key).exists():
                pairs[key] = file_of(folder, key)
        for row in load_catalog(folder):
            key = row.get("rgba")
            if row["archive"] in archives and key in people and key[:6] not in LEAVE:
                pairs[key] = people[key]
    return list(pairs.items())


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--folder", type=Path, default=Path("build/native/hd"))
    parser.add_argument("--tools", type=Path, help="folder with the upscalers (default: FOLDER/upscalers)")
    parser.add_argument("place", choices=PLACES)
    parser.add_argument("names", nargs="*", help="only these, by the start of their reference")
    a = parser.parse_args()
    render(a.folder, a.tools or a.folder / "upscalers", a.place, a.names)
