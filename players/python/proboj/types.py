import enum
from dataclasses import dataclass, field
from typing import Union


class Tile(enum.IntEnum):
    """
    Types of tiles on the map
    """
    EMPTY = 0
    WALL = 1
    WATER = 2
    BUSH = 3
    SPAWN = 4
    ZONE = 5

class BotClass(enum.IntEnum):
    """
    Classes of bots
    """
    UNKNOWN = 0
    SHOOTER_BOT = 1
    HEALER_BOT = 2
    BOMBER_BOT = 3
    MINER_BOT = 4

class BulletType(enum.IntEnum):
    """
    Types of bullets
    """
    UNKNOWN = 0
    BASIC_BULLET = 1
    BOMB_BULLET = 2

class TileAttribute(enum.IntEnum):
    """
    Talks about the properties of a tile type
    """
    BLOCKS_VISION = 1
    BLOCKS_MOVEMENT = 2
    BLOCKS_BULLETS = 4
    CONCEAL_BOTS = 8
    

TILE_ATTRIBUTES = {
    Tile.EMPTY: 0,
    Tile.WALL: TileAttribute.BLOCKS_VISION | TileAttribute.BLOCKS_MOVEMENT | TileAttribute.BLOCKS_BULLETS,
    Tile.WATER: TileAttribute.BLOCKS_MOVEMENT,
    Tile.BUSH: TileAttribute.CONCEAL_BOTS,
    Tile.SPAWN: 0,
    Tile.ZONE: 0,
}

_BLOCKS_MOVEMENT = int(TileAttribute.BLOCKS_MOVEMENT)

@dataclass
class Point:
    """
    Represents an integral point in 2D space
    Primarily for grid positions on the map
    """
    x: int
    y: int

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
        return Point(round(self.x * other), round(self.y * other))
    
    def __truediv__(self, other):
        return Point(round(self.x / other), round(self.y / other))

    def dot(self, other):
        if not isinstance(other, Point):
            raise TypeError(f"Dot product cannot be made between Point and {type(other)}")

        return self.x * other.x + self.y * other.y

    def __eq__(self, other):
        if not isinstance(other, Point):
            return NotImplemented

        return self.x == other.x and self.y == other.y

    def dist2(self, other=None):
        if other is None:
            other = Point(0, 0)

        return (self.x - other.x) ** 2 + (self.y - other.y) ** 2
    
    def euclidean_dist(self, other=None):
        return self.dist2(other) ** 0.5
    
    def manhattan_dist(self, other=None):
        if other is None:
            other = Point(0, 0)

        return abs(self.x - other.x) + abs(self.y - other.y)
    
    def orthogonal(self):
        return Point(self.y, -self.x)
    
    def into_vec2d(self):
        return Vec2D(self.x, self.y)
    
    def __hash__(self):
        return hash((self.x, self.y))

    
@dataclass
class Vec2D:
    """
    Represents an float-coordinate point in 2D space
    """
    x: float
    y: float

    def __add__(self, other):
        if not isinstance(other, Vec2D):
            return NotImplemented

        return Vec2D(self.x + other.x, self.y + other.y)

    def __sub__(self, other):
        if not isinstance(other, Vec2D):
            return NotImplemented

        return Vec2D(self.x - other.x, self.y - other.y)

    def __str__(self):
        return f"({self.x}, {self.y})"

    def __mul__(self, other):
        return Vec2D(self.x * other, self.y * other)

    def __truediv__(self, other):
        return Vec2D(self.x / other, self.y / other)

    def dot(self, other):
        if not isinstance(other, Vec2D):
            raise TypeError(f"Dot product cannot be made between Vec2D and {type(other)}")

        return self.x * other.x + self.y * other.y

    def __eq__(self, other):
        if not isinstance(other, Vec2D):
            return NotImplemented

        return self.x == other.x and self.y == other.y

    def dist2(self, other=None):
        if other is None:
            other = Vec2D(0, 0)

        return (self.x - other.x) ** 2 + (self.y - other.y) ** 2
    
    def length(self, other=None):
        return self.dist2(other) ** 0.5

    def normalize(self):
        length = self.length()
        if length > 0.0:
            return self / length
        return Vec2D(0.0, 0.0)
     
    def into_point(self):
        return Point(round(self.x), round(self.y))
    
    def __hash__(self):
        return hash((self.x, self.y))

