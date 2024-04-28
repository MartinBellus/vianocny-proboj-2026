from proboj.types import Map, MyBot, Point, Bullet, Ping, SpawnPoint, Zone, Bot


class World:
    def __init__(self):
        self.map: Map|None = None
        self.my_bot: MyBot|None = None
        self.my_bot_id: int|None = None
        self.my_team_id: int|None = None
        self.visible_points: list[Point] = []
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
