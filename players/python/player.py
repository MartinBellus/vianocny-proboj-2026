#!/bin/env python3
import sys

from proboj.bot import PlayerBot
from proboj.turns import *  # noqa
from proboj.types import *  # noqa

from random import randint


class TestPlayer(PlayerBot):
    def init(self):
        self.log("Nepouzivame print.")

    def turn(self) -> Turn:
        shoot_turn = ShootTurn(Point(0, 0))

        position = self.world.my_bot.position
        delta = Point(randint(-1, 1), randint(-1, 1))
        move_turn = MoveTurn(position + delta)

        ping_turn = PingTurn(Point(0, 0), 1)

        turn = Turn(shoot_turn, move_turn, ping_turn)
        return turn


if __name__ == '__main__':
    player = TestPlayer()
    player.run(sys.stdin)
