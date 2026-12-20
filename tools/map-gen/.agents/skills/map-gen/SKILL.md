---
name: map-gen
description: Generate, verify or reproduce Vianočný Proboj 2026 BMP maps and prepare a games.json schedule for the local runner. Use for Proboj map generation, symmetric layouts, zone mixes and map batches for bot testing.
---

# Proboj map generation

Locate the generator at `tools/map-gen/map_gen.py` in the contest checkout or [beside the guide](../../../README.md) in a standalone copy. Run from the runner's working directory when preparing matches. The CLI needs Python 3.10+, NumPy and Pillow. Use the existing environment or a local virtual environment.

- Inspect `python3 tools/map-gen/map_gen.py --help` and `--list-styles` for current options. In a standalone extraction use `python3 map_gen.py`. The installed command `proboj-map-gen` supports the same flags.
- Choose a fresh output directory and a reproducible seed. `--count` is the total, `--teams both` alternates 2 and 4, and `--styles` rotates per format. For all 12 styles in both formats use `--split all --teams both --count 24`. Reserve `val_gen_ood` for separate evaluation when the user requests held-out tests.
- Use `--style symmetric_xy` to mirror terrain, spawns and zone values across both axes. With custom dimensions pass both odd sides from 77 to 199. Choose either `--zones 1..6` or `--multi-percent 70` for a 70/30 mix rounded separately per format.
- For a runner schedule inspect the supplied config for available aliases and game_root. Pass `--config config.json --players alpha bravo` with real player names. Four names are needed for four teams or mixed format. In mixed batches the first two names always play the duels and all four play the other maps. Seats do not rotate automatically. Keep the output path free of whitespace. Do not edit the existing configs. Only launch a match if requested. Use the same working directory and config for generation and the runner.
- Include `--verify` to read back the BMPs, then check the JSON summary, manifest row count and any requested distribution. For a schedule, resolve each map path from `game_root/gamefolder`. Report the output path, seed range, formats and verification completed. A generated schedule alone does not demonstrate a completed game.
- Reproduce a single map with `generate(**row["parameters"])` using the JSONL manifest. Check the SHA-256 of the resulting BMP, keeping the dependency versions fixed. For timing, distinguish `--benchmark` (in memory) from generation with files.
