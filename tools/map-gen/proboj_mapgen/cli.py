"""Generate ordered, reproducible batches of Proboj maps on the CPU."""
from __future__ import annotations

import argparse
from collections import Counter
from contextlib import ExitStack
import hashlib
from io import BytesIO
import json
import multiprocessing as mp
import os
from pathlib import Path
from random import Random
import re
import sys
import tempfile
import time

from .generator import STYLES, OOD_STYLES, _options, generate
from .paths import BACKEND
from .types import PRICES, read_bmp

SYMMETRIC = "symmetric_xy"
TRAIN = STYLES + (SYMMETRIC,)
ALL = TRAIN + OOD_STYLES


def parser():
    p = argparse.ArgumentParser(description=__doc__, allow_abbrev=False,
                                formatter_class=argparse.ArgumentDefaultsHelpFormatter)
    p.add_argument("--out", type=Path, default=Path("generated"), help="new or empty output directory")
    p.add_argument("--count", type=int, default=1, help="total number of maps")
    p.add_argument("--seed", type=int, default=1, help="first unsigned 64-bit seed, incremented per map")
    p.add_argument("--teams", choices=("2", "4", "both"),
                   help="2 unless inferred from players, both alternates 2 and 4")
    p.add_argument("--split", choices=("train_gen", "val_gen_ood", "all"),
                   help="style pool, inferred from explicit styles or train_gen")
    p.add_argument("--style", "--styles", dest="styles", choices=ALL, nargs="+", metavar="STYLE",
                   help="rotate these styles in order for each format, see --list-styles")
    z = p.add_mutually_exclusive_group()
    z.add_argument("--zones", type=int, choices=range(1, 7), help="exact number of zones")
    z.add_argument("--multi-percent", type=int, metavar="PCT",
                   help="percentage of maps with 2 to 6 zones in each format, 0 to 100")
    p.add_argument("--price", type=int, choices=PRICES, help="fix all zone values")
    p.add_argument("--width", type=int, help="custom width, requires height")
    p.add_argument("--height", type=int, help="custom height, requires width")
    p.add_argument("-j", "--workers", type=int, default=0, help="parallel processes, 0 selects up to 8")
    runner = p.add_argument_group("optional runner schedule")
    runner.add_argument("--players", nargs="+", metavar="NAME",
                        help="2 or 4 names from the runner config, writes games.json alongside BMPs")
    runner.add_argument("--config", type=Path, help="runner configuration, defaults to config.json")
    runner.add_argument("--turns", type=int, help="turn limit in games.json, defaults to 2000")
    mode = p.add_mutually_exclusive_group()
    mode.add_argument("--verify", action="store_true", help="read saved BMPs back and compare with source")
    mode.add_argument("--benchmark", action="store_true", help="generate in memory without writing files")
    mode.add_argument("--list-styles", action="store_true", help="print the available style groups and exit")
    return p


def check_args(a):
    if a.count < 1 or a.seed < 0 or a.seed + a.count > 2**64:
        raise ValueError("use a positive count and a seed range within 0..2^64-1")
    if not 0 <= a.workers <= 256:
        raise ValueError("workers must be in 0..256")
    if a.teams is None:
        a.teams = str(len(a.players)) if a.players else "2"
    if a.multi_percent is not None and not 0 <= a.multi_percent <= 100:
        raise ValueError("multi-percent must be in 0..100")
    pools = {"train_gen": TRAIN, "val_gen_ood": OOD_STYLES, "all": ALL}
    pool = pools[a.split or ("all" if a.styles else "train_gen")]
    styles = a.styles or pool
    if not set(styles) <= set(pool):
        raise ValueError("requested style outside the selected split")
    _options(a.zones, a.width, a.height, a.price, False)
    if a.width is not None and SYMMETRIC in styles:
        if a.styles:
            _options(a.zones, a.width, a.height, a.price, True)
        elif any(v < 77 or v % 2 == 0 for v in (a.width, a.height)):
            styles = tuple(s for s in styles if s != SYMMETRIC)
    return styles


def runner_maps(a):
    """Resolve paths from game_root/gamefolder, as required by the server."""
    if not a.players:
        if a.config is not None or a.turns is not None:
            raise ValueError("--config and --turns require --players")
        return None
    if a.benchmark:
        raise ValueError("--players cannot be used with --benchmark")
    if a.turns is None:
        a.turns = 2000
    if not 1 <= a.turns <= 2**31 - 1:
        raise ValueError("turns must be a positive signed 32-bit integer")
    needed = 2 if a.teams == "2" else 4
    if len(a.players) != needed or len(set(a.players)) != needed:
        raise ValueError(f"expected {needed} distinct player names")
    cfg = json.loads((a.config or Path("config.json")).read_text(encoding="utf-8"))
    if not isinstance(cfg, dict) or not isinstance(cfg.get("players"), dict):
        raise ValueError("config must contain a players object")
    for name in a.players:
        if name not in cfg["players"] or not re.fullmatch(r"[a-zA-Z0-9_.-]+", name) or name in (".", ".."):
            raise ValueError(f"unknown or unsupported player name: {name}")
    root = cfg.get("game_root")
    if not isinstance(root, str) or not root or cfg.get("processes_per_player") != 3:
        raise ValueError("config must define game_root and processes_per_player=3")
    relative = Path(os.path.relpath(a.out.resolve(), Path(root).resolve() / "match")).as_posix()
    if any(c.isspace() for c in relative):
        raise ValueError("server map paths cannot contain whitespace")
    return relative


