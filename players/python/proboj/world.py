from proboj.types import Map, MyBot, Point, Bullet, Ping, SpawnPoint, Zone, OtherBot, TileAttribute
from proboj.helper import fov, ray_cast
from typing import Optional


class World:
    def __init__(self):
        self.map: Optional[Map] = None
        self.my_bot: Optional[MyBot] = None
        self.my_bot_id: Optional[int] = None
        self.my_team_id: Optional[int] = None
        self.visible_bullets: list[Bullet] = []
        self.visible_bots: list[OtherBot] = []
        self.pings: list[Ping] = []
        self.spawn_points: list[SpawnPoint] = []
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

        my_x0 = position.x - my_width // 2
        my_y0 = position.y - my_height // 2
        my_x1 = position.x + (my_width - 1) // 2
        my_y1 = position.y + (my_height - 1) // 2

        for bot in self.visible_bots:
            if bot.position == my_position:
                continue
            stats = bot.stats
            bx0 = bot.position.x - stats.width // 2
            by0 = bot.position.y - stats.height // 2
            bx1 = bot.position.x + (stats.width - 1) // 2
            by1 = bot.position.y + (stats.height - 1) // 2
            if my_x0 <= bx1 and my_x1 >= bx0 and my_y0 <= by1 and my_y1 >= by0:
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
