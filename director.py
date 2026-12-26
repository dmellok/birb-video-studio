"""Drive two isolated Sticky processes, exchanging the UI's own cards and moves."""

import json
import math
import os
import re
import subprocess
from pathlib import Path
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parent
DRAWINGS = json.loads((ROOT / "media/drawings.json").read_text())
REACTIONS = "love lol shook sob side-eye zzz mad dizzy starry sweat hmm kiss hmmm cool please facepalm salute party blep angel ded popcorn idea detective".split()
GAMES = {
    "four": ("Four in a row", [0, 1, 1, 2, 2, 3, 2, 3, 3, 6, 3]),
    "chess": ("Chess", "e2e4 e7e5 f1c4 b8c6 d1h5 g8f6 h5f7".split()),
    "three": ("Noughts & crosses", [0, 1, 4, 5, 8]),
    "duet": ("Duet", [0, 2, 4, 2, 5, 4, 2, 1, 0, 1, 2, 4, 5, 4, 1, 0]),
}


def check(condition, msg):
    if not condition:
        raise ValueError(msg)


def validate(p):
    def label(v, n):
        return (
            isinstance(v, str)
            and v.isprintable()
            and 0 < len(v.strip()) <= n
            and len(v) <= n
        )

    check(isinstance(p, dict), "Choose a studio project.")
    names = p["names"]
    check(
        isinstance(names, list)
        and len(names) == 2
        and all(
            isinstance(n, str) and re.fullmatch("[A-Za-z][A-Za-z0-9]{0,9}", n)
            for n in names
        )
        and names[0].lower() != names[1].lower(),
        "Choose two different names of 1–10 letters or digits, starting with a letter.",
    )
    check(
        p["format"] in ("story", "feed")
        and all(type(p[k]) is bool for k in ("sound", "music", "touch")),
        "Invalid export options.",
    )
    scenes = p["scenes"]
    check(
        isinstance(scenes, list)
        and 1 <= len(scenes) <= 10
        and all(
            isinstance(r, dict) and isinstance(r.get("value"), str) for r in scenes
        ),
        "Choose 1 to 10 scenes.",
    )
    for j, row in enumerate(scenes):
        k, v = row["kind"], row["value"]
        check(type(row["side"]) is int and row["side"] in (0, 1), "Choose a sender.")
        if k == "game":
            check(
                v in GAMES and j == len(scenes) - 1, "The game must be the last scene."
            )
        elif k == "chat":
            check(
                label(v, 48) and v.isascii(),
                "Use up to 48 English characters per message.",
            )
        elif k == "tune":
            check(re.fullmatch("[1-8]{2,16}", v), "Use 2 to 16 notes from 1–8.")
        elif k == "draw":
            check(v in DRAWINGS, "Choose a drawing.")
        elif k == "reaction":
            check(v in REACTIONS, "Choose a reaction.")
        else:
            raise ValueError("Unknown scene.")
    end = p["outro"]
    if end is not None:
        check(isinstance(end, dict), "Invalid closing card.")
        url = end["url"]
        check(
            label(url, 70)
            and url.isascii()
            and url.startswith("https://")
            and urlsplit(url).hostname
            and " " not in url,
            "Use a short https:// address for the QR code.",
        )
        check(label(end["label"], 34), "Add a short link label.")
    for row in scenes + ([end] if end is not None else []):
        check(
            label(row["title"], 40) and label(row["sub"], 62),
            "Give each shot a title (40 characters) and subtitle (62 characters).",
        )
    return p