@dataclass
class BotClassStats:
    """
    Contains stats of a bot of a certain class
    """
    width: int
    height: int
    vision_range: int
    max_hp: int
    shoot_cooldown: int
    bullet_speed: int
    bullet_damage: float
    bullet_ttl: int
    bush_vision_range: int = 7
    respawn_time: int = 8

@dataclass
class Bullet:
    """
    Represents a flying bullet
    """
    position: Vec2D
    reduced_direction: Point
    target: Point
    speed: float
    ttl: int
    damage: float
    bullet_type: BulletType
    team_id: int
    direction: Vec2D = field(init=False)

    def __post_init__(self):
        self.direction = self.reduced_direction.into_vec2d().normalize() * self.speed


@dataclass
class BombExplosion:
    """
    Predicted detonation info for a BombBullet
    """
    center: Point
    turns_left: int
    squares: list[Point]


@dataclass
class Ping:
    """
    Represents a ping on the map
    """
    position: Point
    value: int
    bot_id: int


@dataclass
class SpawnPoint:
    """
    Represents a spawn point on the map
    """
    position: Point
    team_id: int


@dataclass
class Zone:
    """
    Represents a zone on the map
    score: number of points per tick
    """
    center: Point
    radius: int
    score: int


@dataclass
class MyBot:
    """
    Contains information about this bot
    """
    position: Point
    bot_class: BotClass
    team_id: int
    hp: int
    shoot_cooldown: int
    stats: BotClassStats


@dataclass
class OtherBot:
    """
    Contains information about another visible bot
    """
    position: Point
    bot_class: BotClass
    team_id: int
    stats: BotClassStats
    
    

class Map:
    def __init__(self, width: int, height: int, data: list[list[Tile]]):
        self.width = width
        self.height = height
        self.data = data
        self._attr_bytes = self._build_attr_bytes()

    def _build_attr_bytes(self) -> bytes:
        attrs = TILE_ATTRIBUTES
        return bytes(attrs[tile] for row in self.data for tile in row)

    def rebuild_cache(self) -> None:
        """Rebuild the flat tile attribute cache after mutating `data`."""
        self._attr_bytes = self._build_attr_bytes()

    def __getitem__(self, item) -> Union[list[Tile], Tile]:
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

    def get_attributes(self, point: Point):
        return TILE_ATTRIBUTES[self[point]]

    def is_inside(self, position: Point):
        return 0 <= position.x < self.width and 0 <= position.y < self.height

    def blocks_vision(self, point: Point) -> bool:
        if not self.is_inside(point):
            return True
        return bool(self._attr_bytes[point.y * self.width + point.x] & TileAttribute.BLOCKS_VISION)

    def blocks_movement(self, point: Point) -> bool:
        if not self.is_inside(point):
            return True
        return bool(self._attr_bytes[point.y * self.width + point.x] & TileAttribute.BLOCKS_MOVEMENT)

    def blocks_bullets(self, point: Point) -> bool:
        if not self.is_inside(point):
            return True
        return bool(self._attr_bytes[point.y * self.width + point.x] & TileAttribute.BLOCKS_BULLETS)

    def conceals_bots(self, point: Point) -> bool:
        if not self.is_inside(point):
            return False
        return bool(self._attr_bytes[point.y * self.width + point.x] & TileAttribute.CONCEAL_BOTS)

    def is_walkable(self, position: Point, bot_width: int, bot_height: int) -> bool:
        """
        Checks if a bot can fit in a spot (doesn't consider points blocked by bots)
        """
        x0 = position.x - bot_width // 2
        y0 = position.y - bot_height // 2
        x1 = position.x + (bot_width - 1) // 2
        y1 = position.y + (bot_height - 1) // 2

        if x0 < 0 or y0 < 0 or x1 >= self.width or y1 >= self.height or x0 > x1 or y0 > y1:
            return False

        attrs = self._attr_bytes
        width = self.width
        block_mask = _BLOCKS_MOVEMENT
        end_x = x1 + 1
        for row in range(y0 * width, (y1 + 1) * width, width):
            for attr in attrs[row + x0 : row + end_x]:
                if attr & block_mask:
                    return False

        return True
    
