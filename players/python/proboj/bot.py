import sys
import warnings
from typing import Optional, TextIO, Union

from proboj.communication import ParseError
from proboj.communication.block_registry import registry
from proboj.turns import Turn
from proboj.types import Point, Vec2D
from proboj.world import World
from proboj.communication import blocks  # noqa

_active_bot: Optional["PlayerBot"] = None


def debug_draw_dot(pos: Union[Point, Vec2D], color: int = 0xff0000):
    if _active_bot is None:
        return
    _active_bot.debug_draw_dot(pos, color)


def debug_draw_line(start: Union[Point, Vec2D], end: Union[Point, Vec2D], color: int = 0xff0000):
    if _active_bot is None:
        return
    _active_bot.debug_draw_line(start, end, color)


class PlayerBot:
    def __init__(self):
        self.world = World()
        self.round = -1
        self._debug_draws: list[str] = []

    def process_round(self, reader: TextIO) -> bool:
        global _active_bot
        _active_bot = self

        while True:
            line = reader.readline()
            if not line:
                return False
            parts = line.split()
            if parts:
                break

        if len(parts) != 2:
            raise ParseError(f"Failed to parse round header: {line.strip()!r}")
        message, round_str = parts
        try:
            self.round = int(round_str)
        except ValueError as e:
            raise ParseError(f"Failed to parse round number: {e}")

        while True:
            block = registry.read_block(reader)
            if block is None:
                break

            block.store(self.world)

        if message == "INIT":
            self._debug_draws.clear()
            cls = self.init()
            if cls is None:
                cls = blocks.BotClass.SHOOTER_BOT
            cls = int(cls)
            print(f"{cls}\n.", flush=True)
        elif message == "TURN":
            self._debug_draws.clear()
            turn = self.turn()
            if not isinstance(turn, Turn):
                warnings.warn("turn() did not return a valid turn!")
                turn = Turn()

            marshalled = turn.marshal()
            if marshalled:
                print(marshalled)
            if self._debug_draws:
                print("\n".join(self._debug_draws))
                self._debug_draws.clear()
            print(".", flush=True)
        else:
            raise ParseError(f"Unknown round type: {message}")

        return True

    def run(self, reader: TextIO = sys.stdin):
        while self.process_round(reader):
            pass

    def debug_draw_dot(self, pos: Union[Point, Vec2D], color: int = 0xff0000):
        self._debug_draws.append(f"DEBUG_DOT {pos.x} {pos.y} {int(color) & 0xFFFFFF}")

    def debug_draw_line(self, start: Union[Point, Vec2D], end: Union[Point, Vec2D], color: int = 0xff0000):
        self._debug_draws.append(f"DEBUG_LINE {start.x} {start.y} {end.x} {end.y} {int(color) & 0xFFFFFF}")

    def log(self, *args, **kwargs):
        kwargs["file"] = sys.stderr
        print(*args, **kwargs)

    def init(self):
        raise NotImplementedError

    def turn(self) -> Turn:
        raise NotImplementedError
