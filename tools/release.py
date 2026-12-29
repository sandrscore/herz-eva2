#!/usr/bin/env python3
"""Build the downloads into build/release: for Linux a portable .tar.gz and an AppImage, for Windows a portable .zip and an installer.

Both are built in a container (native/release/Containerfile), so the Linux program runs on older systems and the result does
not depend on this PC. Needs podman. The unstripped programs stay in build/release/PLATFORM."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import gzip
import hashlib
from pathlib import Path
import shutil
import subprocess
import tarfile
import urllib.request
import zipfile

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/release"
FILES = ROOT / "native/release"
VERSION = (FILES / "VERSION").read_text().strip()
IMAGE = "localhost/herz-release"
TOOLS = ROOT / "build/toolchain"
TOOLCHAIN = {       # address and SHA-256
    "llvm-mingw-20261006-ucrt-ubuntu-22.04-x86_64": (
        "https://github.com/mstorsjo/llvm-mingw/releases/download/20261006/llvm-mingw-20261006-ucrt-ubuntu-22.04-x86_64.tar.xz",
        "5f9c6ed95b2d4bdb2869a488c5fd5857fbdabcf288a0aa3eb1da43f6a08d8ab4"),
    "SDL3-3.4.18": (
        "https://github.com/libsdl-org/SDL/releases/download/release-3.4.18/SDL3-devel-3.4.18-mingw.tar.gz",
        "049b9dd711e3fb3f8d84feb998dfec54a75e17cf539c4a80ff4d058d839771cf"),
    "miniz-3.0.2": (
        "https://github.com/richgel999/miniz/archive/refs/tags/3.0.2.tar.gz",
        "c4b4c25a4eb81883448ff8924e6dba95c800094a198dc9ce66a292ac2ef8e018"),
    "appimage-runtime-20251108": (
        "https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64",
        "2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d"),
}


def run(log, *command):
    with open(log, "a") as out:
        if subprocess.run([str(c) for c in command], stdout=out, stderr=subprocess.STDOUT, cwd=ROOT).returncode:
            raise SystemExit(f"{command[0]} failed, see {log}")


def inside(log, *command, env=()):
    run(log, "podman", "run", "--rm", "--userns=keep-id", "-v", f"{ROOT}:/src", "-w", "/src", *(f"--env={e}" for e in env), IMAGE, *command)


def fetch(name):
    """The folder of a tool, or its only file, downloaded and unpacked the first time."""
    folder, (address, digest) = TOOLS / name, TOOLCHAIN[name]
    if not folder.exists():
        TOOLS.mkdir(parents=True, exist_ok=True)
        archive = TOOLS / address.rsplit("/", 1)[1]
        with urllib.request.urlopen(address) as source, open(archive, "wb") as out:
            shutil.copyfileobj(source, out)
        with open(archive, "rb") as f:
            if hashlib.file_digest(f, "sha256").hexdigest() != digest:
                raise SystemExit(f"{archive} is not the expected file")
        if ".tar." not in address:
            return archive.rename(folder)
        part = TOOLS / f"{name}.part"
        shutil.rmtree(part, ignore_errors=True)
        with tarfile.open(archive) as t:
            t.extractall(part, filter="data")
        (part / name).rename(folder)
        part.rmdir()
        archive.unlink()
    return folder


def linux(log, folder):
    out = f"build/release/{folder.name}"
    inside(log, "python3", "tools/desktop_game.py", "--cc", "gcc", "--out", "build/release/linux")
    inside(log, "sh", "-c", f"mkdir {out}/lib && strip --strip-debug -o {out}/herz build/release/linux/herz && patchelf --set-rpath '$ORIGIN/lib' {out}/herz"
           f" && strip --strip-unneeded -o {out}/lib/libSDL3.so.0 /usr/lib/x86_64-linux-gnu/libSDL3.so.0"
           f" && cp /usr/share/licenses/SDL3/LICENSE.txt {out}/licenses/SDL3.txt")
    shutil.copy(ROOT / "native/desktop/icon/herz.png", folder)


def windows(log, folder):
    with ThreadPoolExecutor() as pool:
        mingw, sdl, miniz = pool.map(fetch, [name for name in TOOLCHAIN if name.startswith(("llvm", "SDL3", "miniz"))])
    (miniz / "miniz_export.h").write_text("#define MINIZ_EXPORT\n")       # its own build makes this file
    there = "/src/build/toolchain"
    inside(log, "python3", "tools/desktop_game.py", "--windows", "--out", "build/release/windows", env=[
        f"MINGW_CC={there}/{mingw.name}/bin/x86_64-w64-mingw32-clang", f"SDL3_DIR={there}/{sdl.name}/x86_64-w64-mingw32",
        f"MINIZ_DIR={there}/{miniz.name}"])
    inside(log, f"{there}/{mingw.name}/bin/llvm-strip", "--strip-all", "-o", f"build/release/{folder.name}/herz.exe", "build/release/windows/herz.exe")
    shutil.copy(OUT / "windows/SDL3.dll", folder)
    for name, text in (("SDL3", sdl / "LICENSE.txt"), ("miniz", miniz / "LICENSE"), ("llvm-mingw", mingw / "LICENSE.TXT")):
        shutil.copy(text, folder / f"licenses/{name}.txt")


def appimage(log, folder, name):
    """The program with a small loader in one file. It keeps the player's files in the player's own folder."""
    runtime, inside_it = fetch("appimage-runtime-20251108"), OUT / "AppDir"
    shutil.rmtree(inside_it, ignore_errors=True)
    shutil.copytree(folder, inside_it, ignore=shutil.ignore_patterns("portable.txt", "README.txt"))
    shutil.copy(FILES / "herz.desktop", inside_it)
    shutil.copy(FILES / "appimage.txt", inside_it / "licenses/AppImage.txt")
    (inside_it / "AppRun").symlink_to("herz")
    (inside_it / ".DirIcon").symlink_to("herz.png")
    inside(log, "sh", "-c", "cd build/release && desktop-file-validate AppDir/herz.desktop && chmod -R u=rwX,go=rX AppDir && mksquashfs AppDir AppDir.squashfs"
           " -noappend -comp zstd -Xcompression-level 19 -root-owned -no-xattrs -all-time 946684800 -mkfs-time 946684800")
    out, files = OUT / f"{name}.AppImage", OUT / "AppDir.squashfs"
    out.write_bytes(runtime.read_bytes() + files.read_bytes())
    out.chmod(0o755)
    files.unlink()
    return out


def installer(log, folder, name):
    out = f"{name}-setup.exe"
    inside(log, "makensis", "-V2", "-WX", "-INPUTCHARSET", "UTF8", f"-DVERSION={VERSION}", f"-DFILES=/src/build/release/{folder.name}",
           f"-DOUT=/src/build/release/{out}", "native/release/windows.nsi")
    return OUT / out


# platform: how to build it, its archive, the installer or the like, and the words that differ in README.txt
PLATFORMS = {
    "linux": (linux, "tar.gz", appimage, {"@PROGRAM@": "herz", "@USER@": "~/.local/share/herz", "@SYSTEM@": """
  Needs a 64-bit PC with glibc 2.35 or newer (Debian 12, Ubuntu 22.04, Fedora 36
  and later).
