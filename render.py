"""Single-job compositor. Calls run in separate processes to isolate native media."""

import json
import math
import struct
import subprocess as sp
import wave
from functools import lru_cache
from pathlib import Path
from tempfile import TemporaryDirectory

import numpy as np
import qrcode
from PIL import Image, ImageDraw, ImageFont, ImageOps

from director import ROOT, Take, check

A = ROOT / "simulator/assets/art/sheets"
M = ROOT / "media"
FPS = 25
W, H = 1080, 1350
ink = "#26262a"
paper = "#efeee8"
gold = "#ffcf4b"
mist = "#fff8e2"
gray = "#77767a"
lt = "#c2c1bb"
pale = "#ffe69b"
near = Image.Resampling.NEAREST


@lru_cache(None)
def bitmap(src, s=1, flip=False, tint=None, cell=None):
    im = Image.open(M / src).convert("RGBA")
    if cell:
        x, y = cell
        im = im.crop((32 * x, 32 * y, 32 * x + 32, 32 * y + 32))
    if flip:
        im = ImageOps.mirror(im)
    if tint:
        col = Image.new("RGBA", im.size, tint)
        col.putalpha(im.getchannel("A"))
        im = col
    return im.resize((im.width * s, im.height * s), near)


@lru_cache(None)
def font(size, bold):
    return ImageFont.truetype(
        str(
            ROOT
            / "simulator/third_party/atkinson"
            / ("AtkinsonHyperlegible-" + ("Bold" if bold else "Regular") + ".ttf")
        ),
        size,
    )


def text(x, y, msg, size, c=ink, b=True, width=1000):
    msg = msg.replace("{left}", project["names"][0]).replace(
        "{right}", project["names"][1]
    )
    f = font(size, b)
    while dr.textlength(msg, font=f) > width and size > 12:
        size -= 1
        f = font(size, b)
    check(dr.textlength(msg, font=f) <= width, "Shorten this caption: " + msg)
    dr.text((x, y), msg, fill=c, font=f, anchor="mm")


def stamp(x, y, img):
    page.paste(img, (int(x), int(y)), img)


def spark(x, y, r, c=ink):
    for i in range(-3, 4):
        for j in range(-3, 4):
            if (abs(i) + 1) * (abs(j) + 1) <= 4:
                dr.rectangle(
                    (x + r * i, y + r * j, x + r * (i + 1) - 1, y + r * (j + 1) - 1),
                    fill=c,
                )


def box(x, y, w, h, color, step=5):
    for k in range(3):
        dr.rectangle(
            (
                x + step * k,
                y + step * (2 - k),
                x + w - 1 - step * k,
                y + h - 1 - step * (2 - k),
            ),
            fill=color,
        )


