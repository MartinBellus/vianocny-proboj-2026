from typing import TextIO

from proboj.communication import ParseError
from proboj.communication.block_registry import registry, Block
from proboj.types import Tile, Point, Bullet, Ping, SpawnPoint, Zone, Map, MyBot, Bot, Vec2D, BotClass, BulletType
from proboj.world import World
from proboj.static import BOT_CLASS_STATS


@registry.register("MAP")
class MapBlock(Block):
    def read(self, lines: int, reader: TextIO):
        try:
            self.width, self.height = map(int, reader.readline().split())
        except ValueError as e:
            raise ParseError(f"MAP block got invalid data: {e}")

        self.map = []

        if lines != self.height + 1:
            raise ParseError(f"MAP block expected {self.height + 1} lines, got {lines}")

        for _ in range(self.height):
            try:
                row = list(map(lambda x: Tile(int(x)), reader.readline().split()))
            except ValueError as e:
                raise ParseError(f"MAP block got invalid data: {e}")

            if len(row) != self.width:
                raise ParseError(
                    f"MAP block expected {self.width} tiles, got {len(row)}")

            self.map.append(row)

    def store(self, state: World):
        state.map = Map(self.width, self.height, self.map)


@registry.register("MY_BOT")
class MyBotBlock(Block):
    def read(self, lines: int, reader: TextIO):
        if lines != 3:
            raise ParseError(f"MY_BOT block expected 3 lines, got {lines}")

        try:
            x, y, class_id, self.team_id = map(int,
                                                              reader.readline().split())
            self.position = Point(x,y)
            self.hp = int(reader.readline())
            self.remaining_shoot_cooldown = int(reader.readline())
            try:
                self.class_id = BotClass(class_id)
            except ValueError as e:
                self.class_id = BotClass.UNKNOWN
            
            self.stats = BOT_CLASS_STATS[self.class_id] 
        except ValueError as e:
            raise ParseError(f"MY_BOT block got invalid data: {e}")

    def store(self, state: World):
        state.my_bot = MyBot(self.position, self.class_id, self.team_id, self.hp, self.remaining_shoot_cooldown, self.stats)


@registry.register("VISIBLE_POINTS")
class VisiblePointsBlock(Block):
    def read(self, lines: int, reader: TextIO):
        self.points = []

        for _ in range(lines):
            try:
                x, y = map(int, reader.readline().split())
            except ValueError as e:
                raise ParseError(f"VISIBLE_POINTS block got invalid data: {e}")

            self.points.append(Point(x, y))

    def store(self, state: World):
        state.visible_points = self.points


@registry.register("VISIBLE_BOTS")
class VisibleBotsBlock(Block):
    def read(self, lines: int, reader: TextIO):
        self.bots = []

        for _ in range(lines):
            try:
                x, y, class_id, team_id = map(int, reader.readline().split())
            except ValueError as e:
                raise ParseError(f"VISIBLE_BOTS block got invalid data: {e}")
            
            try:
                class_id = BotClass(class_id)
            except ValueError as e:
                class_id = BotClass.UNKNOWN
            
            stats = BOT_CLASS_STATS[class_id]

            self.bots.append(Bot(Point(x, y), class_id, team_id, stats))

    def store(self, state: World):
        state.visible_bots = self.bots


@registry.register("VISIBLE_BULLETS")
class VisibleBulletsBlock(Block):
    def read(self, lines: int, reader: TextIO):
        self.bullets = []

        for _ in range(lines):
            try:
                cur_x, cur_y, dir_x, dir_y, target_x, target_y, speed, ttl, damage, bullet_type, team_id = reader.readline().split()
                current = Vec2D(float(cur_x), float(cur_y))
                direction = Point(int(dir_x), int(dir_y))
                target = Point(int(target_x), int(target_y))
                speed = float(speed)
                ttl = int(ttl)
                damage = float(damage)
                bullet_type = int(bullet_type)
                try:
                    bullet_type = BulletType(bullet_type)
                except ValueError as e:
                    bullet_type = BulletType.UNKNOWN
                team_id = int(team_id)

                self.bullets.append(Bullet(current, direction, target, speed, ttl, damage, bullet_type, team_id))
            except ValueError as e:
                raise ParseError(f"VISIBLE_BULLETS block got invalid data: {e}")

    def store(self, state: World):
        state.visible_bullets = self.bullets

@registry.register("PINGS")
class PingsBlock(Block):
    def read(self, lines: int, reader: TextIO):
        self.pings = []

        for _ in range(lines):
            try:
                x, y, value, bot_id = map(int, reader.readline().split())
            except ValueError as e:
                raise ParseError(f"PINGS block got invalid data: {e}")

            self.pings.append(Ping(Point(x, y), value, bot_id))

    def store(self, state: World):
        state.pings = self.pings


@registry.register("SPAWN_INFO")
class SpawnInfoBlock(Block):
    def read(self, lines: int, reader: TextIO):
        try:
            self.bot_id, self.team_id = map(int, reader.readline().split())
        except ValueError as e:
            raise ParseError(f"SPAWN_INFO block got invalid data: {e}")

        self.spawns = []

        for _ in range(lines-1):
            try:
                x, y, team_id = map(int, reader.readline().split())
            except ValueError as e:
                raise ParseError(f"SPAWN_INFO block got invalid data: {e}")

            self.spawns.append(SpawnPoint(Point(x, y), team_id))

    def store(self, state: World):
        state.my_bot_id = self.bot_id
        state.my_team_id = self.team_id
        state.spawns = self.spawns

@registry.register("ZONES")
class ZonesBlock(Block):
    def read(self, lines: int, reader: TextIO):
        self.zones = []

        for _ in range(lines):
            try:
                x, y, radius, score = map(int, reader.readline().split())
                self.zones.append(Zone(Point(x, y), radius, score))
            except ValueError as e:
                raise ParseError(f"ZONES block got invalid data: {e}")

    def store(self, state: World):
        state.zones = self.zones
