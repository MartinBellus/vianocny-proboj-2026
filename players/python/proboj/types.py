import enum
from dataclasses import dataclass


class Tile(enum.IntEnum):
    EMPTY = 0
    WALL = 1
    WATER = 2
    BUSH = 3
    SPAWN = 4
    ZONE = 5


@dataclass
class Point:
    x: int|float
    y: int|float

    def __add__(self, other):
        if not isinstance(other, Point):
            return NotImplemented

        return Point(self.x + other.x, self.y + other.y)

    def __sub__(self, other):
        if not isinstance(other, Point):
            return NotImplemented

        return Point(self.x - other.x, self.y - other.y)

    def __str__(self):
        return f"({self.x}, {self.y})"

    def __mul__(self, other):
        if not isinstance(other, int):
            return NotImplemented

        return Point(self.x * other, self.y * other)

    def dot(self, other):
        if not isinstance(other, Point):
            raise TypeError(f"Dot product cannot be made between Point and {type(other)}")

        return self.x * other.x + self.y * other.y

    def __eq__(self, other):
        if not isinstance(other, Point):
            raise TypeError(f"Cannot compare Point and {type(other)}")

        return self.x == other.x and self.y == other.y


@dataclass
class Bullet:
    current: Point
    direction: Point
    target: Point
    speed: float
    ttl: int
    damage: float
    type: int
    team_id: int


@dataclass
class Ping:
    position: Point
    value: int
    bot_id: int


@dataclass
class SpawnPoint:
    position: Point
    team_id: int


@dataclass
class Zone:
    center: Point
    radius: int
    score: int


@dataclass
class MyBot:
    position: Point
    class_id: int
    team_id: int
    hp: int
    shoot_cooldown: int


@dataclass
class Bot:
    position: Point
    class_id: int
    team_id: int


class Map:
    def __init__(self, width: int, height: int, data: list[list[Tile]]):
        self.width = width
        self.height = height
        self.data = data

    def __getitem__(self, item) -> list[Tile]|Tile:
        if isinstance(item, int):
            return self.data[item]

        if isinstance(item, tuple):
            if len(item) != 2:
                raise TypeError(f"Cannot index map with tuple: {item}")

            if not all([isinstance(x, int) for x in item]):
                raise TypeError(f"Cannot index map with tuple: {item}")

            return self.data[item[1]][item[0]]

        if isinstance(item, Point):
            return self.data[item.y][item.x]

        raise TypeError(f"Cannot index map with: {item}")


