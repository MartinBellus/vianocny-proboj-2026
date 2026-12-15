from typing import Optional

from proboj.types import Point


class TurnItem:
    def marshal(self) -> str:
        raise NotImplementedError


class MoveTurn(TurnItem):
    def __init__(self, to: Point):
        self.to = to

    def marshal(self) -> str:
        return f"MOVE {self.to.x} {self.to.y}"


class ShootTurn(TurnItem):
    def __init__(self, at: Point):
        self.at = at

    def marshal(self) -> str:
        return f"SHOOT {self.at.x} {self.at.y}"


class PingTurn(TurnItem):
    def __init__(self, at: Point, value: int):
        self.at = at
        self.value = value

    def marshal(self) -> str:
        return f"PING {self.at.x} {self.at.y} {self.value}"


class Turn:
    def __init__(self, *args: TurnItem):
        self.move_turn: Optional[MoveTurn] = None
        self.shoot_turn: Optional[ShootTurn] = None
        self.ping_turn: Optional[PingTurn] = None
        for arg in args:
            if not isinstance(arg, TurnItem):
                raise ValueError("Turn must be one of the TurnItems.")
            if isinstance(arg, MoveTurn) and self.move_turn is None:
                self.move_turn = arg
            elif isinstance(arg, ShootTurn) and self.shoot_turn is None:
                self.shoot_turn = arg
            elif isinstance(arg, PingTurn) and self.ping_turn is None:
                self.ping_turn = arg

    def move(self, position: Point) -> "Turn":
        self.move_turn = MoveTurn(position)
        return self

    def shoot(self, position: Point) -> "Turn":
        self.shoot_turn = ShootTurn(position)
        return self

    def ping(self, position: Point, value: int) -> "Turn":
        self.ping_turn = PingTurn(position, value)
        return self

    def marshal(self) -> str:
        lines = []
        if self.move_turn is not None:
            lines.append(self.move_turn.marshal())
        if self.shoot_turn is not None:
            lines.append(self.shoot_turn.marshal())
        if self.ping_turn is not None:
            lines.append(self.ping_turn.marshal())
        return "\n".join(lines)
