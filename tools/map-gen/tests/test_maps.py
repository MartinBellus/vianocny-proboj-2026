"""Check public generator behavior without the game server or a compiler."""

from itertools import combinations
from pathlib import Path
import tempfile
import unittest

import numpy as np
from PIL import Image

from proboj_mapgen.generator import generate
from proboj_mapgen.types import SPAWN, WALL, WATER, ZONE, read_bmp


STYLES = {
    "train_gen": (
        "open_arena", "water_islands", "maze_corridors", "pillar_ruins",
        "bush_field", "multi_zone_spread", "asymmetric_brawl", "symmetric_xy",
    ),
    "val_gen_ood": (
        "spiral_corridors", "bush_ring", "narrow_islands", "aspect_ruins",
    ),
}


def cases():
    for split, styles in STYLES.items():
        for style in styles:
            for teams in (2, 4):
                yield split, style, teams


def reachable_centers(level):
    """Flood legal 3x3 footprints using only cardinal moves."""
    land = (level.tiles != WALL) & (level.tiles != WATER)
    footprints = np.lib.stride_tricks.sliding_window_view(land, (3, 3))
    free = np.pad(footprints.all(axis=(-2, -1)), 1)
    x, y = level.spawns[0]
    reached = np.zeros_like(free)
    if free[y, x]:
        reached[y, x] = True
        queue = [(int(x), int(y))]
        for x, y in queue:
            for i, j in ((x+1, y), (x-1, y), (x, y-1), (x, y+1)):
                # The one-cell border is blocked for all 3x3 centers.
                if free[j, i] and not reached[j, i]:
                    reached[j, i] = True
                    queue.append((i, j))
    return reached


class MapTests(unittest.TestCase):
    def check_geometry(self, level):
        self.assertGreaterEqual(len(level.spawns), 3 * level.teams)
        for a, b in combinations(level.spawns, 2):
            self.assertGreaterEqual(np.max(abs(a-b)), 3)
        self.assertIn(len(level.zones), range(1, 7))
        self.assertTrue(set(level.zones[:, 2]) <= {15, 20, 25})
        y, x = np.where(level.tiles == ZONE)
        np.testing.assert_array_equal(level.zones[:, :2], np.stack([x, y], axis=1))
        # A spawn must not score immediately, even at the edge of a 3x3 body.
        gaps = np.maximum(abs(level.spawns[:, None] - level.zones[None, :, :2]) - 1, 0)
        self.assertTrue(((gaps**2).sum(axis=-1) > 7**2).all())
        markers = (level.tiles == SPAWN) | (level.tiles == ZONE)
        self.assertTrue(reachable_centers(level)[markers].all())

    def test_seed_and_bmp_round_trip(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "map.bmp"
            for seed, (split, style, teams) in enumerate(cases()):
                with self.subTest(split=split, style=style, teams=teams, seed=seed):
                    meta = dict(seed=seed, teams=teams, style=style, split=split)
                    m = generate(**meta)
                    self.assertEqual((m.seed, m.teams, m.style, m.split),
                                     (seed, teams, style, split))
                    self.check_geometry(m)
                    other = generate(**meta)
                    self.assertEqual(other.digest(), m.digest())
                    m.save_bmp(path)
                    data = path.read_bytes()
                    self.assertEqual(data[:2], b"BM")
                    self.assertEqual(int.from_bytes(data[28:30], "little"), 24)
                    restored = read_bmp(path, family=m.family, **meta)
                    np.testing.assert_array_equal(restored.tiles, m.tiles)
                    np.testing.assert_array_equal(restored.zones, m.zones)
                    other.save_bmp(path)
                    self.assertEqual(path.read_bytes(), data)

    def test_explicit_zones_price_and_size(self):
        for split, style, teams in cases():
            lo, hi = (77, 199) if style == "symmetric_xy" else (64, 200)
            for zones in range(1, 7):
                width, height = (lo, hi) if zones % 2 else (hi, lo)
                price = (15, 20, 25)[zones % 3]
                with self.subTest(style=style, teams=teams, zones=zones):
                    m = generate(400 + zones, teams, split=split, style=style,
                                 width=width, height=height, zones=zones, price=price)
                    self.assertEqual((m.w, m.h), (width, height))
                    self.assertEqual(m.zones[:, 2].tolist(), [price] * zones)
                    self.check_geometry(m)

    def test_symmetry_includes_prices_and_spawns(self):
        for teams in (2, 4):
            for n in range(1, 7):
                with self.subTest(teams=teams, zones=n):
                    m = generate(900 + n, teams, style="symmetric_xy", zones=n)
                    self.assertEqual(len(m.spawns), 3 * teams)
                    self.assertEqual(len(m.zones), n)
                    codes = m.codes()
                    for flip in (codes[::-1], codes[:, ::-1], codes[::-1, ::-1]):
                        np.testing.assert_array_equal(codes, flip)
                    if n % 2:
                        self.assertEqual(m.tiles[m.h // 2, m.w // 2], ZONE)

    def test_seed_range_and_invalid_options(self):
        upper = 2**64 - 1
        self.assertEqual(generate(upper, 4).seed, upper)
        for args in (
            dict(seed=-1), dict(seed=upper + 1), dict(teams=3),
            dict(zones=0), dict(zones=7), dict(price=30),
            dict(split="unknown"), dict(style="unknown"),
            dict(style="symmetric_xy", split="val_gen_ood"),
            dict(style="narrow_islands", split="train_gen"),
            dict(width=80), dict(height=80),
            dict(width=63, height=90), dict(width=90, height=201),
            dict(style="symmetric_xy", width=75, height=97),
            dict(style="symmetric_xy", width=101, height=98),
        ):
            with self.subTest(**args), self.assertRaises(ValueError):
                generate(**(dict(seed=42, teams=2) | args))

    def test_unknown_color_rejected(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "invalid.bmp"
            Image.new("RGB", (64, 64), (123, 123, 123)).save(path)
            with self.assertRaises(ValueError):
                read_bmp(path, teams=2, seed=1, split="train_gen",
                         style="open_arena", family="bad_color")


if __name__ == "__main__":
    unittest.main()