def logo(y, s):
    stamp((W - 71 * s) // 2, y + s, bitmap("wordmark.png", s, False, mist))
    stamp((W - 71 * s) // 2, y, bitmap("wordmark.png", s))


def bird(x, y, t, other=False, s=4):
    col = (
        [0, 1, 2, 1, 0, 0, 1, 2, 3, 0, 0, 0]
        if other
        else [5, 5, 6, 7, 6, 5, 5, 6, 5, 5, 5, 5]
    )[t // 6 % 12]
    im = bitmap(A / "status-32.png", s, False, None, (col, 4))
    # Leave off the little ground shadow in the sprite.
    stamp(x - 16 * s, y - 29 * s, im.crop((0, 0, s * 32, 29 * s)))


def courier(x, y, t, flip=False, s=3):
    col = [0, 1, 2, 1][t // 3 % 4]
    stamp(x - s * 16, y - s * 16, bitmap(A / "status-32.png", s, flip, None, (col, 0)))


def base():
    global page, dr
    page = Image.new("RGB", (W, H), gold)
    dr = ImageDraw.Draw(page)
    logo(38, 5)
    for x, y, s in [
        (310, 62, 4),
        (769, 84, 3),
        (69, 150, 3),
        (1002, 145, 4),
        (865, 59, 2),
        (174, 54, 2),
        (49, 1112, 2),
        (1018, 1201, 3),
        (1003, 1109, 2),
    ]:
        spark(x, y, s, ink if s > 2 else mist)
    for i, x in enumerate([36, 564]):
        cx = x + 240
        box(x - 15, 229, 516, 854, "#c99325", 8)
        box(x - 18, 222, 516, 852, ink, 8)
        box(x - 12, 228, 504, 834, gray, 6)
        box(x - 11, 231, 502, 828, lt, 6)
        box(x - 9, 233, 498, 822, paper, 4)
        dr.rectangle((x - 4, 242, x + 483, 1049), fill=ink)
        box(cx - 67, 169, 134, 64, ink, 6)
        text(cx, 199, project["names"][i], 42, paper, width=120)
    for i in range(66):
        x = 344 + i * 6
        y = 190 + int(4 * math.sin(i * math.pi / 65)) * 5
        dr.rectangle((x, y, x + 5, y + 5), fill=ink)
    return page.copy()


palette = bytes.fromhex("26262a77767ac2c1bbefeee8")


def screen(i, t):
    frame, down, x, y = indexes[i][t]
    panel = Image.frombytes("P", (480, 800), paths[i][frame].tobytes())
    panel.putpalette(palette)
    page.paste(panel, (36 + 528 * i, 246))
    if not project["touch"]:
        return
    for j in range(min(t + 1, 4)):
        _, down, x, y = indexes[i][t - j]
        if down:
            x += 36 + 528 * i
            y += 246
            r = 26 + 2 * j
            dr.ellipse(
                (x - r - 3, y - r - 3, x + r + 3, y + r + 3),
                outline=ink,
                width=10 - 2 * j,
            )
            dr.ellipse((x - r, y - r, x + r, y + r), outline=gold, width=5 - j)
            return


def render(t):
    global page, dr
    page = back.copy()
    dr = ImageDraw.Draw(page)
    for x, y, s in [(-54, 48, 4), (954, 30, 5)]:
        stamp(x + round(14 * math.sin(t / 75)), y, bitmap("cloud.png", s, False, mist))
    bird(144, 222, t)
    bird(934, 222, t + 13, True)
    for a, b, i, k in schedule["events"]:
        if a <= t <= b:
            phase = (t - a) / (b - a)
            f = 1 - phase if i else phase
            x = round(366 + 348 * f)
            y = round(170 - 16 * math.sin(math.pi * phase))
            if k == "move":
                dr.ellipse(
                    (x - 18, y - 18, x + 18, y + 18), fill=ink, outline=mist, width=3
                )
                dr.ellipse(
                    (x - 11, y - 11, x + 11, y + 11), fill=(paper if not i else gray)
                )
            else:
                courier(x, y, t, bool(i), 3)
        if b <= t < b + 12:
            cx = 804 if not i else 276
            spark(cx - 22, 142, 3 if t - b < 7 else 2, mist)
            spark(cx + 21, 130, 2, ink)
    for i in range(2):
        screen(i, t)
    chapters = schedule["chapters"]
    active = next(ch for ch in chapters if t < ch["end"])
    result = t >= active.get("resultAt", duration)
    a = active["resultAt"] if result else active["start"]
    off = round(max(0, 1 - (t - a) / 6) ** 2 * 13)
    text(540, 1152 + off, active["result"] if result else active["title"], 70)
    text(
        540,
        1232 + off,
        ("Best of three?" if active["value"] != "duet" else "Sixteen notes together.")
        if result
        else active["sub"],
        39,
        ink,
        False,
    )
    for j, ch in enumerate(chapters):
        start = ch["start"]
        end = ch["end"]
        w = 734 // len(chapters)
        x = 179 + w * j
        dr.rectangle((x, 1304, x + w - 12, 1313), fill=mist)
        if t >= start:
            dr.rectangle(
                (
                    x,
                    1304,
                    x + int((w - 12) * min(1, (t - start + 1) / (end - start))),
                    1313,
                ),
                fill=ink,
            )
    return page


def make_qr(url):
    q = qrcode.QRCode(box_size=1, border=4)
    q.add_data(url)
    q.make(fit=True)
    im = q.make_image(fill_color=ink, back_color="white").convert("RGB")
    size = im.width * (219 // im.width)
    return im.resize((size, size), near)


def outro(t):
    global page, dr
    page = Image.new("RGB", (W, H), gold)
    dr = ImageDraw.Draw(page)
    logo(148, 11)
    f = t / (N - duration)
    for x, y, s in [(-36, 380, 6), (868, 430, 7), (-159, 790, 6), (977, 801, 5)]:
        stamp(x + int(42 * f), y, bitmap("cloud.png", s, False, mist))
    for x, y, r in [
        (212, 442, 4),
        (126, 662, 4),
        (826, 621, 4),
        (750, 424, 3),
        (980, 171, 4),
        (373, 71, 3),
        (79, 859, 3),
        (954, 727, 4),
    ]:
        spark(x, y, r, ink if r == 4 else mist)
    courier(
        540 + round(8 * math.sin(t / 8)),
        500 + round(13 * math.sin(t / 5)),
        t,
        False,
        10,
    )
    text(540, 747, end["title"], 85)
    text(540, 836, end["sub"], 50)
    box(88, 919, 904, 260, ink, 10)
    page.paste(qr, (118, 1049 - qr.height // 2))
    text(660, 1005, end["label"], 51, paper, width=620)
    text(660, 1091, end["url"][8:], 46, gold, False, width=620)
    stamp(-110, 1200, bitmap("town.png", 3))
    dr.rectangle((194, 1273, 286, 1288), fill=ink)
    dr.rectangle((786, 1273, 853, 1288), fill=ink)
    bird(244, 1273, t, False, 3)
    bird(814, 1273, t + 15, True, 3)
    return page


def wav(name):
    with wave.open(str(name), "rb") as f:
        assert f.getframerate() == 8000
        return np.frombuffer(f.readframes(f.getnframes()), "<i2").astype(float)


def audio():
    n = N * 320

    def samples(fn):
        return np.fromfile(fn, dtype="<i2").astype(float)

    a = np.zeros((n, 2))
    if project["sound"]:
        l = samples(tmp / "pip.pcm")
        r = samples(tmp / "dot.pcm")
        check(l.size == r.size == duration * 320, "Incomplete sound capture")
        a[: len(l), 0] = l * 0.82 + r * 0.61
        a[: len(l), 1] = l * 0.61 + r * 0.82
    if project["music"]:
        x = np.arange(n) / 320
        bed = np.resize(wav(M / "coo-club.wav"), n)
        vol = np.full(n, 0.2)
        for ch in schedule["chapters"]:
            if ch["kind"] == "tune":
                vol *= np.clip(np.maximum(ch["start"] - x, x - ch["end"]) / 9, 0, 1)
        a += (bed * vol)[:, None]
        coo = wav(M / "coo.wav")
        for offset in [800] + ([duration * 320 + 800] if end else []):
            a[offset : offset + len(coo)] += coo[:, None]
    a *= np.minimum(1, np.arange(n)[::-1] / 3200)[:, None]
    a = np.clip(a * 1.65, -29000, 29000)
    with wave.open(str(tmp / "mix.wav"), "wb") as w:
        w.setparams((2, 2, 8000, 0, "NONE", ""))
        w.writeframes(a.astype("<i2").tobytes())


def compose(t):
    image = render(t) if t < duration else outro(t - duration)
    if project["format"] == "feed":
        return image
    tall = Image.new("RGB", (W, 1920), gold)
    tall.paste(image, (0, 285))
    for x, y, sc in [(50, 170, 4), (893, 36, 6), (68, 1764, 6), (856, 1656, 5)]:
        cloud = bitmap("cloud.png", sc, False, mist)
        tall.paste(cloud, (round(x + 22 * math.sin(t / 100)), y), cloud)
    if t < duration:
        tall.paste(bitmap("town.png", 3), (-110, 1768), bitmap("town.png", 3))
    return tall


def produce(p, folder, preview=False):
    global project, schedule, duration, N, paths, indexes, back, tmp, end, qr
    project = p
    folder.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory() as temp:
        tmp = Path(temp)
        schedule = Take(p, tmp).run()
        duration = schedule["frames"]
        end = p["outro"]
        N = duration + (120 if end else 0)
        if end:
            qr = make_qr(end["url"])
        back = base()
        paths = [
            np.memmap(tmp / (f + ".dat"), dtype="u1", mode="r").reshape(-1, 480 * 800)
            for f in ("pip", "dot")
        ]
        indexes = [
            list(struct.iter_unpack("<ihhh", (tmp / (f + ".idx")).read_bytes()))
            for f in ("pip", "dot")
        ]
        check(all(len(a) == duration for a in indexes), "Incomplete panel capture")
        audio()
        target = next(
            (c for c in schedule["chapters"] if c["kind"] == "draw"),
            schedule["chapters"][-1],
        )
        cover = compose(target["end"] - 5)
        cover.save(folder / "cover.png")
        w, h = cover.size
        cmd = [
            "ffmpeg",
            "-v",
            "error",
            "-y",
            "-f",
            "rawvideo",
            "-pix_fmt",
            "rgb24",
            "-s",
            f"{w}x{h}",
            "-r",
            "25",
            "-i",
            "-",
            "-i",
            str(tmp / "mix.wav"),
            "-c:v",
            "libx264",
            "-crf",
            "22" if preview else "16",
            "-pix_fmt",
            "yuv420p",
            "-threads",
            "6",
            "-preset",
            "veryfast" if preview else "fast",
            "-vf",
            (
                "scale=540:-2:flags=area:out_color_matrix=bt709"
                if preview
                else "scale=out_color_matrix=bt709"
            ),
            "-color_primaries",
            "bt709",
            "-color_trc",
            "bt709",
            "-colorspace",
            "bt709",
            "-c:a",
            "aac",
            "-b:a",
            "128k",
            "-ar",
            "48000",
            "-movflags",
            "+faststart",
            str(folder / "film.mp4"),
        ]
        with sp.Popen(cmd, stdin=sp.PIPE) as proc:
            for t in range(N):
                proc.stdin.write(compose(t).tobytes())
                if t % 15 == 0:
                    print(round(5 + 92 * t / N), flush=True)
        check(proc.returncode == 0, "FFmpeg export failed")
        (folder / "project.json").write_text(
            json.dumps(p, ensure_ascii=False, indent=2) + "\n"
        )
        (folder / "timeline.json").write_text(
            json.dumps(dict(schedule, total=N, fps=FPS), indent=2) + "\n"
        )
        paths = []
    print(100, flush=True)
