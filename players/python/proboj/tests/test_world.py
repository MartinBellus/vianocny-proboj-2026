import contextlib
import io
import unittest

from proboj.bot import PlayerBot
from proboj.types import Point, Tile, Map, OtherBot, MyBot, BotClass
from proboj.world import World
from proboj.static import BOT_CLASS_STATS


class _DummyBot(PlayerBot):
    def init(self):
        return BotClass.SHOOTER_BOT

    def turn(self):
        raise NotImplementedError


class TestWorld(unittest.TestCase):
    def test_can_walk(self):
        n = m = 8
        map = Map(n, m, [[Tile.EMPTY]*m]*n)

        # generate sample world object with visible bots
        visible_bots = []

        for i in range(1, 2):
            bot = OtherBot(Point(i, i), BotClass.SHOOTER_BOT, 0,
                           BOT_CLASS_STATS[BotClass.SHOOTER_BOT])
            visible_bots.append(bot)

        my_bot = MyBot(Point(4, 4), BotClass.SHOOTER_BOT, 0, 0,
                       0, BOT_CLASS_STATS[BotClass.SHOOTER_BOT])

        world = World()
        world.map = map
        world.my_bot = my_bot
        world.visible_bots = visible_bots

        self.assertFalse(world.can_move_to(Point(2, 3)))
        self.assertTrue(world.can_move_to(Point(2, 4)))

    def test_respawn_init_without_map_preserves_map(self):
        bot = _DummyBot()

        first_init = io.StringIO(
            "INIT 0\n"
            "MAP 3\n"
            "2 2\n"
            "0 1\n"
            "2 3\n"
            "SPAWN_INFO 2\n"
            "0 1\n"
            "0 0 1\n"
            "ZONES 1\n"
            "1 1 7 20\n"
            ".\n"
        )
        with contextlib.redirect_stdout(io.StringIO()):
            bot.process_round(first_init)

        self.assertIsNotNone(bot.world.map)
        self.assertEqual(bot.world.map.width, 2)
        self.assertEqual(bot.world.map.height, 2)
        self.assertEqual(bot.world.map[Point(1, 0)], Tile.WALL)

        respawn_init = io.StringIO(
            "INIT 12\n"
            "SPAWN_INFO 2\n"
            "0 1\n"
            "0 0 1\n"
            "ZONES 1\n"
            "1 1 7 20\n"
            ".\n"
        )
        with contextlib.redirect_stdout(io.StringIO()):
            bot.process_round(respawn_init)

        self.assertEqual(bot.round, 12)
        self.assertIsNotNone(bot.world.map)
        self.assertEqual(bot.world.map.width, 2)
        self.assertEqual(bot.world.map.height, 2)
        self.assertEqual(bot.world.map[Point(1, 0)], Tile.WALL)

    def test_run_exits_cleanly_on_eof(self):
        bot = _DummyBot()
        stream = io.StringIO(
            "INIT 0\n"
            "MAP 3\n"
            "2 2\n"
            "0 1\n"
            "2 3\n"
            "SPAWN_INFO 2\n"
            "0 1\n"
            "0 0 1\n"
            "ZONES 1\n"
            "1 1 7 20\n"
            ".\n"
        )
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            bot.run(stream)

        self.assertEqual(out.getvalue(), "1\n.\n")
        self.assertEqual(len(bot.world.spawn_points), 1)
