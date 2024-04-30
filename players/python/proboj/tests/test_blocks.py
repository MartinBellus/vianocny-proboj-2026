import io
import unittest

from proboj.communication.blocks import MapBlock, MyBotBlock, \
    VisiblePointsBlock, VisibleBulletsBlock, PingsBlock, SpawnInfoBlock, ZonesBlock, \
    VisibleBotsBlock
from proboj.communication import ParseError
from proboj.types import Tile, Point, Bullet, Ping, SpawnPoint, Zone, Bot, Vec2D, BotClass, BulletType, BotClassStats


class TestMapBlock(unittest.TestCase):
    def test_ok(self):
        data = io.StringIO("\n".join(["4 3", "0 1 2 3", "4 5 0 0", "0 0 0 0"]))

        block = MapBlock()
        block.read(4, data)

        self.assertEqual(block.width, 4)
        self.assertEqual(block.height, 3)

        self.assertEqual(block.map, [
            [Tile.EMPTY, Tile.WALL, Tile.WATER, Tile.BUSH],
            [Tile.SPAWN, Tile.ZONE, Tile.EMPTY, Tile.EMPTY],
            [Tile.EMPTY, Tile.EMPTY, Tile.EMPTY, Tile.EMPTY],
        ])

    def test_bad_lines(self):
        data = io.StringIO(
            "\n".join(["4 3", "0 1 2 3", "4 5 0 0", "0 0 0 0", "0 0 0 0"]))

        block = MapBlock()
        with self.assertRaises(ParseError):
            block.read(5, data)

        data = io.StringIO("\n".join(["4"]))

        block = MapBlock()
        with self.assertRaises(ParseError):
            block.read(1, data)

    def test_bad_row(self):
        data = io.StringIO(
            "\n".join(["4 3", "0 1 2 3", "4 5 0 0 5", "0 0 0 0"]))

        block = MapBlock()
        with self.assertRaises(ParseError):
            block.read(4, data)

    def test_bad_tile(self):
        data = io.StringIO(
            "\n".join(["4 3", "0 1 2 3", "4 70 0 0", "0 0 0 0"]))

        block = MapBlock()
        with self.assertRaises(ParseError):
            block.read(4, data)