def game(a, row, relative):
    params = row["parameters"]
    # The server reads a signed int. The map generator also accepts uint64.
    seed = params["seed"] % (2**31)
    name = Path(row["file"]).stem
    players = a.players[:params["teams"]]
    args = f"{relative}/{row['file']} {a.turns} {seed}"
    identity = json.dumps([players, args, row["sha256"]]).encode()
    tag = hashlib.sha256(identity).hexdigest()[:12]
    return dict(gamefolder=f"gen-{name}-{tag}", players=players, args=args)


def jobs(a, styles, folder):
    # Shuffle small blocks independently for each format. Each complete block
    # has the exact quota, and only the last partial block needs rounding.
    formats = (2, 4) if a.teams == "both" else (int(a.teams),)
    rng = {t: Random(f"zones/{a.seed}/{t}") for t in formats}
    blocks = {}
    for i in range(a.count):
        idx, pos = divmod(i, len(formats))
        teams = formats[pos]
        style = styles[idx % len(styles)]
        zones = a.zones
        if a.multi_percent is not None:
            if idx % 100 == 0:
                remaining = (a.count - i + len(formats) - 1) // len(formats)
                n = min(100, remaining)
                k = (n * a.multi_percent + 50) // 100
                block = [rng[teams].randint(2, 6) for _ in range(k)] + [1] * (n - k)
                rng[teams].shuffle(block)
                blocks[teams] = block
            zones = blocks[teams].pop()
        split = "val_gen_ood" if style in OOD_STYLES else "train_gen"
        params = dict(seed=a.seed + i, teams=teams, style=style, split=split,
                      width=a.width, height=a.height, price=a.price, zones=zones)
        yield params, folder, a.verify


def render(job):
    params, folder, verify = job
    level = generate(**params)
    row = dict(parameters=params, width=level.w, height=level.h, zones=level.zones.tolist(),
               spawns=len(level.spawns))
    if folder is not None:
        filename = f"{level.style}-{level.teams}p-{level.seed}.bmp"
        path = folder / filename
        with BytesIO() as data:
            level.save_bmp(data)
            row.update(file=filename, sha256=hashlib.sha256(data.getbuffer()).hexdigest())
            with path.open("xb") as f:
                f.write(data.getbuffer())
        if verify:
            other = read_bmp(path, teams=level.teams, seed=level.seed, family=level.family,
                             style=level.style, split=level.split)
            if other.digest() != level.digest():
                raise RuntimeError(f"BMP mismatch for {filename}")
    return row


def results(tasks, workers):
    if workers == 1:
        yield from map(render, tasks)
        return
    # Each worker writes its own file. Only small metadata rows cross processes.
    with mp.Pool(workers) as pool:
        yield from pool.imap(render, tasks, chunksize=4)


def run(a, styles, folder, relative=None):
    cpus = getattr(os, "process_cpu_count", os.cpu_count)() or 1
    workers = min(a.count, a.workers or min(8, cpus, 1 + a.count // 64))
    start = time.perf_counter()
    totals = Counter()
    with ExitStack() as stack:
        if folder:
            out = stack.enter_context((folder / "manifest.jsonl").open("x", encoding="utf-8", newline="\n"))
        if relative:
            games = stack.enter_context((folder / "games.json").open("x", encoding="utf-8", newline="\n"))
            games.write("[\n")
            separator = ""
        for row in results(jobs(a, styles, folder), workers):
            t = row["parameters"]["teams"]
            bucket = "multi" if len(row["zones"]) > 1 else "single"
            totals[f"{t}p_{bucket}"] += 1
            if row["parameters"]["style"] == SYMMETRIC:
                totals[f"{t}p_symmetric"] += 1
            if folder:
                out.write(json.dumps(row, separators=(",", ":")) + "\n")
            if relative:
                games.write(separator + "  " + json.dumps(game(a, row, relative)))
                separator = ",\n"
        if relative:
            games.write("\n]\n")
    elapsed = time.perf_counter() - start
    return dict(count=a.count, backend=BACKEND, workers=workers, seconds=round(elapsed, 4),
                maps_per_second=round(a.count / elapsed, 2), counts=dict(totals),
                verified=a.verify, out=str(a.out) if folder else None)


def main(argv=None):
    cli = parser()
    a = cli.parse_args(argv)
    if a.list_styles:
        print("train_gen", *TRAIN)
        print("val_gen_ood", *OOD_STYLES)
        return 0
    try:
        styles = check_args(a)
        relative = runner_maps(a)
        if a.benchmark:
            summary = run(a, styles, None)
        else:
            if a.out.is_symlink() or (a.out.exists() and (not a.out.is_dir() or any(a.out.iterdir()))):
                raise ValueError(f"{a.out} must be a new or empty directory")
            a.out.parent.mkdir(parents=True, exist_ok=True)
            with tempfile.TemporaryDirectory(dir=a.out.parent, prefix=".map-gen-") as tmp:
                folder = Path(tmp) / "batch"
                folder.mkdir()
                summary = run(a, styles, folder, relative)
                # Windows cannot rename over an empty target directory.
                if os.name == "nt" and a.out.is_dir():
                    a.out.rmdir()  # fails if files appeared during generation
                folder.rename(a.out)
                if relative:
                    summary["games"] = str(a.out / "games.json")
    except (ValueError, RuntimeError, OSError) as exc:
        print(f"map-gen: {exc}", file=sys.stderr)
        return 1
    print(json.dumps(summary, ensure_ascii=False))
    return 0
