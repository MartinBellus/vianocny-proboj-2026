"""Keep the optional C and pure Python frontiers interchangeable."""
import unittest
import numpy as np

from proboj_mapgen.paths import _python_flood, _flood


class Paths(unittest.TestCase):
    def test_obstacles_and_limit(self):
        grid = np.zeros((7, 17), dtype=np.uint8)
        grid[3, 1:16] = 1
        grid[3, 4] = 3
        grid[3, [1, 15]] = 2
        for flood in (_python_flood, _flood):
            self.assertEqual(flood(grid, 17, 11), (3, 11))
            self.assertIsNone(flood(grid, 17, 10))
            blocked = grid.copy()
            blocked[3, 10] = 0
            self.assertIsNone(flood(blocked, 17, 11))

    def test_backend_parity(self):
        rng = np.random.default_rng(763)
        for h, w in [(7, 8), (64, 64), (99, 197), (200, 200)]:
            for i in range(10):
                grid = np.pad((rng.random((h-2, w-2)) > i/25).astype(np.uint8), 1)
                grid[1, 1:3] = 3
                grid[-2, -3:-1] = 2
                self.assertEqual(_flood(grid, w, h*w), _python_flood(grid, w, h*w))
