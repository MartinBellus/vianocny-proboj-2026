#!/bin/env python3
import sys

from proboj.bot import Bot
from proboj.turns import * # noqa
from proboj.types import * # noqa


class TestPlayer(Bot):
    def init(self):
        self.log("Nepouzivame print.")

    def turn(self) -> Turn:
        pass


if __name__ == '__main__':
    player = TestPlayer()
    player.run(sys.stdin)
