"""Generate connected room graphs in map coordinates, without reading any BMP."""
from __future__ import annotations

from random import Random

import numpy as np


class Retry(Exception):
    """The sampled room configuration cannot accommodate all markers."""


class Plan:
    """Reserve navigable floor before drawing terrain.

    Every entrance, junction and bend has a complete 3x3 footprint. The
    protected centerlines connect all rooms even when every other cell is
    blocked. Water and walls can be exchanged freely outside that footprint.
    """
    def __init__(self, w: int, h: int, teams: int, rng: Random):
        self.w, self.h, self.teams, self.r = w, h, teams, rng
        self.floor = np.zeros((h, w), dtype=bool)
        self.starts: list[tuple[int, int]] = []
        self.doors: list[tuple[int, int]] = []
        self.goals: list[tuple[int, int]] = []
        self.barriers: list[tuple[slice, slice]] = []

    def rect(self, a, b, width):
        """Draw a segment or room with at least one free tile on each side."""
        x, y = a
        u, v = b
        low, high = (width - 1) // 2, width // 2
        self.floor[max(0, min(y, v) - low):max(y, v) + high + 1,
                   max(0, min(x, u) - low):max(x, u) + high + 1] = True

    def link(self, a, b, width):
        x, y = a
        u, v = b
        if self.r.randrange(2):
            k = self.r.randint(min(x, u), max(x, u))
            p, q = (k, y), (k, v)
        else:
            k = self.r.randint(min(y, v), max(y, v))
            p, q = (x, k), (u, k)
        self.rect(a, p, width)
        self.rect(p, q, width)
        self.rect(q, b, width)

    def home(self, markers):
        xs, ys = zip(*markers)
        x, y, u, v = min(xs), min(ys), max(xs), max(ys)
        if x < 1 or y < 1 or u >= self.w - 1 or v >= self.h - 1:
            raise Retry
        for a, b in markers:
            if any(max(abs(a - i), abs(b - j)) < 3 for i, j in self.starts):
                raise Retry
            self.starts.append((a, b))
        self.rect((x, y), (u, v), self.r.randint(3, 5))
        self.doors.append(((x + u) // 2, (y + v) // 2))

    def corners(self, *, deep=False, lanes=None):
        """Independent spawn triangles or lines, sometimes on opposing sides."""
        r = self.r
        sides = not deep and lanes is None and self.teams == 2 and r.random() < .4
        for i in range(self.teams):
            x = r.randint(6, 9 if deep else max(7, self.w // 6))
            y = r.randint(6, 9 if deep else max(7, self.h // 6))
            if i & 1:
                x = self.w - 1 - x
            if i in (1, 2):
                y = self.h - 1 - y
            if sides:
                y = r.randint(self.h // 3, 2 * self.h // 3)
            if lanes is not None:
                y = lanes[-1 if i in (1, 2) else 0]
            a, b = r.randint(3, 5), r.randint(3, 5)
            if r.random() < .7:
                a *= r.choice((-1, 1))
                b *= r.choice((-1, 1))
                markers = [(x, y), (x + a, y + r.randint(-1, 1)), (x, y + b)]
            else:
                markers = [(x - a, y), (x, y + r.randint(-1, 1)), (x + b, y)]
            self.home(markers)

    def shared(self):
        """Adjacent teams, including pools larger than three markers per seat."""
        r = self.r
        groups = r.choice((1, 2, 2))
        per_team = r.choice((3, 4, 5)) if self.teams == 4 else 3
        cols, rows = per_team, self.teams // groups
        for i in range(groups):
            dx, dy = r.randint(3, 5), r.randint(3, 5)
            x = r.randint(3, max(4, self.w // 9))
            if i:
                x = self.w - 1 - x - (cols - 1) * dx
            y = r.randint(3, self.h - 4 - (rows - 1) * dy)
            self.home([(x + dx * j, y + dy * k) for k in range(rows) for j in range(cols)])

    def goal(self, p, width=5, separation=10, clearance=9):
        x, y = p
        if not (2 <= x < self.w - 2 and 2 <= y < self.h - 2):
            return False
        if any(max(abs(x - a), abs(y - b)) < clearance for a, b in self.starts):
            return False
        if any((x - a)**2 + (y - b)**2 < separation**2 for a, b in self.goals):
            return False
        self.goals.append(p)
        self.rect(p, p, width)
        return True

    def place_goals(self, n, *, width=7, cluster=False, clearance=9):
        """Bias some first objectives towards the middle, allow off-axis ones."""
        r = self.r
        middle = r.random() < .72
        clearance = max(clearance, min(self.w, self.h) // 5)
        for attempt in range(160):
            if len(self.goals) >= n:
                return
            if cluster and len(self.goals) == 1 and attempt < 40:
                a, b = self.goals[0]
                self.goal((a + r.randint(-8, 8), b + r.randint(-8, 8)), width, 4, clearance)
                continue
            if middle and attempt < 36:
                # Vary objective placement around the midpoint independently
                # on each axis. Later markers can range further out.
                factor = 13 if not self.goals else 4
                dx, dy = self.w // factor, self.h // factor
                p = (self.w // 2 + r.randint(-dx, dx), self.h // 2 + r.randint(-dy, dy))
            else:
                p = (r.randint(5, self.w - 6), r.randint(5, self.h - 6))
            self.goal(p, width, 14 if attempt < 50 else 7, clearance)
        raise Retry

    def near_start(self):
        """A single early contest, still outside all initial scoring footprints."""
        r = self.r
        cx, cy = r.randint(18, self.w - 19), r.randint(18, self.h - 19)
        for i in range(self.teams):
            gap = r.randint(3, 4)
            offset = r.randint(12, 14) * (-1 if i % 2 else 1)
            if i < 2:
                self.home([(cx + j * gap, cy + offset) for j in (-1, 0, 1)])
            else:
                self.home([(cx + offset, cy + j * gap) for j in (-1, 0, 1)])
        if not self.goal((cx, cy), 17):
            raise Retry

    def connect_rooms(self, narrow=False):
        """Randomized spanning tree, with optional additional routes."""
        r = self.r
        pending = self.doors + self.goals
        r.shuffle(pending)
        done = [pending.pop()]
        while pending:
            a = pending.pop()
            b = min(done, key=lambda p: (a[0] - p[0])**2 + (a[1] - p[1])**2)
            self.link(a, b, r.randint(3, 4 if narrow else 8))
            done.append(a)
        if not narrow:
            for _ in range(r.randrange(len(done) // 2 + 1)):
                self.link(*r.sample(done, 2), r.randint(3, 6))

    def maze(self):
        """Depth-first tree on a randomly spaced lattice with optional loops."""
        r = self.r
        sparse = min(self.w, self.h) >= 135 and r.random() < .45
        pitch = r.randint(21, 26) if sparse else r.randint(9, 15)
        sx = list(range(r.randint(3, pitch // 2 + 2), self.w - 2, pitch))
        sy = list(range(r.randint(3, pitch // 2 + 2), self.h - 2, pitch))
        todo = [(r.randrange(len(sx)), r.randrange(len(sy)))]
        seen = set(todo)
        loop_rate = r.uniform(.04, .20)
        narrow_rate = r.uniform(.52, .72) if sparse else r.uniform(.30, .65)

        def carve(a, b):
            i, j = a
            k, l = b
            thick = 3 if r.random() < narrow_rate else r.choice((4, 5, 6))
            self.rect((sx[i], sy[j]), (sx[k], sy[l]), thick)

        while todo:
            i, j = todo[-1]
            neighbors = [(x, y) for x, y in ((i-1, j), (i+1, j), (i, j-1), (i, j+1))
                         if 0 <= x < len(sx) and 0 <= y < len(sy) and (x, y) not in seen]
            if not neighbors:
                todo.pop()
                continue
            nxt = r.choice(neighbors)
            carve((i, j), nxt)
            if len(neighbors) > 1 and r.random() < loop_rate:
                carve((i, j), r.choice(neighbors))
            seen.add(nxt)
            todo.append(nxt)
        for a in self.doors + self.goals:
            b = min(sx, key=lambda x: abs(a[0] - x)), min(sy, key=lambda y: abs(a[1] - y))
            self.link(a, b, 3)

    def folded(self):
        """Long multi-objective routes with alternating gaps between galleries."""
        r = self.r
        n = r.choice((3, 4))
        lanes = [r.randint(14, 21)] + [k * self.h // (n - 1) for k in range(1, n - 1)]
        lanes.append(self.h - 1 - r.randint(14, 21))
        self.corners(lanes=lanes, deep=True)
        for i, y in enumerate(lanes):
            self.rect((5, y), (self.w - 6, y), r.randint(3, 7))
            if i:
                edge = self.w - 6 if i % 2 else 5
                self.rect((edge, y), (edge, lanes[i - 1]), r.randint(3, 6))
                mid = (y + lanes[i - 1]) // 2
                width = r.randint(1, 5)
                cross = slice(None, -10) if i % 2 else slice(10, None)
                self.barriers.append((slice(mid - width, mid + width + 1), cross))
            if i in (0, n - 1):
                x = r.randint(33, 40)
                if i:
                    x = self.w - 1 - x
                if not self.goal((x, y), r.randint(5, 13)):
                    raise Retry
                if self.teams == 4 and not self.goal((self.w - 1 - x, y), r.randint(5, 13)):
                    raise Retry
            elif not self.goal((r.randint(20, self.w - 21), y), r.randint(5, 13)):
                raise Retry
        for p in self.doors:
            y = min(lanes, key=lambda k: abs(k - p[1]))
            self.rect(p, (p[0], y), 3)

    def spiral(self):
        """Held-out topology. Connect doors to a single inward winding path."""
        r = self.r
        step, width = r.randint(10, 16), r.randint(3, 6)
        left = top = r.randint(5, 10)
        right, bottom = self.w - left - 1, self.h - top - 1
        path = []
        while right - left > step and bottom - top > step:
            if path:
                # One shortcut per winding prevents seats with no chance to
                # reach a scoring cell in the 2,000-turn game.
                y = r.randint(top, bottom)
                self.rect((right, y), (right + step, y), r.randint(3, 5))
            path.extend([(left, top), (right, top), (right, bottom), (left, bottom)])
            left, right = left + step, right - step
            top, bottom = top + step, bottom - step
            path.append((left - step, top))
        for a, b in zip(path, path[1:]):
            self.rect(a, b, width)
        for p in self.doors + self.goals:
            q = min(path, key=lambda a: (p[0] - a[0])**2 + (p[1] - a[1])**2)
            self.link(p, q, r.randint(3, 5))
