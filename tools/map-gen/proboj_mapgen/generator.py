"""Independent, procedural training and held-out Proboj levels.

No templates are read. A seed identifies a family within a style and format.
Explicit size, zone count and price can produce variants in that family.
"""
from __future__ import annotations

import operator
from random import Random

import numpy as np
from PIL import Image

from ._gen_geometry import Plan, Retry
from .paths import connected, spawn_distances
from .types import BUSH, EMPTY, PRICES, SPAWN, WALL, WATER, ZONE, Level

STYLES = ("open_arena", "water_islands", "maze_corridors", "pillar_ruins",
          "bush_field", "multi_zone_spread", "asymmetric_brawl")
OOD_STYLES = ("spiral_corridors", "bush_ring", "narrow_islands", "aspect_ruins")


def _layout(style: str, teams: int, r: Random, count: int | None,
            size: tuple[int, int] | None) -> Plan:
    near = style == "open_arena" and r.random() < .18
    far = style == "open_arena" and not near and r.random() < .24
    folded = style == "multi_zone_spread" and r.random() < .24
    if count is not None:
        # The close and distant starts have a single objective. Folded
        # galleries have a variable count tied to their number of lanes.
        near = near and count == 1
        far = far and count == 1
        folded = False
    if size is not None:
        w, h = max(size), min(size)
        folded = folded and w >= 128 and h >= 112
    elif near:
        w = r.randint(48, 96)
        h = r.randint(48, w)
    elif folded:
        w = r.randint(128, 172)
        h = r.randint(112, w)
    elif far:
        w = r.randint(178, 200)
        h = r.randint(158, w)
        if r.random() < .25:
            w = h = 200
    elif style == "asymmetric_brawl":
        h = r.randint(48, 100)
        w = 2 * h if r.random() < .36 else r.randint((3 * h + 1) // 2, 2 * h - 1)
    elif style == "aspect_ruins":
        w = r.randint(154, 200)
        h = r.randint(48, 72)
    else:
        lo = 86 if style in ("bush_ring", "spiral_corridors") else 48
        if style == "maze_corridors" and r.random() < .3:
            lo = 146
        w = r.randint(lo, 200)
        if r.random() < .09:
            w = r.choice((lo, 200))
        h = w if r.random() < .24 else r.randint(max(lo, (w + 1) // 2), w)

    p = Plan(w, h, teams, r)
    if folded:
        p.folded()
        return p
    if near:
        p.near_start()
    else:
        if style == "asymmetric_brawl":
            p.shared()
        else:
            p.corners(deep=far)

        if far:
            p.goal((w // 2 + r.randint(-9, 9), h // 2 + r.randint(-9, 9)), 9)
        elif style == "asymmetric_brawl" and len(p.doors) == 2 and count in (None, 1):
            # One close race and a long approach on the other flank.
            x = max(a for a, _ in p.starts if a < w // 2)
            dx = r.randint(w // 5, max(w // 5, w // 3))
            p.goal((x + dx, p.doors[0][1]), 9)
            p.place_goals(1)
        elif style == "multi_zone_spread":
            n = r.randint(3, 6) if count is None else count
            p.place_goals(n, width=r.randint(5, 11), cluster=r.random() < .5)
        elif style in ("bush_field", "bush_ring"):
            n = r.choice((1, 1, 2, 3)) if w * h >= 6500 else 1
            p.place_goals(count or n, width=21, clearance=13 if style == "bush_ring" else 9)
        else:
            n = r.choice((1, 1, 1, 2, 2, 3, 4))
            width = r.randint(10, 20) if style == "narrow_islands" else r.randint(5, 11)
            p.place_goals(count or n, width=width)

    if style == "maze_corridors":
        p.maze()
    elif style == "spiral_corridors":
        p.spiral()
    else:
        p.connect_rooms(narrow=style == "narrow_islands")
    return p


def _texture(shape, rng, scale, *, blocks=False):
    """Sample a low-frequency field, with rectangular patches for ruins."""
    h, w = shape
    ny, nx = max(2, h // scale), max(2, w // scale)
    base = rng.random((ny, nx), dtype=np.float32)
    mode = Image.Resampling.NEAREST if blocks else Image.Resampling.BICUBIC
    return np.asarray(Image.fromarray(base).resize((w, h), mode))


def _paint(tiles, free, field, target, tile):
    """Fill the highest-ranked available cells up to a map-wide area target."""
    n = round(target * tiles.size)
    if n <= 0:
        return
    candidates = np.flatnonzero(free)
    if len(candidates) > n:
        values = field.ravel()[candidates]
        candidates = candidates[np.argpartition(values, -n)[-n:]]
    tiles.ravel()[candidates] = tile


def _terrain(p: Plan, style: str, rng) -> np.ndarray:
    r = p.r
    shape = p.floor.shape
    tiles = np.zeros(shape, dtype=np.uint8)
    free = ~p.floor
    bush = r.uniform(.01, .16)

    # Walls and water share movement semantics but have different sightlines.
    if style in ("maze_corridors", "spiral_corridors", "narrow_islands"):
        tiles[free] = WALL
        if style == "narrow_islands":
            tiles[free] = WATER
            # Broaden the land around each room, keeping the centerline
            # bridges narrow between the islands.
            yy, xx = np.ogrid[:p.h, :p.w]
            centers = p.doors + p.goals
            area = tiles.size / len(centers)
            for x, y in centers:
                rx, ry = (r.uniform(.27, .42) * area**.5 for _ in range(2))
                land = ((xx - x) / rx)**2 + ((yy - y) / ry)**2 <= 1
                tiles[land] = EMPTY
            bush = min(bush, .28 * (tiles == EMPTY).mean())
        elif style == "maze_corridors":
            solid = free.mean()
            water = 0 if r.random() < .42 else r.uniform(.02, .34)
            water = max(solid - .799, min(water, solid - .30))
            _paint(tiles, free, _texture(shape, rng, r.randint(8, 24)), water, WATER)
            bush = r.uniform(0, .11)
    else:
        blocks = style in ("pillar_ruins", "aspect_ruins")
        if style == "open_arena":
            wall = 0 if r.random() < .35 else r.uniform(.01, .08)
            water = 0 if r.random() < .45 else r.uniform(.01, .15)
            bush = 0 if r.random() < .25 else r.uniform(.02, .20)
        elif style == "water_islands":
            water, wall = r.uniform(.20, .45), r.uniform(0, .25)
        elif blocks:
            wall, water = r.uniform(.20, .55), r.uniform(0, .12)
        elif style in ("bush_field", "bush_ring"):
            wall, water = r.uniform(0, .15), r.uniform(0, .10)
            bush = r.uniform(.10, .28)
        else:
            wall, water = r.uniform(.01, .30), r.uniform(0, .20)
        if water:
            field = _texture(shape, rng, r.randint(9, 24))
            if style == "water_islands":
                # Vary long river bends on top of organic lakes.
                yy, xx = np.ogrid[:p.h, :p.w]
                field = field + r.uniform(.12, .48) * np.sin(
                    xx / r.uniform(3, 15) + np.sin(yy / r.uniform(6, 25)) * r.uniform(.4, 3.2))
            _paint(tiles, free, field, water, WATER)
        if wall:
            field = _texture(shape, rng, r.randint(4, 12), blocks=blocks)
            if blocks:
                field = field + .25 * _texture(shape, rng, r.randint(3, 6), blocks=True)
            _paint(tiles, free & (tiles == EMPTY), field, wall, WALL)
        for sl in p.barriers:
            tiles[sl] = r.choice((WALL, WATER))

    for x, y in p.starts:
        tiles[y, x] = SPAWN
    for x, y in p.goals:
        tiles[y, x] = ZONE

    if bush:
        candidates = tiles == EMPTY
        field = _texture(shape, rng, r.randint(4, 11))
        if style in ("bush_field", "bush_ring"):
            yy, xx = np.ogrid[:p.h, :p.w]
            d2 = np.minimum.reduce([(xx - x)**2 + (yy - y)**2 for x, y in p.goals])
            if style == "bush_ring":
                # OOD annulus. Every tile at radii 3..10 is bush apart from
                # zone markers. No training branch constructs annuli.
                ring = candidates & (d2 >= 9) & (d2 <= 100)
                tiles[ring] = BUSH
                candidates &= d2 > 100
                bush -= ring.mean()
            else:
                radius = r.uniform(5.9, 8.0)
                field = field + 2.0 * (d2 <= radius * radius)
        _paint(tiles, candidates, field, bush, BUSH)
    return tiles


def _clear(tiles):
    walk = (tiles != WALL) & (tiles != WATER)
    vertical = walk[2:] & walk[1:-1] & walk[:-2]
    clear = np.zeros_like(walk)
    clear[1:-1, 1:-1] = vertical[:, 2:] & vertical[:, 1:-1] & vertical[:, :-2]
    return clear


def _options(zones, width, height, price, symmetric):
    """Check optional controls before consuming any random samples."""
    if zones is not None:
        zones = operator.index(zones)
        if not 1 <= zones <= 6:
            raise ValueError("zones must be in 1..6")
    if price is not None:
        price = operator.index(price)
        if price not in PRICES:
            raise ValueError("price must be 15, 20 or 25")
    if width is None and height is None:
        return zones, None, price
    if width is None or height is None:
        raise ValueError("specify both width and height")
    size = operator.index(width), operator.index(height)
    if symmetric:
        if not all(77 <= side <= 199 and side % 2 for side in size):
            raise ValueError("symmetric_xy requires odd dimensions in 77..199")
    elif not all(64 <= side <= 200 for side in size):
        raise ValueError("custom dimensions must be in 64..200")
    return zones, size, price


def generate(seed: int, teams: int, *, split: str = "train_gen", style: str | None = None,
             zones: int | None = None, width: int | None = None, height: int | None = None,
             price: int | None = None) -> Level:
    """Build a reproducible SDK map. The two splits have disjoint style sets.

    The default training rotation uses STYLES. Select symmetric_xy explicitly
    to mirror terrain, team starts, zone centers and values across both axes.
    """
    seed, teams = operator.index(seed), operator.index(teams)
    if not 0 <= seed < 2**64 or teams not in (2, 4):
        raise ValueError("use an unsigned 64-bit seed and 2 or 4 teams")
    if split not in ("train_gen", "val_gen_ood"):
        raise ValueError("generate supports train_gen and val_gen_ood only")
    held = split == "val_gen_ood"
    if style == "symmetric_xy" and not held:
        from .symmetric import generate as mirror
        return mirror(seed, teams, zones, width=width, height=height, price=price)

    count, size, price = _options(zones, width, height, price, False)
    styles = OOD_STYLES if held else STYLES
    if style is None:
        # Even and odd seeds each cycle through all styles. This stays
        # balanced when 2p and 4p alternate, including the four OOD styles.
        style = styles[(seed // 2 + 3 * (seed % 2)) % len(styles)]
    if style not in styles:
        raise ValueError(f"{style!r} is not an archetype of {split}")
    key = [seed, teams, int(held), styles.index(style)]
    graph_seed, raster_seed = np.random.SeedSequence(key).spawn(2)
    r = Random(int(graph_seed.generate_state(1, dtype=np.uint64)[0]))
    rng = np.random.default_rng(raster_seed)
    # Most arenas should give all teams a comparable race. Allow a minority
    # of larger imbalances, especially in the shared-spawn archetype.
    if style == "asymmetric_brawl":
        max_ratio = 6.5 if r.random() < .32 else 4.0
    elif held:
        max_ratio = r.choice((2.1, 2.8, 3.5, 5.0))
    else:
        max_ratio = r.choices((1.65, 2.3, 3.4, 6.5), (.57, .25, .11, .07))[0]
    for attempt in range(48):
        try:
            p = _layout(style, teams, r, count, size)
        except Retry:
            continue
        tiles = _terrain(p, style, rng)
        clear = _clear(tiles)
        distances = spawn_distances(tiles, p, clear, 620 if held else 500)
        if distances is None:
            continue
        low, high = distances
        # Relax the soft balance target after several attempts. The travel
        # limit and the upper tail bound still apply on every attempt.
        if high > low * min(6.5, max_ratio + max(0, attempt - 4) * .32):
            continue
        if not connected(tiles, clear):
            continue
        # Mirror and rotate only within this family. Assign prices after
        # rotation so the zone ordering exactly matches the SDK's raster scan.
        if r.randrange(2):
            tiles = tiles[:, ::-1]
        turns = r.randrange(4)
        if size is not None and p.w != p.h:
            turns = (turns & 2) + int(p.w != size[0])
        tiles = np.ascontiguousarray(np.rot90(tiles, turns))
        y, x = np.nonzero(tiles == ZONE)
        prices = [price or r.choice(PRICES) for _ in p.goals]
        zones = np.column_stack((x, y, prices)).astype(np.int32)
        family = f"{split}/{style}/{teams}p/{seed:016x}"
        return Level(tiles, zones, teams, seed, split, style, family)
    raise RuntimeError(f"unable to construct a connected {style} map for seed={seed}, teams={teams}")
