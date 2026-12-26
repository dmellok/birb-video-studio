"""Local studio, project files and unattended exports. No cloud service required."""

import argparse
import json
import mimetypes
import re
import shutil
import subprocess
import sys
import tempfile
import threading
import webbrowser
from datetime import datetime
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

from director import GAMES, REACTIONS, ROOT, check, validate
from render import produce

exports = ROOT / "exports"
examples = {
    p.stem: json.loads(p.read_text())
    for p in sorted((ROOT / "examples").glob("*.json"))
}
static = {p.name: p for p in (ROOT / "web").iterdir() if p.is_file()}
static.update({p.name: p for p in (ROOT / "media").glob("*.png")})
for folder in ("third_party/atkinson", "assets/art/sheets"):
    for name in [
        "AtkinsonHyperlegible-Bold.ttf",
        "AtkinsonHyperlegible-Regular.ttf",
        "status-32.png",
        "ui-16.png",
        "object-32.png",
        "emoji.png",
        "emoji-2.png",
        "play-32.png",
    ]:
        path = ROOT / "simulator" / folder / name
        if path.exists():
            static[name] = path
lock = threading.Lock()
job = {"busy": False}
files = ("film.mp4", "cover.png", "project.json", "timeline.json")


def render(p, name, preview):
    dest = exports / name
    try:
        exports.mkdir(exist_ok=True)
        with tempfile.TemporaryDirectory(dir=exports) as raw:
            folder = Path(raw)
            script = folder / "input.json"
            script.write_text(json.dumps(p))
            cmd = [
                sys.executable,
                "-u",
                str(ROOT / "studio.py"),
                "render",
                str(script),
                "--out",
                str(folder),
            ]
            if preview:
                cmd.append("--preview")
            with subprocess.Popen(
                cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True
            ) as proc:
                issues = []
                for line in proc.stdout:
                    if line.strip().isdigit():
                        job["progress"] = int(line)
                    else:
                        issues.append(line.strip())
            check(proc.returncode == 0, issues[-1] if issues else "Export interrupted.")
            script.unlink()
            folder.rename(dest)
            job.update(
                progress=100, timeline=json.loads((dest / "timeline.json").read_text())
            )
            if preview:
                for old in sorted(exports.glob("preview-*"))[:-3]:
                    if re.fullmatch("preview-[0-9-]+", old.name):
                        for file in files:
                            (old / file).unlink(missing_ok=True)
                        try:
                            old.rmdir()
                        except OSError:
                            pass
    except Exception as e:
        job["error"] = str(e)
    finally:
        job["busy"] = False


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *args):
        pass

    def respond(self, data, status=200):
        response = json.dumps(data).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Cache-Control", "no-store")
        self.send_header("Content-Length", str(len(response)))
        self.end_headers()
        self.wfile.write(response)

    def do_POST(self):
        if (
            self.headers.get("Origin") != "http://" + self.server.host
            or self.headers.get("Host") != self.server.host
            or self.headers.get("Content-Type") != "application/json"
            or self.path not in ("/preview", "/export", "/validate")
        ):
            return self.send_error(403)
        try:
            size = int(self.headers.get("Content-Length", "0"))
            check(0 < size <= 32768, "Project too large.")
            p = validate(json.loads(self.rfile.read(size)))
        except (
            ValueError,
            TypeError,
            KeyError,
            AttributeError,
            IndexError,
            RecursionError,
        ) as e:
            return self.respond({"error": str(e) or "Invalid project."}, 400)
        if self.path == "/validate":
            return self.respond({"ok": True})
        with lock:
            if job["busy"]:
                return self.respond({"error": "An export is already running."}, 409)
            name = self.path[1:] + "-" + datetime.now().strftime("%Y%m%d-%H%M%S-%f")
            job.clear()
            job.update(name=name, busy=True, progress=0)
            threading.Thread(
                target=render, args=(p, name, self.path == "/preview")
            ).start()
        self.respond({"name": name}, 202)

    def do_GET(self):
        if self.headers.get("Host") != self.server.host:
            return self.send_error(403)
        path = urlsplit(self.path).path[1:] or "index.html"
        if path == "status":
            return self.respond(job.copy())
        if path == "catalog":
            return self.respond(
                dict(
                    examples=examples,
                    games={k: v[0] for k, v in GAMES.items()},
                    reactions=REACTIONS,
                )
            )
        file = static.get(path)
        match = re.fullmatch(r"((?:export|preview)-[0-9-]+)/([^/]+)", path)
        if match and match[2] in files:
            file = exports / path
        if not file or not file.is_file():
            return self.send_error(404)
        size = file.stat().st_size
        start, stop = 0, size
        partial = re.fullmatch(r"bytes=(\d+)-(\d*)", self.headers.get("Range", ""))
        if partial:
            start = int(partial[1])
            stop = min(size, int(partial[2]) + 1) if partial[2] else size
            if start >= stop:
                return self.send_error(416)
        self.send_response(206 if partial else 200)
        if partial:
            self.send_header("Content-Range", f"bytes {start}-{stop - 1}/{size}")
        self.send_header("Content-Length", str(stop - start))
        self.send_header("Accept-Ranges", "bytes")
        self.send_header(
            "Content-Type",
            mimetypes.guess_type(file.name)[0] or "application/octet-stream",
        )
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header(
            "Content-Security-Policy",
            "default-src 'self'; frame-ancestors 'none'; style-src 'self' 'unsafe-inline'; object-src 'none'",
        )
        self.end_headers()
        try:
            with file.open("rb") as f:
                f.seek(start)
                while start < stop:
                    buf = f.read(min(65536, stop - start))
                    if not buf:
                        break
                    self.wfile.write(buf)
                    start += len(buf)
        except (BrokenPipeError, ConnectionResetError):
            pass


def main():
    parser = argparse.ArgumentParser()
    sub = parser.add_subparsers(dest="mode")
    ui = sub.add_parser("serve")
    ui.add_argument("--port", type=int, default=8789)
    ui.add_argument("--no-browser", action="store_true")
    cli = sub.add_parser("render")
    cli.add_argument("project", type=Path)
    cli.add_argument("--preview", action="store_true")
    cli.add_argument("--out", type=Path)
    args = parser.parse_args()
    if not shutil.which("ffmpeg") or not all(
        (ROOT / f).is_file() for f in ("build/sticky", "build/pack/pack.bin")
    ):
        parser.error("Install FFmpeg and run ./studio to build the simulator first.")
    if args.mode == "render":
        dest = args.out or exports / datetime.now().strftime("export-%Y%m%d-%H%M%S-%f")
        if any((dest / p).exists() for p in files):
            parser.error("Output already exists. Choose a new folder.")
        produce(validate(json.loads(args.project.read_text())), dest, args.preview)
        return
    port = getattr(args, "port", 8789)
    server = ThreadingHTTPServer(("127.0.0.1", port), Handler)
    server.host = "127.0.0.1:" + str(server.server_port)
    url = "http://" + server.host
    print("Birb Video Studio · " + url, flush=True)
    if not getattr(args, "no_browser", False):
        webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