def squares(key, p, seat):
    if key == "four":
        return [(48 + 64 * p, 310)]
    if key == "three":
        return [(96 + 144 * (p % 3), 184 + 144 * (p // 3))]
    if key == "duet":
        return [(51 + 54 * p, 390)]

    def square(file, rank):
        x, y = ord(file) - 97, int(rank) - 1
        return 51 + 54 * (7 - x if seat else x), 139 + 54 * (y if seat else 7 - y)

    return [square(*p[:2]), square(*p[2:])]


class Take:
    def __init__(self, p, folder, capture=True):
        self.p = validate(p)
        self.bots = []
        self.out = []
        self.t = 0
        self.events = []
        self.chapters = []
        self.log = []
        self.folder = folder
        self.env = dict(
            os.environ, PX_PACK=str(ROOT / "build/pack/pack.bin"), LC_ALL="C"
        )
        self.env.pop("CAPTURE", None)
        if capture:
            self.env["CAPTURE"] = "1"

    def run(self):
        try:
            for i, name in enumerate(self.p["names"]):
                self.bots.append(
                    subprocess.Popen(
                        [ROOT / "build/sticky", str(i), name, self.p["names"][1 - i]],
                        stdin=subprocess.PIPE,
                        stdout=subprocess.PIPE,
                        cwd=self.folder,
                        env=self.env,
                        text=True,
                        encoding="utf8",
                    )
                )
            for scene in self.p["scenes"]:
                chapter = dict(scene, start=self.t)
                self.chapters.append(chapter)
                self.scene(scene)
                chapter["end"] = self.t
            self.wait(15)
            self.chapters[-1]["end"] = self.t
            for b in self.bots:
                b.stdin.close()
            for b in self.bots:
                check(
                    b.wait(timeout=5) == 0,
                    "Sticky capture failed. Check free disk space.",
                )
            return dict(
                frames=self.t,
                events=self.events,
                chapters=self.chapters,
                checks=self.log,
            )
        finally:
            for b in self.bots:
                if b.poll() is None:
                    b.kill()
                b.wait()
                b.stdin.close()
                b.stdout.close()

    def send(self, i, cmd):
        b = self.bots[i]
        print(cmd, file=b.stdin, flush=True)
        lines = []
        while True:
            s = b.stdout.readline().rstrip()
            check(s, f"Simulator stopped on {cmd!r} at frame {self.t}.")
            if s.startswith("!"):
                break
            if s.startswith("@"):
                self.out.append((i, s[1:]))
            else:
                lines.append(s)
        check(
            "MISSING" not in lines,
            f"Could not {cmd} on device {i} at frame {self.t}. " + str(lines[:4]),
        )
        return lines

    def wait(self, n):
        for i in (0, 1):
            self.send(i, "tick " + str(n))
        self.t += n

    def tap(self, i, key, after=6, hold=3):
        self.send(i, "hit " + key if isinstance(key, str) else "ptr %d %d 1" % key)
        self.wait(hold)
        self.send(i, "up")
        self.wait(after)

    def deliver(self, kind, delay=19, after=13):
        check(len(self.out) == 1, f"Expected a single {kind} packet at {self.t}.")
        i, packet = self.out.pop()
        self.events.append([self.t, self.t + delay, i, kind])
        self.wait(delay)
        received = self.send(1 - i, "rx " + packet)
        if packet[0] == "C":
            self.send(i, "ack")
        for _ in range(3):
            if not self.out:
                break
            j, response = self.out.pop(0)
            self.send(1 - j, "rx " + response)
        check(not self.out, "Board did not settle.")
        self.wait(after)
        self.log.append(f"{kind} delivered to {self.p['names'][1 - i]}")
        return received

    def game(self, i, v):
        title, moves = GAMES[v]
        self.tap(i, "icon-play")
        controls = self.send(i, "dump")
        self.tap(
            i, title if any('"' + title + '"' in x for x in controls) else "+ " + title
        )
        self.deliver("invite", 16, 11)
        self.tap(1 - i, "icon-play")
        self.tap(1 - i, "Join  " + title)
        self.deliver("join", 14, 15)
        for j in range(len(moves) + 1):
            scores = [
                list(map(int, self.send(k, "score")[0].split()[1:])) for k in (0, 1)
            ]
            done = j == len(moves)
            check(
                all(s[:2] == [3 if done else 2, j] for s in scores),
                f"{title} out of sync on turn {j}: {scores}",
            )
            if done:
                check(scores[0][2] == scores[1][2], "Boards disagree on winner.")
                self.log.append(f"Both boards finished {title} with {j} moves")
                break
            check(sum(s[3] for s in scores) == 1, "Turn mismatch.")
            k = 0 if scores[0][3] else 1
            for xy in squares(v, moves[j], scores[k][4]):
                self.tap(k, xy, 5)
            self.deliver("move", 8, 8)
        self.chapters[-1]["resultAt"] = self.t - 6
        self.chapters[-1]["result"] = (
            "Duet complete!"
            if v == "duet"
            else ("Checkmate!" if v == "chess" else self.p["names"][i] + " wins!")
        )
        self.wait(31)

    def scene(self, row):
        i, k, v = row["side"], row["kind"], row["value"]
        self.wait(5)
        if k == "game":
            return self.game(i, v)
        key = dict(
            chat="Type here",
            reaction="icon-emoji-button",
            draw="icon-draw-toggle",
            tune="music-note",
        )[k]
        self.tap(i, key, 9)
        send_key = "Send"
        if k == "chat":
            # A typed draft like "a" or "Send" can itself match a button label.
            # Snapshot the actual keyboard and send button before typing.
            keys = {}
            for line in self.send(i, "dump"):
                if line.startswith("TAP ") and line.endswith('" button'):
                    x, y, w, h = map(int, line.split()[1:5])
                    keys[line.split('"')[1]] = (x + w // 2, y + h // 2)
            send_key = keys["Send"]
            for c in v:
                if c in keys:
                    self.tap(i, keys[c], 2, 2)
                else:
                    self.send(i, "text " + c)
                    self.wait(4)
            self.wait(6)
        if k == "reaction":
            self.tap(i, v, 10)
        if k == "draw":
            pad = next(x for x in self.send(i, "dump") if '"pad"' in x)
            y0 = int(pad.split()[2])
            for line in DRAWINGS[v]:
                points = [line[0]]
                for a, b in zip(line, line[1:]):
                    count = math.ceil(math.dist(a, b) / 15)
                    points.extend(
                        [round(x + (y - x) * j / count) for x, y in zip(a, b)]
                        for j in range(1, count + 1)
                    )
                for x, y in points:
                    self.send(i, f"ptr {x} {y + y0} 1")
                    self.wait(1)
                self.send(i, "up")
                self.wait(3)
            self.wait(11)
        if k == "tune":
            self.tap(i, "length-2", 4)
            for c in v[:-1]:
                self.tap(i, c, 4, 2)
            self.tap(i, "length-4", 3)
            self.tap(i, v[-1], 11)
        self.tap(i, send_key, 4)
        received = self.deliver(k)
        if k == "chat":
            check(
                f"received {v} 0 strokes 0 notes" in received,
                "Chat text changed in transit.",
            )
        self.tap(i, key, 8)
        if k == "draw":
            check(
                f"card {len(DRAWINGS[v])} 0" in received,
                "Incomplete drawing: " + str(received),
            )
        if k == "tune":
            check(f"card 0 {len(v)}" in received, "Tune incomplete.")
            log = []
            for line in self.send(1 - i, "dump"):
                if '"tune"' in line and line.startswith("TAP "):
                    log.append(list(map(int, line.split()[1:5])))
            x, y, w, h = max(log, key=lambda r: r[1])
            self.send(1 - i, f"ptr {x + w // 2} {y + h // 2} 1")
            result = []
            for _ in range(6):
                result += self.send(1 - i, "tick 3")
                self.send(i, "tick 3")
                self.t += 3
                self.send(1 - i, "up")
            check("heard " + str(len(v)) in result, "Receiver did not play the tune.")
            self.log.append("Received tune played")
            self.wait(10 + len(v) * 5)
        self.wait(5)
