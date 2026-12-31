#!/usr/bin/env python3
"""A list of mods and their files as GitHub has them, for native/tests/discover.c. With --serve FOLDER it offers a list repository's index.json and
the archives of build/mods for trying the page: herz --mods-server http://127.0.0.1:8124/index.json"""
import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import io
import json
from pathlib import Path
import shutil
import subprocess
import sys
import threading
import time
import zipfile

OUT = Path("build/native/test-discover").resolve()


def archive(name, version, size):
    out = io.BytesIO()
    with zipfile.ZipFile(out, "w") as z:
        z.writestr("mod.json", json.dumps({"format": 1, "id": name, "name": name.title(), "version": version}))
        z.writestr("disc/GAME/X.BIN", bytes(i * i >> 5 & 255 for i in range(size)))
    return out.getvalue()


def entry(name, version, data, base, cuts=(), **more):
    """One of the list, with the archive cut at these places"""
    ends = [*cuts, len(data)]
    files = [{"url": f"{base}/{name}/{a}-{b}", "size": b - a} for a, b in zip([0, *cuts], ends)]
    return {"id": name, "name": name.title(), "version": version, "author": "A \u00e9", "description": f"About {name}. " * 9, "format": 1, "page": "https://example.org",
            "tags": ["x", {"files": [1]}], "size": len(data), "sha256": hashlib.sha256(data).hexdigest(), "files": files, **more}


DATA = {"whole": archive("whole", "1.0.0", 50000), "parts": archive("parts", "2.0.0", 300000), "drops": archive("drops", "1.0.0", 400000),
        "slow": archive("slow", "1.0.0", 200000), "wrong": archive("wrong", "1.0.0", 3000), "short": archive("short", "1.0.0", 3000),
        "gone": archive("gone", "1.0.0", 3000), "stuck": archive("stuck", "1.0.0", 100000), "old": archive("old", "1.10.0", 2000)}


def listed(base):
    good = [entry("whole", "1.0.0", DATA["whole"], base), entry("parts", "2.0.0", DATA["parts"], base, (100000, 250000)), entry("old", "1.10.0", DATA["old"], base),
            *(entry(n, "1.0.0", DATA[n], base) for n in ("drops", "slow", "short", "gone", "stuck")),
            entry("wrong", "1.0.0", DATA["wrong"], base, sha256="0" * 64), entry("newer", "1.0.0", DATA["whole"], base, format=99)]
    one = good[0]
    bad = [{**one, "id": "../outside"}, {**one, "id": "a/b"}, {**one, "id": ".x"}, {**one, "id": "v", "version": "1/0"}, {**one, "id": "s", "size": 5},
           {**one, "id": "n", "files": []}, {**one, "id": "d", "sha256": "12"}, {**one, "id": "z", "files": [{"url": "x", "size": -1}]}, {"id": "only"}, {}, one]
    return json.dumps({"about": {"mods": [7]}, "format": 1, "mods": [*good, *bad], "end": None}, indent=1).encode()


class Tests(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    asked = {}

    def log_message(self, *args):
        pass

    def send(self, data, status=200, length=None, start=None):
        self.send_response(status)
        if start is not None:
            self.send_header("Content-Range", f"bytes {start}-{start + len(data) - 1}/{start + len(data)}")
        self.send_header("Content-Length", str(len(data) if length is None else length))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        base = f"http://127.0.0.1:{self.server.server_port}"
        name, _, part = self.path[1:].partition("/")
        if self.path == "/index.json":
            return self.send(listed(base))
        if self.path == "/words":
            return self.send(b"<html>Please log in to this network</html>")
        if name not in DATA or not part or name == "gone":
            return self.send(b"an error page", 404)
        a, b = map(int, part.split("-"))
        data = DATA[name][a:b]
        wanted, status = self.headers.get("Range"), 200
        times = self.asked[name] = self.asked.get(name, 0) + 1
        if wanted and name != "stuck":
            start = int(wanted.removeprefix("bytes=").rstrip("-"))
            if start >= len(data):
                return self.send(b"an error page", 416)
            data, status = data[start:], 206
        else:
            start = None
        if name == "short":
            return self.send(data[:-1], status, start=start)
        if name == "drops" and times < 5 or name == "stuck" and times == 1:         # the connection is lost
            self.send(data[:90000], status, len(data), start)
            self.close_connection = True
        elif name == "slow":
            self.send(b"", status, len(data), start)
            try:
                for i in range(0, len(data), 4000):
                    self.wfile.write(data[i:i + 4000])
                    time.sleep(0.02)
            except OSError:
                pass
        else:
            self.send(data, status, start=start)


class Real(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"
    folder = files = None

    def do_GET(self):
        name = self.path.rsplit("/", 1)[1]
        start = int(self.headers.get("Range", "bytes=0-").removeprefix("bytes=").rstrip("-"))
        if name == "index.json":
            mods = json.loads((self.folder / name).read_text())
            for mod in mods["mods"]:
                for part in mod["files"]:
                    part["url"] = "http://127.0.0.1:8124/" + part["url"].rsplit("/", 1)[1]
            data = io.BytesIO(json.dumps(mods).encode())
            size = len(data.getvalue())
        else:
            size = (self.files / name).stat().st_size
            data = (self.files / name).open("rb")
            data.seek(start)
        self.send_response(206 if start else 200)
        if start:
            self.send_header("Content-Range", f"bytes {start}-{size - 1}/{size}")
        self.send_header("Content-Length", str(size - start))
        self.end_headers()
        shutil.copyfileobj(data, self.wfile, 1 << 20)


def main():
    if sys.argv[1:2] == ["--serve"]:
        Real.folder, Real.files = Path(sys.argv[2]), Path("build/mods")
        ThreadingHTTPServer(("127.0.0.1", 8124), Real).serve_forever()
    shutil.rmtree(OUT, ignore_errors=True)
    OUT.mkdir(parents=True)
    (OUT / "old-1.9.0.zip").write_bytes(archive("old", "1.9.0", 100))
    (OUT / "gone-before.zip").write_bytes(b"replaced the last time")
    (OUT / "gone-before.zip.replaced").write_bytes(b"")
    (OUT / "sample.json").write_bytes(listed("https://example.org"))
    server = ThreadingHTTPServer(("127.0.0.1", 0), Tests)
    server.handle_error = lambda *_: None               # lost connections are part of the tests
    threading.Thread(target=server.serve_forever, daemon=True).start()
    raise SystemExit(subprocess.run([sys.argv[1], f"http://127.0.0.1:{server.server_port}", f"{OUT}/"], stderr=subprocess.DEVNULL if len(sys.argv) < 3 else None).returncode)


if __name__ == "__main__":
    main()
