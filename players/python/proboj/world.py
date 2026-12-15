from proboj.types import Map, MyBot, Point, Bullet, Ping, SpawnPoint, Zone, Bot, TileAttribute
from proboj.helper import fov, ray_cast
from typing import Optional


class World:
    def __init__(self):
        self.map: Optional[Map] = None
        self.my_bot: Optional[MyBot] = None
        self.my_bot_id: Optional[int] = None
        self.my_team_id: Optional[int] = None
        self.visible_bullets: list[Bullet] = []
        self.visible_bots: list[Bot] = []
        self.pings: list[Ping] = []
        self.spawns: list[SpawnPoint] = []
        self.zones: list[Zone] = []

    def __str__(self):
        data = []
        for key, val in self.__dict__.items():
            if key.startswith("_"):
                continue

            data.append(f"{key}={val}")

        return f"World({', '.join(data)})"

    def can_move_to(self, position: Point) -> bool:
        """
        Checks if my bot can stand in a spot.
        Also says no if the field is blocked by another bot.
        """
        if self.map is None:
            raise ValueError("Map is not set")

        my_width = self.my_bot.stats.width
        my_height = self.my_bot.stats.height
        my_position = self.my_bot.position

        if not self.map.is_walkable(position, my_width, my_height):
            return False

        blocked = set()

        for bot in self.visible_bots:
            if bot.position == my_position:
                continue
            stats = bot.stats
            left_top = bot.position - \
                Point(stats.width // 2, stats.height // 2)
            right_bottom = bot.position + \
                Point(stats.width // 2, stats.height // 2)

            for x in range(left_top.x, right_bottom.x + 1):
                for y in range(left_top.y, right_bottom.y + 1):
                    blocked.add(Point(x, y))

        left_top = position - Point(my_width // 2, my_height // 2)
        right_bottom = position + Point(my_width // 2, my_height // 2)

        for x in range(left_top.x, right_bottom.x + 1):
            for y in range(left_top.y, right_bottom.y + 1):
                if Point(x, y) in blocked:
                    return False

        return True
    
    def is_visible(self, position: Point) -> bool:
        """
        Checks if a player can see a tile
        """
        return ray_cast(
            self.my_bot.position,
            position,
            self.map,
            TileAttribute.BLOCKS_VISION,
            max_range=self.my_bot.stats.vision_range,
        )

    def get_visible(self, in_bounds_only: bool = True) -> list[Point]:
        """
        Returns all tiles visible to my bot within its vision range.
        """
        return fov(
            self.my_bot.position,
            self.my_bot.stats.vision_range,
            self.map,
            TileAttribute.BLOCKS_VISION,
            in_bounds_only=in_bounds_only,
        )
