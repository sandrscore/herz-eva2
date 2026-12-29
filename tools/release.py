#!/usr/bin/env python3
"""Build the portable releases into build/release: a .tar.gz for Linux and a .zip for Windows, one folder in each.

The Linux program is built in a container (native/release/Containerfile) so it runs on older systems too. The Windows one
needs MINGW_CC, SDL3_DIR and MINIZ_DIR, as for desktop_game.py. The unstripped programs stay in build/release/PLATFORM."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/release"
FILES = ROOT / "native/release"
FONTS = ROOT / "tools/translation/fonts"
VERSION = (FILES / "VERSION").read_text().strip()
IMAGE = "localhost/herz-release"


def run(log, *command):
    with open(log, "a") as out:
        if subprocess.run([str(c) for c in command], stdout=out, stderr=subprocess.STDOUT, cwd=ROOT).returncode:
            raise SystemExit(f"{command[0]} failed, see {log}")


def linux(log, folder):
    run(log, "podman", "build", "-t", IMAGE, FILES)
    inside = ("python3 tools/desktop_game.py --cc gcc --out build/release/linux && cd build/release && mkdir -p HERZ-linux/lib HERZ-linux/licenses"
              " && strip --strip-debug -o HERZ-linux/herz linux/herz && patchelf --set-rpath '$ORIGIN/lib' HERZ-linux/herz"
              " && strip --strip-unneeded -o HERZ-linux/lib/libSDL3.so.0 /usr/lib/x86_64-linux-gnu/libSDL3.so.0"
              " && cp /usr/share/licenses/SDL3/LICENSE.txt HERZ-linux/licenses/SDL3.txt")
    run(log, "podman", "run", "--rm", "--userns=keep-id", "-v", f"{ROOT}:/src", "-w", "/src", IMAGE, "sh", "-c", inside)
    shutil.copy(ROOT / "native/desktop/icon/herz.png", folder)


def windows(log, folder):
    if not all(os.getenv(name) for name in ("MINGW_CC", "SDL3_DIR", "MINIZ_DIR")):
        raise SystemExit("set MINGW_CC, SDL3_DIR and MINIZ_DIR")
    cc, sdl, miniz = (Path(os.environ[name]).resolve() for name in ("MINGW_CC", "SDL3_DIR", "MINIZ_DIR"))
    run(log, sys.executable, "tools/desktop_game.py", "--windows", "--out", OUT / "windows")
    run(log, cc.with_name("llvm-strip"), "--strip-all", "-o", folder / "herz.exe", OUT / "windows/herz.exe")
    shutil.copy(OUT / "windows/SDL3.dll", folder)
    for name, text in (("SDL3", sdl.parent / "LICENSE.txt"), ("miniz", miniz / "LICENSE"), ("llvm-mingw", cc.parents[1] / "LICENSE.TXT")):
        shutil.copy(text, folder / f"licenses/{name}.txt")


# platform: how to build it, its archive, and the words that differ in README.txt
PLATFORMS = {
    "linux": (linux, "tar.gz", {"@PROGRAM@": "herz", "@USER@": "~/.local/share/herz", "@SYSTEM@": """
  Needs a 64-bit PC with glibc 2.35 or newer (Debian 12, Ubuntu 22.04, Fedora 36
  and later).
"""}),
    "windows": (windows, "zip", {"@PROGRAM@": "herz.exe", "@USER@": "%APPDATA%\\herz", "@SYSTEM@": """
  Needs 64-bit Windows 10 or 11. The program is not signed, so Windows may ask
  before the first start: choose "More info", then "Run anyway".
"""}),
}


def pack(folder, archive):
    """Same files, same archive: sorted names, one date and plain rights."""
    names = sorted(p for p in folder.rglob("*") if p.is_file())
    if archive.suffix == ".zip":
        with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
            for p in names:
                info = zipfile.ZipInfo(f"HERZ/{p.relative_to(folder).as_posix()}", (2000, 1, 1, 0, 0, 0))
                info.compress_type, info.external_attr = zipfile.ZIP_DEFLATED, 0o644 << 16
                z.writestr(info, p.read_bytes())
        return
    with open(archive, "wb") as raw, gzip.GzipFile("", "wb", 9, raw, 0) as gz, tarfile.open(fileobj=gz, mode="w") as t:
        for p in names:
            info = tarfile.TarInfo(f"HERZ/{p.relative_to(folder).as_posix()}")
            info.size, info.mode, info.mtime = p.stat().st_size, 0o755 if p.name == "herz" else 0o644, 946684800
            with open(p, "rb") as f:
                t.addfile(info, f)


def release(platform):
    build, kind, words = PLATFORMS[platform]
    folder, log = OUT / f"HERZ-{platform}", OUT / f"{platform}.log"
    shutil.rmtree(folder, ignore_errors=True)
    (folder / "licenses").mkdir(parents=True)
    log.unlink(missing_ok=True)
    build(log, folder)
    newline = "\r\n" if platform == "windows" else "\n"
    text = (FILES / "README.txt").read_text()
    for a, b in words.items():
        text = text.replace(a, b)
    (folder / "README.txt").write_text(text, newline=newline)
    (folder / "portable.txt").write_text((FILES / "portable.txt").read_text(), newline=newline)
    shutil.copy(FILES / "fonts.txt", folder / "licenses/fonts.txt")
    shutil.copy(FILES / "fdlibm.txt", folder / "licenses/fdlibm.txt")
    archive = OUT / f"HERZ-{VERSION}-{platform}-x86_64.{kind}"
    pack(folder, archive)
    return f"{hashlib.sha256(archive.read_bytes()).hexdigest()}  {archive.name}  {archive.stat().st_size / 1e6:.1f} MB"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platforms", nargs="*", metavar="PLATFORM", help=f"{' or '.join(PLATFORMS)}; all if none is named")
    args = parser.parse_args()
    if unknown := set(args.platforms) - set(PLATFORMS):
        parser.error(f"unknown platform: {', '.join(unknown)}")
    OUT.mkdir(parents=True, exist_ok=True)
    with ThreadPoolExecutor() as pool:
        for line in pool.map(release, args.platforms or PLATFORMS):
            print(line)


if __name__ == "__main__":
    main()