"""}),
    "windows": (windows, "zip", installer, {"@PROGRAM@": "herz.exe", "@USER@": "%APPDATA%\\herz", "@SYSTEM@": """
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
    build, kind, install, words = PLATFORMS[platform]
    name = f"HERZ-{VERSION}-{platform}-x86_64"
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
    shutil.copy(ROOT / "LICENSE", folder / "licenses/HERZ.txt")
    shutil.copy(FILES / "fonts.txt", folder / "licenses/fonts.txt")
    shutil.copy(FILES / "fdlibm.txt", folder / "licenses/fdlibm.txt")
    archive = OUT / f"{name}.{kind}"
    pack(folder, archive)
    return "\n".join(f"{hashlib.sha256(p.read_bytes()).hexdigest()}  {p.name}  {p.stat().st_size / 1e6:.1f} MB"
                     for p in (archive, install(log, folder, name)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platforms", nargs="*", metavar="PLATFORM", help=f"{' or '.join(PLATFORMS)}; all if none is named")
    args = parser.parse_args()
    if unknown := set(args.platforms) - set(PLATFORMS):
        parser.error(f"unknown platform: {', '.join(unknown)}")
    OUT.mkdir(parents=True, exist_ok=True)
    (OUT / "container.log").unlink(missing_ok=True)
    run(OUT / "container.log", "podman", "build", "-t", IMAGE, FILES)
    with ThreadPoolExecutor() as pool:
        for line in pool.map(release, args.platforms or PLATFORMS):
            print(line)


if __name__ == "__main__":
    main()
