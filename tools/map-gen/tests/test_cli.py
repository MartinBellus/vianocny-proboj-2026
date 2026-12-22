"""Batch CLI checks with isolated output directories."""
from contextlib import redirect_stderr, redirect_stdout
from hashlib import sha256
from io import BytesIO, StringIO
import json
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from proboj_mapgen.cli import main
from proboj_mapgen.generator import generate


class CliTests(unittest.TestCase):
    def setUp(self):
        tmp = TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name)

    def invoke(self, out, *args, status=0):
        stdout, stderr = StringIO(), StringIO()
        with redirect_stdout(stdout), redirect_stderr(stderr):
            code = main(["--out", str(out), *args])
        self.assertEqual(code, status, stderr.getvalue())
        if status:
            self.assertTrue(stderr.getvalue())
        return stdout.getvalue()

    def test_batch_is_reproducible_across_worker_counts(self):
        one, two = self.root / "one", self.root / "two"
        one.mkdir()  # Existing empty and new directories must both work.
        args = ("--count", "40", "--seed", "3340", "--teams", "both",
                "--multi-percent", "70", "--split", "all", "--verify")
        for folder, workers in ((one, 1), (two, 2)):
            report = json.loads(self.invoke(folder, *args, "-j", str(workers)))
            self.assertEqual(report["count"], 40)
            self.assertEqual(report["workers"], workers)
            self.assertTrue(report["verified"])
            for teams in (2, 4):
                self.assertEqual(report["counts"][f"{teams}p_multi"], 14)
                self.assertEqual(report["counts"][f"{teams}p_single"], 6)

        manifest = (one / "manifest.jsonl").read_bytes()
        self.assertEqual(manifest, (two / "manifest.jsonl").read_bytes())
        rows = [json.loads(line) for line in manifest.splitlines()]
        self.assertEqual(len(rows), 40)
        self.assertEqual(len({r["file"] for r in rows}), 40)
        for teams in (2, 4):
            group = [r for r in rows if r["parameters"]["teams"] == teams]
            self.assertEqual(len(group), 20)
            self.assertEqual(sum(len(r["zones"]) > 1 for r in group), 14)
            self.assertEqual(len({r["parameters"]["style"] for r in group}), 12)

        for i, row in enumerate(rows):
            params = row["parameters"]
            self.assertEqual(params["seed"], 3340 + i)
            self.assertEqual(params["teams"], (2, 4)[i % 2])
            self.assertEqual(params["zones"], len(row["zones"]))
            data = (one / row["file"]).read_bytes()
            self.assertEqual(sha256(data).hexdigest(), row["sha256"])
            self.assertEqual(data, (two / row["file"]).read_bytes())

        # A manifest row alone must be sufficient to recreate a single map.
        for row in rows[::7]:
            m = generate(**row["parameters"])
            self.assertEqual((m.w, m.h), (row["width"], row["height"]))
            self.assertEqual(m.zones.tolist(), row["zones"])
            self.assertEqual(len(m.spawns), row["spawns"])
            buf = BytesIO()
            m.save_bmp(buf)
            self.assertEqual(sha256(buf.getvalue()).hexdigest(), row["sha256"])

    def test_list_styles_and_benchmark_write_nothing(self):
        out = self.root / "unused"
        listing = self.invoke(out, "--list-styles").splitlines()
        groups = {name: set(styles) for name, *styles in map(str.split, listing)}
        self.assertEqual(len(groups["train_gen"]), 8)
        self.assertEqual(len(groups["val_gen_ood"]), 4)
        self.assertIn("symmetric_xy", groups["train_gen"])
        self.assertIn("narrow_islands", groups["val_gen_ood"])
        self.assertTrue(groups["train_gen"].isdisjoint(groups["val_gen_ood"]))
        report = json.loads(self.invoke(out, "--benchmark", "--count", "6",
                                        "--teams", "4", "--zones", "3"))
        self.assertEqual(report["counts"]["4p_multi"], 6)
        self.assertGreater(report["maps_per_second"], 0)
        self.assertIsNone(report["out"])
        self.assertEqual(list(self.root.iterdir()), [])

    def test_protect_existing_files_and_directories(self):
        saved = self.root / "existing.bmp"
        saved.write_bytes(b"keep this")
        for out in (self.root, saved):
            self.invoke(out, status=1)
            self.assertEqual(list(self.root.iterdir()), [saved])
            self.assertEqual(saved.read_bytes(), b"keep this")

    def test_partial_batch_is_not_published(self):
        out = self.root / "batch"
        with patch("proboj_mapgen.cli.generate",
                   side_effect=[generate(1, 2), RuntimeError("interrupted")]):
            self.invoke(out, "--count", "2", "-j", "1", status=1)
        self.assertEqual(list(self.root.iterdir()), [])

    def test_reject_invalid_flags_before_writing(self):
        out = self.root / "bad"
        for args in (
            ("--unknown",), ("--teams", "3"), ("--zones", "7"),
            ("--zones", "1", "--multi-percent", "70"),
            ("--verify", "--benchmark"), ("--style", "missing"),
        ):
            with self.subTest(args=args):
                with self.assertRaises(SystemExit) as exc:
                    self.invoke(out, *args)
                self.assertEqual(exc.exception.code, 2)
        for args in (
            ("--count", "0"), ("--seed", "-1"), ("-j", "-1"),
            ("--seed", str(2**64 - 1), "--count", "2"),
            ("--multi-percent", "101"), ("--width", "85"),
            ("--split", "train_gen", "--style", "narrow_islands"),
            ("--style", "symmetric_xy", "--width", "90", "--height", "91"),
        ):
            with self.subTest(args=args):
                self.invoke(out, *args, status=1)
        self.assertEqual(list(self.root.iterdir()), [])


if __name__ == "__main__":
    unittest.main()
