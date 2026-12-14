#!/usr/bin/env python3
import sys

from proboj.bot import PlayerBot
from proboj.turns import *  # noqa
from proboj.types import *  # noqa

from random import randint


class TestPlayer(PlayerBot):
    def init(self):
        self.log("Nepouzivame print.")

    def turn(self) -> Turn:
        # shoot at (0,0)
        shoot_target = Point(0, 0)
        shoot_turn = ShootTurn(shoot_target)

        # move in random direction
        # ignored if both deltas are nonzero
        position = self.world.my_bot.position
        delta = Point(randint(-1, 1), randint(-1, 1))
        next_pos = position + delta
        move_turn = MoveTurn(next_pos)

        # Ping at (0, 0) with value 1
        ping_turn = PingTurn(Point(0, 0), 1)

        # Local-only debug drawings (NOOP on the real server)
        self.debug_draw_dot(next_pos, "#00e5ff")
        self.debug_draw_line(position, shoot_target, "#ff9500")

        # construct a Turn from all the Turn types
        turn = Turn(shoot_turn, move_turn, ping_turn)
        return turn


if __name__ == '__main__':
    player = TestPlayer()
    player.run(sys.stdin)
