import math
import random
import unittest

from proboj.helper import (
    fov,
    get_hit_square,
    get_hit_squares,
    get_squares,
    predict_bomb,
    ray_cast,
)
from proboj.static import BOT_CLASS_STATS
from proboj.types import (
    BotClass,
    Bullet,
    BulletType,
    Map,
    MyBot,
    Point,
    Tile,
    TileAttribute,
    Vec2D,
)
from proboj.world import World


def _make_random_map(width: int, height: int, seed: int, wall_prob: float = 0.22) -> Map:
    rng = random.Random(seed)
    tiles = []
    for _ in range(height):
        row = []
        for _ in range(width):
            r = rng.random()
            if r < wall_prob:
                row.append(Tile.WALL)
            elif r < wall_prob + 0.08:
                row.append(Tile.WATER)
            elif r < wall_prob + 0.16:
                row.append(Tile.BUSH)
            else:
                row.append(Tile.EMPTY)
        tiles.append(row)
    return Map(width, height, tiles)


class TestRaymarching(unittest.TestCase):
    def test_get_squares_basic(self):
        self.assertEqual(get_squares(Point(3, 4), Point(3, 4)), [Point(3, 4)])
        self.assertEqual(
            get_squares(Point(0, 0), Point(2, 0)),
            [Point(0, 0), Point(1, 0), Point(2, 0)],
        )
        self.assertEqual(
            get_squares(Point(0, 0), Point(0, -2)),
            [Point(0, 0), Point(0, -1), Point(0, -2)],
        )
        self.assertEqual(
            get_squares(Point(0, 0), Point(2, 2)),
            [Point(0, 0), Point(1, 1), Point(2, 2)],
        )

    def test_ray_cast_diagonal_skips_corner_wall(self):
        game_map = Map(
            3,
            3,
            [
                [Tile.EMPTY, Tile.WALL, Tile.EMPTY],
                [Tile.WALL, Tile.EMPTY, Tile.WALL],
                [Tile.EMPTY, Tile.WALL, Tile.EMPTY],
            ],
        )
        self.assertTrue(ray_cast(Point(0, 0), Point(2, 2), game_map, TileAttribute.BLOCKS_VISION))
        self.assertTrue(
            ray_cast(Point(0, 0), Point(2, 2), game_map, lambda p, m: m.blocks_vision(p))
        )

    def test_ray_cast_blocking_semantics(self):
        game_map = Map(5, 1, [[Tile.EMPTY, Tile.EMPTY, Tile.WALL, Tile.EMPTY, Tile.EMPTY]])
        self.assertTrue(ray_cast(Point(0, 0), Point(1, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertTrue(ray_cast(Point(0, 0), Point(2, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertFalse(ray_cast(Point(0, 0), Point(3, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertTrue(ray_cast(Point(2, 0), Point(2, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertFalse(ray_cast(Point(2, 0), Point(3, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertTrue(ray_cast(Point(0, 0), Point(4, 0), game_map, 0))
        self.assertFalse(ray_cast(Point(0, 0), Point(-2, 0), game_map, TileAttribute.BLOCKS_VISION))
        self.assertTrue(ray_cast(Point(0, 0), Point(-1, 0), game_map, TileAttribute.BLOCKS_VISION))

    def test_ray_cast_max_range(self):
        game_map = Map(10, 10, [[Tile.EMPTY] * 10 for _ in range(10)])
        self.assertTrue(
            ray_cast(Point(0, 0), Point(3, 4), game_map, TileAttribute.BLOCKS_VISION, max_range=5)
        )
        self.assertFalse(
            ray_cast(Point(0, 0), Point(4, 4), game_map, TileAttribute.BLOCKS_VISION, max_range=5)
        )
        self.assertTrue(
            ray_cast(Point(2, 2), Point(2, 2), game_map, TileAttribute.BLOCKS_VISION, max_range=0)
        )
        self.assertFalse(
            ray_cast(Point(2, 2), Point(3, 2), game_map, TileAttribute.BLOCKS_VISION, max_range=0)
        )
        self.assertFalse(
            ray_cast(
                Point(0, 0), Point(4, 4), game_map, lambda p, m: m.blocks_vision(p), max_range=5
            )
        )

    def test_ray_cast_mask_matches_callback(self):
        game_map = _make_random_map(40, 40, seed=1337)
        rng = random.Random(2024)
        cb = lambda p, m: m.blocks_vision(p)

        for _ in range(500):
            start = Point(rng.randint(-2, 41), rng.randint(-2, 41))
            end = Point(rng.randint(-2, 41), rng.randint(-2, 41))
            self.assertEqual(
                ray_cast(start, end, game_map, TileAttribute.BLOCKS_VISION),
                ray_cast(start, end, game_map, cb),
            )

    def test_ray_cast_callback_exception_propagates(self):
        game_map = Map(5, 5, [[Tile.EMPTY] * 5 for _ in range(5)])

        def boom(_pt, _map):
            raise RuntimeError("callback failure")

        with self.assertRaisesRegex(RuntimeError, "callback failure"):
            ray_cast(Point(0, 0), Point(4, 4), game_map, boom)

    def test_get_hit_square_bullet_physics(self):
        game_map = Map(
            6, 1, [[Tile.EMPTY, Tile.EMPTY, Tile.EMPTY, Tile.WALL, Tile.EMPTY, Tile.EMPTY]]
        )
        bullet = Bullet(
            position=Vec2D(0.0, 0.0),
            reduced_direction=Point(1, 0),
            target=Point(5, 0),
            speed=5.0,
            ttl=3,
            damage=4.0,
            bullet_type=BulletType.BASIC_BULLET,
            team_id=0,
        )
        self.assertEqual(
            get_hit_square(bullet, game_map),
            [Point(0, 0), Point(1, 0), Point(2, 0), Point(3, 0)],
        )
        self.assertIs(get_hit_squares, get_hit_square)

        water_map = Map(
            7, 1, [[Tile.EMPTY, Tile.WATER, Tile.WATER, Tile.BUSH, Tile.EMPTY, Tile.EMPTY, Tile.EMPTY]]
        )
        self.assertEqual(get_hit_square(bullet, water_map), [Point(x, 0) for x in range(6)])

        mine = Bullet(
            position=Vec2D(2.0, 0.0),
            reduced_direction=Point(0, 0),
            target=Point(2, 0),
            speed=0.0,
            ttl=30,
            damage=11.0,
            bullet_type=BulletType.BASIC_BULLET,
            team_id=0,
        )
        self.assertEqual(get_hit_square(mine, water_map), [Point(2, 0)])

        oob = Bullet(
            position=Vec2D(-1.0, 0.0),
            reduced_direction=Point(1, 0),
            target=Point(5, 0),
            speed=5.0,
            ttl=3,
            damage=4.0,
            bullet_type=BulletType.BASIC_BULLET,
            team_id=0,
        )
        self.assertEqual(get_hit_square(oob, water_map), [])

    def test_fov_and_world(self):
        game_map = _make_random_map(50, 50, seed=321)
        world = World()
        world.map = game_map
        world.my_bot = MyBot(
            Point(25, 25), BotClass.SHOOTER_BOT, 0, 15, 0, BOT_CLASS_STATS[BotClass.SHOOTER_BOT]
        )
        vis_set = set(world.get_visible())
        self.assertEqual(vis_set, set(fov(Point(25, 25), world.my_bot.stats.vision_range, game_map)))
        for x in range(0, 50, 3):
            for y in range(0, 50, 3):
                pt = Point(x, y)
                self.assertEqual(world.is_visible(pt), pt in vis_set)

    def test_map_rebuild_cache(self):
        game_map = Map(4, 1, [[Tile.EMPTY, Tile.EMPTY, Tile.EMPTY, Tile.EMPTY]])
        self.assertTrue(ray_cast(Point(0, 0), Point(3, 0), game_map, TileAttribute.BLOCKS_VISION))
        game_map.data[0][1] = Tile.WALL
        game_map.rebuild_cache()
        self.assertFalse(ray_cast(Point(0, 0), Point(3, 0), game_map, TileAttribute.BLOCKS_VISION))

    def test_get_hit_square_random_terminates(self):
        game_map = _make_random_map(30, 30, seed=555)
        rng = random.Random(777)
        for _ in range(150):
            sx, sy = rng.randint(0, 29), rng.randint(0, 29)
            tx, ty = rng.randint(0, 29), rng.randint(0, 29)
            dx, dy = tx - sx, ty - sy
            g = math.gcd(dx, dy)
            rdir = Point(0, 0) if g == 0 else Point(dx // g, dy // g)
            bullet = Bullet(
                position=Vec2D(float(sx), float(sy)),
                reduced_direction=rdir,
                target=Point(tx, ty),
                speed=rng.choice([0.0, 5.0, 6.0, 10.0]),
                ttl=4,
                damage=4.0,
                bullet_type=BulletType.BASIC_BULLET,
                team_id=0,
            )
            pts = get_hit_square(bullet, game_map)
            self.assertGreaterEqual(len(pts), 1)

    def test_predict_bomb_and_hit_squares(self):
        # Wall between bomb and target: bombs fly over walls.
        game_map = Map(
            15,
            10,
            [[Tile.WALL if x == 5 else Tile.EMPTY for x in range(15)] for _ in range(10)],
        )

        # In-flight bomb: reaches target (10, 5) in 2 turns (speed 5, dist 10).
        bomb_inflight = Bullet(
            position=Vec2D(0.0, 5.0),
            reduced_direction=Point(1, 0),
            target=Point(10, 5),
            speed=5.0,
            ttl=4,
            damage=7.0,
            bullet_type=BulletType.BOMB_BULLET,
            team_id=0,
        )
        exp = predict_bomb(bomb_inflight, game_map)
        self.assertIsNotNone(exp)
        assert exp is not None
        self.assertEqual(exp.center, Point(10, 5))
        self.assertEqual(exp.turns_left, 2)
        self.assertEqual(len(exp.squares), 9)
        self.assertEqual(get_hit_squares(bomb_inflight, game_map), [])

        # Detonates next turn (passes target on next tick).
        bomb_detonating = Bullet(
            position=Vec2D(7.0, 5.0),
            reduced_direction=Point(1, 0),
            target=Point(10, 5),
            speed=5.0,
            ttl=3,
            damage=7.0,
            bullet_type=BulletType.BOMB_BULLET,
            team_id=0,
        )
        exp2 = predict_bomb(bomb_detonating, game_map)
        self.assertIsNotNone(exp2)
        assert exp2 is not None
        self.assertEqual(exp2.center, Point(10, 5))
        self.assertEqual(exp2.turns_left, 1)
        self.assertEqual(get_hit_squares(bomb_detonating, game_map), exp2.squares)

        # TTL expires before reaching target: explodes at rounded final position.
        bomb_short_ttl = Bullet(
            position=Vec2D(1.0, 1.0),
            reduced_direction=Point(1, 0),
            target=Point(14, 1),
            speed=5.0,
            ttl=2,
            damage=7.0,
            bullet_type=BulletType.BOMB_BULLET,
            team_id=0,
        )
        exp3 = predict_bomb(bomb_short_ttl, game_map)
        self.assertIsNotNone(exp3)
        assert exp3 is not None
        self.assertEqual(exp3.center, Point(11, 1))
        self.assertEqual(exp3.turns_left, 2)

        # Map corner clamping (center at (0, 0) -> only 4 in-bounds squares).
        bomb_corner = Bullet(
            position=Vec2D(2.0, 0.0),
            reduced_direction=Point(-1, 0),
            target=Point(0, 0),
            speed=5.0,
            ttl=4,
            damage=7.0,
            bullet_type=BulletType.BOMB_BULLET,
            team_id=0,
        )
        exp4 = predict_bomb(bomb_corner, game_map)
        self.assertIsNotNone(exp4)
        assert exp4 is not None
        self.assertEqual(exp4.center, Point(0, 0))
        self.assertEqual(exp4.turns_left, 1)
        self.assertEqual(
            exp4.squares,
            [Point(0, 0), Point(1, 0), Point(0, 1), Point(1, 1)],
        )

        # Non-bomb and expired bomb return None.
        basic = Bullet(
            position=Vec2D(0.0, 0.0),
            reduced_direction=Point(1, 0),
            target=Point(5, 0),
            speed=6.0,
            ttl=5,
            damage=4.0,
            bullet_type=BulletType.BASIC_BULLET,
            team_id=0,
        )
        self.assertIsNone(predict_bomb(basic, game_map))
        dead_bomb = Bullet(
            position=Vec2D(0.0, 0.0),
            reduced_direction=Point(1, 0),
            target=Point(5, 0),
            speed=5.0,
            ttl=0,
            damage=7.0,
            bullet_type=BulletType.BOMB_BULLET,
            team_id=0,
        )
        self.assertIsNone(predict_bomb(dead_bomb, game_map))
        self.assertEqual(get_hit_squares(dead_bomb, game_map), [])


if __name__ == "__main__":
    unittest.main()
