#!/usr/bin/env python3
"""Releases as GitHub's API lists them, for native/tests/update.c. With --serve FOLDER VERSION it offers the real downloads in a folder."""
import functools
import gzip
import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import io
import json
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import threading
import time
import zipfile

OUT = Path("build/native/test-update").resolve()
NEW = b"a new version"
AT = "https://github.com/sandrscore/herz-eva2/releases/download/v99.0.0"


def release(version, files, base):
    """With the things around it that must not be mistaken for the files."""
    person = {"login": "x", "id": 1, "name": "HERZ-99.0.0-linux-x86_64.AppImage", "size": 5, "tag_name": "v1.2.3"}
    return json.dumps({
        "url": "https://api.github.com/x", "body": 'Fixed "this" \\ and {that} [too]: \u00e9\nnew line', "author": person,
        "assets": [{"url": "y", "id": 7, "name": name, "label": None, "uploader": person, "state": "uploaded", "size": size, "digest": digest,
                    "download_count": 3, "browser_download_url": f"{base}/{name}"} for name, size, digest in files],
        "reactions": {"total_count": 1, "+1": 1}, "tag_name": f"v{version}", "draft": False, "prerelease": False}, indent=1)


def digest_of(data):
    return "sha256:" + hashlib.sha256(data).hexdigest()


@functools.cache             # a zip made a second later is not the same file
def portable(name):
    """A portable version's archive, as tools/release.py packs it, or with something wrong"""
    files = {"HERZ/README.txt": "new", "HERZ/herz": "a new program", "HERZ/lib/libSDL3.so.0": "a new library",
             "HERZ/portable.txt": "new", "HERZ/saves/save": "new", "HERZ/licenses/HERZ.txt": "new", "HERZ/licenses/more/new.txt": "new"}
    if name in ("above", "root", "drive"):
        files[{"above": "HERZ/../outside", "root": "/outside", "drive": "HERZ/C:outside"}[name]] = "bad"
    if name == "no-program":
        del files["HERZ/herz"]
    out = io.BytesIO()
    if name == "zip":
        with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
            for path, text in files.items():
                z.writestr(path, text)
        return out.getvalue()
    with gzip.GzipFile("", "wb", 9, out, 0) as gz, tarfile.open(fileobj=gz, mode="w") as t:
        for path, text in files.items():
            info = tarfile.TarInfo(path)
            info.size, info.mode, info.mtime = len(text), 0o755 if path == "HERZ/herz" else 0o644, 946684800
            t.addfile(info, io.BytesIO(text.encode()))
        if name == "link":
            info = tarfile.TarInfo("HERZ/more")
            info.type, info.linkname = tarfile.SYMTYPE, "/tmp"
            t.addfile(info)
    return out.getvalue()[:-40] if name == "cut" else out.getvalue()


PORTABLE = ("above", "root", "drive", "no-program", "cut", "link", "tar", "zip")


class Tests(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, *args):
        pass

    def send(self, data, status=200, length=None, **headers):
        self.send_response(status)
        self.send_header("Content-Length", str(len(data) if length is None else length))
        for name, value in headers.items():
            self.send_header(name, value)
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        base = f"http://127.0.0.1:{self.server.server_port}"
        name, _, rest = self.path[1:].partition("/")
        file = f"HERZ-{'99.0.0'}-linux-x86_64.AppImage"
        if rest:                                        # a download
            if name == "slow":
                self.send(b"", length=1000)
                try:
                    for _ in range(100):
                        self.wfile.write(b"x" * 10)
                        time.sleep(0.05)
                except OSError:
                    pass
            elif name == "newer":                       # GitHub sends these on to another server
                self.send(b"", 302, Location=f"{base}/stored/file")
            elif name in PORTABLE:
                self.send(portable(name))
            elif name == "stored":
                self.send(NEW)
            elif name == "too-long":
                self.send(NEW + b"!")
            elif name == "too-short":
                self.send(NEW[:-1])
            elif name == "cut-off":
                self.send(NEW[:5], length=len(NEW))
                self.close_connection = True
            elif name == "wrong-digest":
                self.send(b"a bad version")
            else:
                self.send(b"", 404)
            return
        size, digest = (1000, digest_of(b"x" * 1000)) if name == "slow" else (len(NEW), digest_of(NEW))
        files = [("HERZ-99.0.0-windows-x86_64-setup.exe", 5, digest_of(b"other")), (file, size, digest), ("notes.txt", 1, digest_of(b"1"))]
        at = f"{base}/{name}"
        if name in ("newer", "slow", "too-long", "too-short", "cut-off", "wrong-digest", "missing"):
            self.send(release("99.0.0", files, at).encode())
        elif name in PORTABLE:
            data = portable(name)
            self.send(release("99.0.0", [("HERZ-99.0.0-linux-x86_64.tar.gz", len(data), digest_of(data))], at).encode())
        elif name in ("same", "older"):
            version = Path("native/release/VERSION").read_text().strip() if name == "same" else "0.0.1"
            self.send(release(version, [(f"HERZ-{version}-linux-x86_64.AppImage", size, digest)], at).encode())
        elif name == "no-file":
            self.send(release("99.0.0", files[:1], at).encode())
        elif name == "no-digest":
            self.send(release("99.0.0", [(file, size, None)], at).encode())
        elif name == "words":
            self.send(b"<html>Please log in to this network</html>")
        else:
            self.send(b"{}", 404 if name == "nothing" else 500)


def serve(folder, version):
    """For trying a real update: herz --update-server http://127.0.0.1:8123/latest"""
    class Real(Tests):
        def do_GET(self):
            path = Path(folder) / self.path.rsplit("/", 1)[1]
            if self.path == "/latest":
                files = [(p.name, p.stat().st_size, digest_of(p.read_bytes())) for p in Path(folder).glob(f"HERZ-{version}-*")]
                self.send(release(version, files, "http://127.0.0.1:8123/files").encode())
            else:
                self.send(path.read_bytes())
    ThreadingHTTPServer(("127.0.0.1", 8123), Real).serve_forever()


def main():
    if sys.argv[1:2] == ["--serve"]:
        serve(*sys.argv[2:4])
    shutil.rmtree(OUT, ignore_errors=True)
    OUT.mkdir(parents=True)
    (OUT / "sample.json").write_text(release("99.0.0", [("HERZ-99.0.0-linux-x86_64.AppImage", len(NEW), digest_of(NEW))], AT))
    for path, text in {"herz": "old", "lib/libSDL3.so.0": "old", "licenses/HERZ.txt": "old", "portable.txt": "mine", "saves/save": "mine", "mods/x.zip": "mine"}.items():
        (OUT / "HERZ" / path).parent.mkdir(parents=True, exist_ok=True)
        (OUT / "HERZ" / path).write_text(text)
    server = ThreadingHTTPServer(("127.0.0.1", 0), Tests)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    raise SystemExit(subprocess.run([sys.argv[1], f"http://127.0.0.1:{server.server_port}", OUT], stderr=subprocess.DEVNULL if len(sys.argv) < 3 else None).returncode)


if __name__ == "__main__":
    main()
