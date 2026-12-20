"""Cardinal travel for a 3x3 bot, with an optional native breadth-first search."""
from operator import index

import numpy as np

from .types import SPAWN


def _bits(mask):
    return int.from_bytes(np.packbits(mask).tobytes(), "big")


def _python_flood(mark, width, limit):
    """Advance the whole frontier at once using Python's integer bit operations."""
    # The outer ring is closed. A one-bit shift cannot wrap to an open tile.
    remaining = _bits(mark == 2)
    if not remaining:
        return None
    front = _bits(mark == 3)
    unseen = _bits(mark == 1) | remaining
    first = 0
    for distance in range(1, limit + 1):
        front = unseen & ((front << 1) | (front >> 1) | (front << width) | (front >> width))
        if not front:
            break
        unseen ^= front
        if front & remaining:
            first = first or distance
            remaining &= unseen
            if not remaining:
                return first, distance
    return None


try:
    from ._paths import flood as _flood
except ImportError:
    _flood = _python_flood
    BACKEND = "python"
else:
    BACKEND = "native"


def _grid(tiles, clear):
    if (tiles.shape != clear.shape or tiles.ndim != 2 or clear.dtype != np.bool_
            or not all(3 <= size <= 200 for size in tiles.shape)):
        raise ValueError("expected matching tile and boolean clearance grids up to 200x200")
    # Border cells cannot contain the center of a 3x3 bot.
    if clear[0].any() or clear[-1].any() or clear[:, 0].any() or clear[:, -1].any():
        raise ValueError("clearance grid has an open border")
    return clear.astype(np.uint8, order="C")


def connected(tiles, clear):
    """Can a bot reach all spawns and zone centers from the first marker?"""
    mark = _grid(tiles, clear)
    goals = tiles >= SPAWN
    if not goals.any() or not clear[goals].all():
        return False
    mark[goals] = 2
    mark.flat[goals.argmax()] = 3
    return _flood(mark, tiles.shape[1], tiles.size) is not None


# A bot scores if any cell of its 3x3 body touches a radius-seven disk.
_DELTA2 = np.maximum(np.abs(np.arange(-8, 9)) - 1, 0) ** 2
_FOOTPRINT = _DELTA2[:, None] + _DELTA2[None, :] <= 49


def spawn_distances(tiles, p, clear, limit):
    """Minimum and maximum distance from a spawn to its nearest scoring area.

    Return None if any spawn already scores, is blocked, or cannot score in time.
    """
    mark = _grid(tiles, clear)
    if (p.h, p.w) != mark.shape:
        raise ValueError("layout and clearance dimensions differ")
    limit = min(index(limit), tiles.size)
    if limit <= 0:
        return None
    scoring = np.zeros_like(clear)
    for x, y in p.goals:
        x, y = index(x), index(y)
        if not (0 <= x < p.w and 0 <= y < p.h):
            raise ValueError("zone outside the grid")
        x0, x1 = max(0, x - 8), min(p.w, x + 9)
        y0, y1 = max(0, y - 8), min(p.h, y + 9)
        scoring[y0:y1, x0:x1] |= _FOOTPRINT[y0-y+8:y1-y+8, x0-x+8:x1-x+8]
    mark[scoring & clear] = 3
    starts = tiles == SPAWN
    if np.count_nonzero(starts) != len(p.starts) or not (mark[starts] == 1).all():
        return None
    mark[starts] = 2
    return _flood(mark, p.w, limit)
