import unittest

from proboj.types import Map, Tile, Point


class TestMap(unittest.TestCase):
    def test_map_access(self):
        map = Map(2, 2, [[Tile.EMPTY, Tile.EMPTY], [Tile.SPAWN, Tile.ZONE]])

        self.assertEqual(map[Point(1, 1)], Tile.ZONE)
        self.assertEqual(map[(1, 1)], Tile.ZONE)
        self.assertEqual(map[1], [Tile.SPAWN, Tile.ZONE])

        error_cases = [(1,2,3), (1,), (1, "45"), "test"]
        for case in error_cases:
            with self.assertRaises(TypeError):
                _ = map[case]


class TestPoints(unittest.TestCase):
    def test_add(self):
        a = Point(1, 2)
        b = Point(3, 4)

        self.assertEqual(a + b, Point(4, 6))

        with self.assertRaises(TypeError):
            _ = a + "ada"

    def test_sub(self):
        a = Point(1, 2)
        b = Point(3, 4)

        self.assertEqual(a - b, Point(-2, -2))

        with self.assertRaises(TypeError):
            _ = a - "ada"

    def test_dot(self):
        a = Point(1, 2)
        b = Point(3, 4)

        self.assertEqual(a.dot(b), 3+8)

        with self.assertRaises(TypeError):
            a.dot("ad")

    def test_eq(self):
        a = Point(1, 2)
        b = Point(1, 2)
        c = Point(4, 5)

        self.assertTrue(a == b)
        self.assertFalse(a == c)

        with self.assertRaises(TypeError):
            _ = a == "b"
