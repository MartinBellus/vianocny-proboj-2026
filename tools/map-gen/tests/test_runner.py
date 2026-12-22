"""Check game schedules from the server's working directory."""
from contextlib import redirect_stderr, redirect_stdout
from io import StringIO
import json
from pathlib import Path
import tempfile
import unittest

from proboj_mapgen.cli import main


class Schedules(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        base = Path(tmp.name)
        self.root = base / "new" / "matches"
        self.cfg = base / "config.json"
        self.out = base / "maps" / "batch"
        self.cfg.write_text(json.dumps(dict(game_root=str(self.root), processes_per_player=3,
                                            players={key: {} for key in "abcd"})), encoding="utf-8")

    def invoke(self, *args):
        with redirect_stdout(StringIO()), redirect_stderr(StringIO()):
            return main(["--out", str(self.out), "--config", str(self.cfg), *args])

    def test_schedule_and_server_arguments(self):
        self.assertEqual(self.invoke("--players", *"abcd", "--count", "4", "--teams", "both",
                                     "--seed", str(2**63), "--turns", "125"), 0)
        games = json.loads((self.out / "games.json").read_text())
        self.assertEqual(len({game["gamefolder"] for game in games}), 4)
        for i, game in enumerate(games):
            self.assertEqual(game["players"], list("abcd" if i % 2 else "ab"))
            path, turns, seed = game["args"].split()
            match = self.root / game["gamefolder"]
            match.mkdir(parents=True)
            bmp = (match / path).resolve()
            self.assertEqual(bmp.parent, self.out.resolve())
            self.assertEqual(bmp.read_bytes()[:2], b"BM")
            self.assertEqual((turns, seed), ("125", str(i)))

    def test_infer_four_teams(self):
        self.assertEqual(self.invoke("--players", *"abcd"), 0)
        game, = json.loads((self.out / "games.json").read_text())
        self.assertIn("-4p-", game["args"])
        self.assertEqual(game["players"], list("abcd"))

    def test_bad_config_or_players(self):
        for args in ((), ("--players", "a", "missing"), ("--players", "a", "a"),
                     ("--players", *"abc"), ("--players", *"ab", "--teams", "both"),
                     ("--players", *"ab", "--turns", "0"), ("--players", *"ab", "--benchmark")):
            with self.subTest(args=args):
                self.assertEqual(self.invoke(*args), 1)
                self.assertFalse(self.out.exists())
        self.cfg.write_text("{}", encoding="utf-8")
        self.assertEqual(self.invoke("--players", *"ab"), 1)
        self.assertFalse(self.out.exists())
