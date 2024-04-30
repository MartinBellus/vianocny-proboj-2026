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
        self.items = []
        for arg in args:
            if not isinstance(arg, TurnItem):
                raise ValueError("Turn must be one of the TurnItems.")
            self.items.append(arg)

    def marshal(self) -> str:
        return "\n".join([x.marshal() for x in self.items])
