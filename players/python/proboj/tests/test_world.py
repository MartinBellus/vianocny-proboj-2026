import unittest

from proboj.types import Point, Vec2D, Tile, Map, Bot, MyBot, BotClass, BotClassStats
from proboj.world import World
from proboj.static import BOT_CLASS_STATS


class TestWorld(unittest.TestCase):
    def test_can_walk(self):
        n = m = 8
        map = Map(n, m, [[Tile.EMPTY]*m]*n)

        # generate sample world object with visible bots
        visible_bots = []

        for i in range(1, 2):
            bot = Bot(Point(i, i), BotClass.SHOOTER_BOT, 0,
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
