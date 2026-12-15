from __future__ import annotations

import math
from collections.abc import Callable, Iterator
from typing import Any

from proboj.types import BombExplosion, Bullet, BulletType, Map, Point, TileAttribute

BlockingSpec = int | TileAttribute | Callable[[Point, Map], Any]

_gcd = math.gcd


def _round_half_away(val: float) -> int:
    return math.floor(val + 0.5) if val >= 0.0 else math.ceil(val - 0.5)


def _iter_ray(
    cur_x: int,
    cur_y: int,
    last_x: int,
    last_y: int,
    off_x: int,
    off_y: int,
    rdx: int,
    rdy: int,
) -> Iterator[tuple[int, int]]:
    """Yield discrete ray squares matching `server/helper/src/marching.cpp::ray_marching`."""
    yield cur_x, cur_y
    if rdx == 0 and rdy == 0:
        return

    g = _gcd(rdx, rdy)
    rdx //= g
    rdy //= g

    adx = -rdx if rdx < 0 else rdx
    ady = -rdy if rdy < 0 else rdy
    period = adx + ady
    skip_mod = (period // 2) if (adx & 1 and ady & 1) else -1

    cx = cur_x - off_x
    cy = cur_y - off_y
    tx = last_x - off_x
    ty = last_y - off_y

    if cx or cy:
        step_mod = (abs(cx) + abs(cy)) % period
        if cx * rdx + cy * rdy < 0:
            step_mod = (period - step_mod) % period
    else:
        step_mod = 0

    step_x = (rdx > 0) - (rdx < 0)
    step_y = (rdy > 0) - (rdy < 0)
    err_dx = rdy * step_x
    err_dy = -rdx * step_y
    err = rdy * cx - rdx * cy
    abs_ = abs

    for _ in range(abs(last_x - cur_x) + abs(last_y - cur_y)):
        if cx == tx and cy == ty:
            break
        step_mod += 1
        if step_mod == period:
            step_mod = 0
        if rdx == 0:
            cy += step_y
        elif rdy == 0:
            cx += step_x
        else:
            ex_err = err + err_dx
            ey_err = err + err_dy
            if abs_(ey_err) < abs_(ex_err):
                cy += step_y
                err = ey_err
            else:
                cx += step_x
                err = ex_err

        if step_mod != skip_mod:
            yield cx + off_x, cy + off_y


def _ray_cast_mask(
    sx: int,
    sy: int,
    ex: int,
    ey: int,
    w: int,
    h: int,
    attrs: bytes,
    mask: int,
) -> bool:
    dx = ex - sx
    dy = ey - sy
    if dx == 0 and dy == 0:
        return True
    if mask and (sx < 0 or sy < 0 or sx >= w or sy >= h or (attrs[sy * w + sx] & mask)):
        return False

    adx = -dx if dx < 0 else dx
    ady = -dy if dy < 0 else dy
    g = _gcd(adx, ady)
    base_dx = adx // g
    base_dy = ady // g
    period = base_dx + base_dy
    skip_mod = (period // 2) if (base_dx & 1 and base_dy & 1) else -1

    step_x = (dx > 0) - (dx < 0)
    step_y = (dy > 0) - (dy < 0)
    err_dx = dy * step_x
    err_dy = -dx * step_y
    cx = cy = err = step_mod = 0
    abs_ = abs

    while cx != dx or cy != dy:
        step_mod += 1
        if step_mod == period:
            step_mod = 0
        if dx == 0:
            cy += step_y
        elif dy == 0:
            cx += step_x
        else:
            ex_err = err + err_dx
            ey_err = err + err_dy
            if abs_(ey_err) < abs_(ex_err):
                cy += step_y
                err = ey_err
            else:
                cx += step_x
                err = ex_err

        if step_mod != skip_mod and mask:
            px = sx + cx
            py = sy + cy
            if px < 0 or py < 0 or px >= w or py >= h or (attrs[py * w + px] & mask):
                break

    return cx == dx and cy == dy


def ray_cast(
    start: Point,
    end: Point,
    map: Map,
    is_blocking: BlockingSpec = TileAttribute.BLOCKS_VISION,
    max_range: int = -1,
) -> bool:
    """
    Check if the ray from `start` to `end` reaches `end` without hitting a blocked square.

    `is_blocking` may be a `TileAttribute` / `int` bitmask (fastest) or a callable `(Point, Map) -> bool`.
    """
    sx, sy = start.x, start.y
    ex, ey = end.x, end.y
    if max_range >= 0 and (ex - sx) ** 2 + (ey - sy) ** 2 > max_range * max_range:
        return False
    if isinstance(is_blocking, int):
        return _ray_cast_mask(sx, sy, ex, ey, map.width, map.height, map._attr_bytes, int(is_blocking))
    if sx == ex and sy == ey:
        return True

    hx, hy = sx, sy
    for px, py in _iter_ray(sx, sy, ex, ey, sx, sy, ex - sx, ey - sy):
        hx, hy = px, py
        if is_blocking(Point(px, py), map):
            break
    return hx == ex and hy == ey


def get_squares(start: Point, end: Point) -> list[Point]:
    """Get all squares on the line from `start` to `end` in order."""
    return [
        Point(x, y)
        for x, y in _iter_ray(start.x, start.y, end.x, end.y, start.x, start.y, end.x - start.x, end.y - start.y)
    ]


def predict_bomb(bullet: Bullet, map: Map) -> BombExplosion | None:
    """Predict where and when a BombBullet will explode (and its in-bounds 3x3 blast squares)."""
    if bullet.bullet_type != BulletType.BOMB_BULLET or bullet.ttl <= 0:
        return None

    pos, target_vec = bullet.position, bullet.target.into_vec2d()
    for turns_left in range(1, bullet.ttl + 1):
        next_pos = pos + bullet.direction
        if (target_vec - pos).dot(target_vec - next_pos) <= 0.0:
            center = bullet.target
            break
        pos = next_pos
    else:
        turns_left = bullet.ttl
        center = Point(_round_half_away(pos.x), _round_half_away(pos.y))

    squares = [
        p
        for dy in (-1, 0, 1)
        for dx in (-1, 0, 1)
        if map.is_inside(p := Point(center.x + dx, center.y + dy))
    ]
    return BombExplosion(center=center, turns_left=turns_left, squares=squares)


def get_hit_square(bullet: Bullet, map: Map) -> list[Point]:
    """Get all squares hit by `bullet` in the next turn (for BombBullet, only if it detonates next turn)."""
    if bullet.bullet_type == BulletType.BOMB_BULLET:
        exp = predict_bomb(bullet, map)
        return exp.squares if exp is not None and exp.turns_left == 1 else []

    cur_x = _round_half_away(bullet.position.x)
    cur_y = _round_half_away(bullet.position.y)
    w, h = map.width, map.height
    if cur_x < 0 or cur_y < 0 or cur_x >= w or cur_y >= h:
        return []

    last_x = _round_half_away(bullet.position.x + bullet.direction.x)
    last_y = _round_half_away(bullet.position.y + bullet.direction.y)

    attrs = map._attr_bytes
    mask = int(TileAttribute.BLOCKS_BULLETS)
    ret: list[Point] = []
    for px, py in _iter_ray(
        cur_x,
        cur_y,
        last_x,
        last_y,
        bullet.target.x,
        bullet.target.y,
        bullet.reduced_direction.x,
        bullet.reduced_direction.y,
    ):
        ret.append(Point(px, py))
        if px < 0 or py < 0 or px >= w or py >= h or (attrs[py * w + px] & mask):
            break
    return ret


get_hit_squares = get_hit_square


def fov(
    origin: Point,
    vision_range: int,
    map: Map,
    blocking_mask: int = TileAttribute.BLOCKS_VISION,
    in_bounds_only: bool = True,
) -> list[Point]:
    """Compute all squares visible from `origin` within Euclidean `vision_range`."""
    if vision_range < 0:
        return []
    sx, sy = origin.x, origin.y
    w, h = map.width, map.height
    attrs = map._attr_bytes
    mask = int(blocking_mask)

    if mask and (sx < 0 or sy < 0 or sx >= w or sy >= h or (attrs[sy * w + sx] & mask)):
        if not in_bounds_only or (0 <= sx < w and 0 <= sy < h):
            return [Point(sx, sy)]
        return []

    min_dx = max(-vision_range, -sx) if in_bounds_only else -vision_range
    max_dx = min(vision_range, w - 1 - sx) if in_bounds_only else vision_range
    min_dy = max(-vision_range, -sy) if in_bounds_only else -vision_range
    max_dy = min(vision_range, h - 1 - sy) if in_bounds_only else vision_range

    r2 = vision_range * vision_range
    out: list[Point] = []
    append = out.append
    point_cls = Point
    cast = _ray_cast_mask

    for dx in range(min_dx, max_dx + 1):
        dx2 = dx * dx
        px = sx + dx
        for dy in range(min_dy, max_dy + 1):
            if dx2 + dy * dy <= r2:
                py = sy + dy
                if cast(sx, sy, px, py, w, h, attrs, mask):
                    append(point_cls(px, py))
    return out
