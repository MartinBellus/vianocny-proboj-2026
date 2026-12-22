"""Map exchange format. Coordinates are x,y, arrays use [y,x]."""
from __future__ import annotations

from dataclasses import dataclass
import hashlib
from pathlib import Path
import struct

import numpy as np
from PIL import Image

EMPTY, WALL, WATER, BUSH, SPAWN, ZONE = range(6)
RGB = np.array([(255,255,255), (0,0,0), (0,0,255), (0,255,0), (255,0,255),
                (255,255,0), (255,165,0), (255,0,0)], dtype=np.uint8)
_PALETTE = RGB.tobytes()
PRICES = (15, 20, 25)


@dataclass(frozen=True, eq=False)
class Level:
    tiles: np.ndarray
    zones: np.ndarray
    teams: int
    seed: int
    split: str
    style: str
    family: str

    @property
    def w(self):
        return self.tiles.shape[1]

    @property
    def h(self):
        return self.tiles.shape[0]

    @property
    def spawns(self):
        return np.argwhere(self.tiles == SPAWN)[:, ::-1].astype(np.int32, order="C")

    def codes(self):
        """One byte per cell, retaining all three zone marker colors."""
        if (self.tiles.ndim != 2 or self.tiles.dtype != np.uint8
                or self.tiles.max() > ZONE or self.teams not in (2, 4)):
            raise ValueError(f"{self.family}: invalid terrain or team count")
        if (self.zones.ndim != 2 or self.zones.shape[1] != 3 or
                len(self.zones) != np.count_nonzero(self.tiles == ZONE)):
            raise ValueError(f"{self.family}: invalid zone list")
        codes = self.tiles.copy()
        seen = set()
        for x, y, price in self.zones.tolist():
            if (not 0 <= x < self.w or not 0 <= y < self.h or (x,y) in seen or
                    codes[y,x] != ZONE or price not in PRICES):
                raise ValueError(f"{self.family}: invalid zone {x,y,price}")
            seen.add((x,y))
            codes[y,x] = ZONE + PRICES.index(price)
        return codes

    def digest(self):
        content = struct.pack("<HHB", self.w, self.h, self.teams) + self.codes().tobytes()
        return hashlib.sha256(content).hexdigest()

    def save_bmp(self, path: Path):
        """Encode a 24-bit SDK map. The filename need not end in .bmp."""
        # Expand the palette in Pillow to avoid an RGB gather per pixel.
        image = Image.fromarray(self.codes())
        image.putpalette(_PALETTE)
        image.convert("RGB").save(path, format="BMP")


def read_bmp(path: Path, *, teams: int, split: str, seed: int, style: str, family: str):
    with Image.open(path) as image:
        if image.format != "BMP":
            raise ValueError(f"{path}: not a BMP map")
        pixels = np.asarray(image.convert("RGB"), dtype=np.uint32)
    color = (pixels[..., 0] << 16) | (pixels[..., 1] << 8) | pixels[..., 2]
    values = np.full(color.shape, 255, dtype=np.uint8)
    for i, (r,g,b) in enumerate(RGB.tolist()):
        values[color == (r << 16) | (g << 8) | b] = i
    if values.max() == 255:
        y, x = np.argwhere(values == 255)[0]
        raise ValueError(f"{path}: unknown RGB {tuple(pixels[y,x].tolist())} at {x},{y}")
    ys, xs = np.nonzero(values >= ZONE)
    zones = np.column_stack((xs, ys, 15 + (values[ys,xs] - ZONE) * 5)).astype(np.int32)
    return Level(np.minimum(values, ZONE), zones, teams, seed, split, style, family)
