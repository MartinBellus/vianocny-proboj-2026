"""Maps invariant under both axial reflections and a 180-degree rotation."""
from __future__ import annotations

from operator import index
from random import Random

import numpy as np

from ._gen_geometry import Plan, Retry
from .generator import _clear, _options, _terrain
from .paths import connected
from .types import Level, PRICES

STYLE = "symmetric_xy"


def _layout(r, teams, zones, size):
    # Odd dimensions allow a central zone and true fixed points on each axis.
    if size is None:
        cx = r.randint(38, 99)
        cy = r.randint(max(38, (cx + 1) // 2), cx)
    else:
        cx, cy = size[0] // 2, size[1] // 2
    p = Plan(2 * cx + 1, 2 * cy + 1, teams, r)
    x, y = r.randint(5, cx // 3), r.randint(5, cy // 3)
    a, b = r.randint(3, 5), r.randint(3, 5)
    if teams == 2:
        # A three-body group is itself symmetric about the horizontal axis.
        dx = r.choice((-3, 0, 3))
        home = [(x, cy - b), (x + dx, cy), (x, cy + b)]
    else:
        home = [(x, y), (x + a, y), (x + r.randint(-1, 1), y + b)]
    for flip_x in (False, True):
        for flip_y in ((False, True) if teams == 4 else (False,)):
            p.home([(2 * cx - i if flip_x else i, 2 * cy - j if flip_y else j)
                    for i, j in home])

    # Pick a price for an entire reflection orbit, including axis pairs.
    prices = {}

    def orbit(dx, dy):
        price = r.choice(PRICES)
        width = r.randint(5, 13)
        for i in sorted({cx - dx, cx + dx}):
            for j in sorted({cy - dy, cy + dy}):
                if not p.goal((i, j), width, separation=13, clearance=12):
                    raise Retry
                prices[i, j] = price

    if zones % 2:
        orbit(0, 0)
    if zones in (4, 5) and r.random() < .30:
        orbit(r.randint(14, cx - 7), 0)
        orbit(0, r.randint(14, cy - 7))
    else:
        if zones >= 4:
            orbit(r.randint(8, cx - 7), r.randint(8, cy - 7))
        if zones in (2, 3, 6):
            low = 14 if zones == 3 else 8
            if r.randrange(2):
                orbit(r.randint(low, cx - 7), 0)
            else:
                orbit(0, r.randint(low, cy - 7))

    # Reflect protected corridors before sampling terrain so folding cannot
    # sever a 3x3 crossing.
    p.connect_rooms()
    p.floor |= p.floor[::-1].copy()
    p.floor |= p.floor[:, ::-1].copy()
    return p, prices


def generate(seed: int, teams: int, zones: int | None = None, *, width: int | None = None,
             height: int | None = None, price: int | None = None) -> Level:
    """Build a symmetric level with one to six scoring zones."""
    seed, teams = index(seed), index(teams)
    if not 0 <= seed < 2**64 or teams not in (2, 4):
        raise ValueError("use an unsigned 64-bit seed and 2 or 4 teams")
    zones, size, price = _options(zones, width, height, price, True)
    if zones is None:
        zones = Random(f"{STYLE}/{seed}/{teams}").randint(1, 6)
    layout, texture = np.random.SeedSequence([seed, teams, zones, 0x53594D]).spawn(2)
    r = Random(int(layout.generate_state(1, dtype=np.uint64)[0]))
    rng = np.random.default_rng(texture)
    for _ in range(64):
        transpose = size is not None and r.randrange(2)
        try:
            p, prices = _layout(r, teams, zones, size[::-1] if transpose else size)
        except Retry:
            continue
        style = r.choice(("water_islands", "open_arena", "pillar_ruins",
                          "bush_field", "maze_corridors"))
        raw = _terrain(p, style, rng)
        y, x = np.arange(p.h), np.arange(p.w)
        tiles = raw[np.ix_(np.minimum(y, y[::-1]), np.minimum(x, x[::-1]))]
        if transpose or (size is None and r.randrange(2)):
            tiles = tiles.T.copy()
            prices = {(j, i): val for (i, j), val in prices.items()}
        if not connected(tiles, _clear(tiles)):
            continue
        markers = np.array([(i, j, price or prices[i, j])
                            for i, j in sorted(prices, key=lambda xy: xy[::-1])], dtype=np.int32)
        family = f"train_gen/{STYLE}/{teams}p/{zones}z/{seed:016x}"
        level = Level(tiles, markers, teams, seed, "train_gen", STYLE, family)
        codes = level.codes()
        if (len(level.spawns) != 3 * teams or len(markers) != zones
                or not np.array_equal(codes, codes[::-1])
                or not np.array_equal(codes, codes[:, ::-1])):
            raise RuntimeError("broken symmetric map")
        return level
    raise RuntimeError(f"unable to construct a symmetric map for seed={seed}, teams={teams}")