class TestMyBotBlock(unittest.TestCase):
    def test_ok(self):
        data = io.StringIO("\n".join(["0 1 1 3", "50", "10"]))

        block = MyBotBlock()
        block.read(3, data)

        self.assertEqual(block.position, Point(0, 1))
        self.assertEqual(block.class_id, BotClass.SHOOTER_BOT)
        self.assertEqual(block.team_id, 3)

        self.assertEqual(block.hp, 50)
        self.assertEqual(block.remaining_shoot_cooldown, 10)

    def test_ok(self):
        data = io.StringIO("\n".join(["0 1 6 3", "50", "10"]))

        block = MyBotBlock()
        block.read(3, data)

        self.assertEqual(block.position, Point(0, 1))
        self.assertEqual(block.class_id, BotClass.UNKNOWN)
        self.assertEqual(block.team_id, 3)

        self.assertEqual(block.hp, 50)
        self.assertEqual(block.remaining_shoot_cooldown, 10)

    def test_bad_data(self):
        inputs = [
            ["0 1 2 3", "50", "10", "45"],
            ["0 1 2 3 10", "50", "10"],
            ["0 1 2 3", "50 5", "10"],
            ["0 1 2 3", "50", "10 4"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = MyBotBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestVisiblePointsBlock(unittest.TestCase):
    def test_ok(self):
        data = io.StringIO("\n".join(["10 50", "20 30"]))

        block = VisiblePointsBlock()
        block.read(2, data)

        self.assertEqual(len(block.points), 2)
        self.assertEqual(block.points[0], Point(10, 50))
        self.assertEqual(block.points[1], Point(20, 30))

    def test_bad_data(self):
        inputs = [
            ["10", "20 30"],
            ["10 50", "20 30 45"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = VisiblePointsBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestVisibleBulletsBlock(unittest.TestCase):
    def test_ok(self):
        input_data = [
            # cur_x cur_y dir_x dir_y target_x target_y speed ttl damage bullet_type team_id
            "2.3 3.4 0 1 5 6 7 8 9 1 11",
        ]

        block = VisibleBulletsBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.bullets), len(input_data))
        self.assertEqual(block.bullets[0], Bullet(Vec2D(2.3, 3.4), Point(
            0, 1), Point(5, 6), 7, 8, 9, BulletType.BASIC_BULLET, 11))

    def test_unknown_bullet_type(self):
        input_data = [
            # cur_x cur_y dir_x dir_y target_x target_y speed ttl damage bullet_type team_id
            "2.3 3.4 0 1 5 6 7 8 9 10 11",
        ]

        block = VisibleBulletsBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.bullets), len(input_data))
        self.assertEqual(block.bullets[0], Bullet(Vec2D(2.3, 3.4), Point(
            0, 1), Point(5, 6), 7, 8, 9, BulletType.UNKNOWN, 11))

    def test_bad_data(self):
        inputs = [
            ["0.1 2.3 3 4 5 6 7 8 9 10 11 55"],
            ["0 1 2 3 5 6 7 8 9 10"],
            ["0.5 1 2.3 3.4 5 6 7 8 9 10 11"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = VisibleBulletsBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestPingsBlocks(unittest.TestCase):
    def test_ok(self):
        input_data = [
            "0 1 2 3",
        ]

        block = PingsBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.pings), len(input_data))
        self.assertEqual(block.pings[0], Ping(Point(0, 1), 2, 3))

    def test_bad_data(self):
        inputs = [
            ["0 1 2"],
            ["0 1 2 3 4"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = PingsBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestVisibleBotsBlocks(unittest.TestCase):
    def test_ok(self):
        input_data = [
            "0 1 2 3",
        ]

        block = VisibleBotsBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.bots), len(input_data))
        self.assertEqual(block.bots[0], Bot(Point(0, 1), BotClass.UNKNOWN, 3, BotClassStats(0, 0, 0, 0, 0, 0, 0, 0)))

    def test_bad_data(self):
        inputs = [
            ["0 1 2"],
            ["0 1 2 3 4"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = VisibleBotsBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestSpawnInfoBlocks(unittest.TestCase):
    def test_ok(self):
        input_data = [
            "0 1",
            "2 3 4",
            "5 6 7",
        ]

        block = SpawnInfoBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.spawns), len(input_data) - 1)
        self.assertEqual(block.bot_id, 0)
        self.assertEqual(block.team_id, 1)
        self.assertEqual(block.spawns[0], SpawnPoint(Point(2, 3), 4))
        self.assertEqual(block.spawns[1], SpawnPoint(Point(5, 6), 7))

    def test_bad_data(self):
        inputs = [
            ["0"],
            ["0 1", "1 2"],
            ["0 1", "1 2 4 3"],
            ["0 1 5", "1 2 4 3"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = SpawnInfoBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)


class TestZonesBlocks(unittest.TestCase):
    def test_ok(self):
        input_data = [
            "0 1 2 3",
            "4 5 6 7"
        ]

        block = ZonesBlock()
        block.read(len(input_data), io.StringIO("\n".join(input_data)))

        self.assertEqual(len(block.zones), len(input_data))
        self.assertEqual(block.zones[0], Zone(Point(0, 1), 2, 3))
        self.assertEqual(block.zones[1], Zone(Point(4, 5), 6, 7))

    def test_bad_data(self):
        inputs = [
            ["0 1 2"],
            ["0 1 2 3 4"],
        ]

        for inp in inputs:
            data = io.StringIO("\n".join(inp))
            block = ZonesBlock()
            with self.assertRaises(ParseError):
                block.read(len(inp), data)
