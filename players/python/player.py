#!/usr/bin/env python3
import sys

from proboj.bot import PlayerBot
from proboj.turns import *  # noqa
from proboj.types import *  # noqa

from random import randint


class TestPlayer(PlayerBot):
    def init(self) -> BotClass:
        self.log("Nepouzivame print.")
        # vratte classu vasho bota
        return BotClass.SHOOTER_BOT

    def turn(self) -> Turn:
        turn = Turn()

        # shoot at (0, 0)
        shoot_target = Point(0, 0)
        turn.shoot(shoot_target)

        # move in random direction (ignored if both deltas are nonzero)
        position = self.world.my_bot.position
        delta = Point(randint(-1, 1), randint(-1, 1))
        next_pos = position + delta
        turn.move(next_pos)

        # ping at (0, 0) with value 1
        turn.ping(Point(0, 0), 1)

        # Local-only debug drawings (NOOP on the real server)
        self.debug_draw_dot(next_pos, 0x00e5ff)
        self.debug_draw_line(position, shoot_target, 0xff9500)

        return turn


if __name__ == '__main__':
    player = TestPlayer()
    player.run(sys.stdin)
