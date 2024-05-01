import sys
import warnings
from typing import TextIO

from proboj.communication import ParseError
from proboj.communication.block_registry import registry
from proboj.turns import Turn
from proboj.world import World
from proboj.communication import blocks  # noqa


class PlayerBot:
    def __init__(self):
        self.world = World()
        self.round = -1

    def process_round(self, reader: TextIO):
        message, round = reader.readline().split()
        try:
            self.round = int(round)
        except ValueError as e:
            raise ParseError(f"Failed to parse round number: {e}")

        while True:
            block = registry.read_block(reader)
            if block is None:
                break

            block.store(self.world)

        if message == "INIT":
            cls = self.init()
            if cls is None:
                cls = blocks.BotClass.SHOOTER_BOT
            cls = int(cls)
            print(f"{cls}\n.", flush = True)
        elif message == "TURN":
            turn = self.turn()
            if not isinstance(turn, Turn):
                warnings.warn("turn() did not return a valid turn!")
                turn = Turn()

            print(turn.marshal())
            print(".", flush = True)
        else:
            raise ParseError(f"Unknown round type: {message}")

    def run(self, reader: TextIO):
        while True:
            self.process_round(reader)

    def log(self, *args, **kwargs):
        kwargs["file"] = sys.stderr
        print(*args, **kwargs)

    def init(self):
        raise NotImplementedError

    def turn(self) -> Turn:
        raise NotImplementedError
