import unittest

from proboj.types import Map, Tile, Point, Vec2D


class TestMap(unittest.TestCase):
    def test_map_access(self):
        map = Map(2, 2, [[Tile.EMPTY, Tile.EMPTY], [Tile.SPAWN, Tile.ZONE]])

        self.assertEqual(map[Point(1, 1)], Tile.ZONE)
        self.assertEqual(map[(1, 1)], Tile.ZONE)
        self.assertEqual(map[1], [Tile.SPAWN, Tile.ZONE])

        error_cases = [(1, 2, 3), (1,), (1, "45"), "test"]
        for case in error_cases:
            with self.assertRaises(TypeError):
                _ = map[case]
    
    def test_map_walkable(self):
        map = Map(2, 2, [[Tile.EMPTY, Tile.BUSH], [Tile.SPAWN, Tile.WALL]])

        self.assertTrue(map.is_walkable(Point(0, 0), 1, 1))
        self.assertFalse(map.is_walkable(Point(1, 1), 1, 1))
        self.assertFalse(map.is_walkable(Point(2, 2), 1, 1))
        self.assertFalse(map.is_walkable(Point(-1, -1), 1, 1))
        self.assertTrue(map.is_walkable(Point(1, 0), 1, 1))
        self.assertTrue(map.is_walkable(Point(0, 1), 1, 1))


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


class TestVec2D(unittest.TestCase):
    
    def test_add(self):
        a = Vec2D(1, 2)
        b = Vec2D(3.4, 4.5)
        
        self.assertEqual(a + b, Vec2D(4.4, 6.5))
    
        with self.assertRaises(TypeError):
            _ = a + "ada"
    
    def test_sub(self):
        a = Vec2D(1, 2)
        b = Vec2D(3.4, 4.5)
        
        self.assertEqual(a - b, Vec2D(-2.4, -2.5))
    
        with self.assertRaises(TypeError):
            _ = a - "ada"
    
    def test_dot(self):
        a = Vec2D(1, 2)
        b = Vec2D(3.4, 4.5)
        
        self.assertEqual(a.dot(b), 3.4+9)
    
        with self.assertRaises(TypeError):
            a.dot("ad")
    
    def test_eq(self):
        a = Vec2D(1, 2)
        b = Vec2D(1, 2)
        c = Vec2D(4, 5)
        
        self.assertTrue(a == b)
        self.assertFalse(a == c)
    
        with self.assertRaises(TypeError):
            _ = a == "b"
    
    def test_into_point(self):
        a = Vec2D(1, 2)
        
        self.assertEqual(a.into_point(), Point(1, 2))
    
    def test_length(self):
        a = Vec2D(3, 4)
        
        self.assertEqual(a.length(), 5)
    
    def test_dist2(self):
        a = Vec2D(1, 2)
        b = Vec2D(3, 4)
        
        self.assertEqual(a.dist2(b), 8)
    
        
