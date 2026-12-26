import json
import tempfile
import unittest
from copy import deepcopy
from pathlib import Path

from director import REACTIONS, ROOT, Take, validate
from studio import examples


def record(project):
    with tempfile.TemporaryDirectory() as temp:
        return Take(project, Path(temp), capture=False).run()


def custom(rows):
    p = deepcopy(examples["quick"])
    p["scenes"] = [
        dict(kind=k, value=v, side=j % 2, title="Title", sub="Subtitle")
        for j, (k, v) in enumerate(rows)
    ]
    return p


class StudioTest(unittest.TestCase):
    def test_facebook(self):
        sample = json.loads((ROOT / "web/sample.json").read_text())
        self.assertEqual(sample.pop("total"), 1150)
        self.assertEqual(sample.pop("fps"), 25)
        self.assertEqual(record(examples["facebook"]), sample)
        self.assertIn("Received tune played", sample["checks"])
        self.assertEqual(sample["frames"] + 120, 46 * 25)

    def test_games(self):
        for p, game, n in [
            (examples["night-owls"], "Chess", 7),
            (examples["quick"], "Noughts & crosses", 5),
            (custom([("game", "duet")]), "Duet", 16),
        ]:
            with self.subTest(game=game):
                log = record(p)["checks"]
                self.assertEqual(log[-1], f"Both boards finished {game} with {n} moves")

    def test_emoji(self):
        for j in range(0, len(REACTIONS), 8):
            with self.subTest(batch=j):
                log = record(custom([("reaction", k) for k in REACTIONS[j : j + 8]]))[
                    "checks"
                ]
                self.assertEqual(len(log), 8)

    def test_conversation(self):
        log = record(
            custom(
                [
                    ("chat", "A test! #42"),
                    ("chat", "hello, world."),
                    ("tune", "12"),
                    ("tune", "5123344455556788"),
                    ("draw", "moon"),
                    ("draw", "cat"),
                ]
            )
        )["checks"]
        self.assertEqual(log.count("Received tune played"), 2)

    def test_keyboard_targets(self):
        log = record(
            custom(
                [
                    ("chat", v)
                    for v in [
                        "a" * 48,
                        "Send",
                        "aa b",
                        "   ok?",
                        "s",
                        "hello",
                        "one more?",
                    ]
                ]
            )
        )["checks"]
        self.assertEqual(len(log), 7)

    def test_bad_edits(self):
        for change in [
            dict(names="ab"),
            dict(names=["Dot", "dot"]),
            dict(names=["new\nline", "Pip"]),
            dict(format="hd"),
            dict(touch="yes"),
            dict(scenes=[]),
            dict(outro={"url": "file:///bad"}),
        ]:
            with self.subTest(change=change), self.assertRaises(ValueError):
                validate({**examples["quick"], **change})
        for rows in [
            [("chat", "\n")],
            [("chat", "a" * 49)],
            [("game", "four"), ("chat", "later")],
            [("tune", "19")],
            [("reaction", "???")],
            [("game", "none")],
            [("draw", "dog")],
        ]:
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                validate(custom(rows))
