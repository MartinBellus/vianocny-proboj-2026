# Game Rules

## 1. Overview

Multiple teams compete on a 2D grid map to score points by controlling **zones**. Each team has **3 bots**, each running as its own separate process. Bots cannot share memory or talk to each other directly — their only form of communication is **pings**.

The match runs for a fixed number of turns. The team with the most points at the end wins.

---

## 2. Map & Tiles

Coordinates are `(x, y)` with `x` increasing right and `y` increasing down. Everything outside the map counts as a wall.

| Tile | ID | Blocks Vision | Blocks Movement | Blocks Bullets | Notes |
| --- | :---: | :---: | :---: | :---: | --- |
| Empty | `0` | No | No | No | Open ground |
| Wall | `1` | Yes | Yes | Yes | Blocks movement, vision, and regular bullets (bombs fly over walls) |
| Water | `2` | No | Yes | No | Impassable, but you can see and shoot over it |
| Bush | `3` | No | No | No | Hides bot tiles inside it from enemies further than **7** tiles away |
| Spawn | `4` | No | No | No | Where bots start and respawn |
| Zone | `5` | No | No | No | Center of a scoring zone |

### BMP Map Colors

| RGB | Tile | Zone Score |
| --- | --- | :---: |
| `(0, 0, 0)` | Wall | — |
| `(0, 0, 255)` | Water | — |
| `(0, 255, 0)` | Bush | — |
| `(255, 255, 255)` | Empty | — |
| `(255, 0, 255)` | Spawn | — |
| `(255, 0, 0)` | Zone | `25` |
| `(255, 165, 0)` | Zone | `20` |
| `(255, 255, 0)` | Zone | `15` |

---

## 3. Turn Order & Spawns

- At the start of a match, all bots are shuffled into a random order. That order stays **fixed for the whole match**.
- Bots take turns **one by one** inside each round. A bot acting later in a turn can already see moves, kills, and newly fired bullets from bots that acted earlier in the same turn.
- Bots on the same team spawn near each other.

---

## 4. Bots & Classes

Every bot occupies a **3×3 square** centered on its `(x, y)` position. Vision and shooting originate from the center tile.

Every bot spawns with full HP and ready to shoot (`cooldown = 0`). You may pick a **new class** every time you respawn.

| Class | ID | HP | Vision Range | Cooldown | Bullet Type | Speed | Damage | TTL | Max Range | Notes |
| --- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | --- |
| **ShooterBot** | `1` | 15 | 26 | 5 | Basic (`1`) | 6 | 4 | 5 | 30 | All-round ranged attacker |
| **HealerBot** | `2` | 20 | 36 | 3 | Basic (`1`) | 10 | -2 | 3 | 30 | Heals teammates (+2 HP), longest vision |
| **BomberBot** | `3` | 12 | 24 | 7 | Bomb (`2`) | 5 | 7 | 4 | 20 | Lobs over walls, 3×3 explosion |
| **MinerBot** | `4` | 26 | 14 | 6 | Basic (`1`) | 0 | 11 | 30 | 0 | Drops a stationary mine at its center |

---

## 5. Order of Events Each Turn

1. **Bullets move & explode** — All existing bullets advance, deal damage/healing, and expire if they hit a wall or run out of TTL.
2. **Dead bots are cleared** — Bots with `hp <= 0` are removed and scheduled to respawn **8 turns** later.
3. **Respawns happen** — Bots whose respawn timer is up try to respawn (see [Death & Respawning](#9-death--respawning)).
4. **Zones score** — Controlling teams gain points.
5. **Bots act sequentially** — Each alive bot receives the current state and submits actions. For each bot, actions are resolved in this exact order:
   1. `SHOOT`
   2. `MOVE`
   3. `PING`
   4. Cooldown decreases by 1.
6. **Pings update** — Pings sent this turn become visible to teammates on the **next** turn, replacing last turn's pings.

> **Tip:** Bullets fired during turn `t` do **not** move until step 1 of turn `t + 1`. Because `SHOOT` always runs before `MOVE`, you always fire from your **old** position — even if you output `MOVE` first.

---

## 6. Actions

You can do at most **one** `MOVE`, **one** `SHOOT`, and **one** `PING` per turn. If you send duplicates of the same action, only the first valid one counts.

### `MOVE x y`
- You can stay in place or move **1 tile** orthogonally (up, down, left, or right).
- All 9 tiles of your target 3×3 body must be in bounds, walkable (no wall or water), and free of other bots.
- If the move is invalid, you simply stay in place.

### `SHOOT x y`
- Only works when `shoot_cooldown == 0`.
- You cannot shoot at your own center tile — **except `MinerBot`**, which can.
- After shooting, your cooldown is set to your class cooldown, then immediately ticks down by 1 at the end of your turn (so next turn you see `cooldown - 1`).
- You can never hit yourself with your own bullets or mines.

### `PING x y value`
- `value` must be an integer from **0 to 4**.
- `(x, y)` must be inside the map.
- All bots on your team see the ping on the **next** turn, regardless of distance or walls.
- Pings last for **one turn** only.

---

## 7. Combat: Bullets, Bombs, Mines & Healing

- **No friendly fire:** Damaging bullets, bombs, and mines only hurt enemies.
- **No enemy healing:** `HealerBot` shots only heal teammates (+2 HP, capped at max HP).
- **One hit per bullet:** Each bot can be hit at most once by any given bullet, bomb, or mine.

### Regular Bullets (ShooterBot, HealerBot)
- Travel in a straight line toward the target tile at their class speed for up to `ttl` turns (they keep flying past the target tile if they still have TTL left).
- Stop when hitting a wall or leaving the map; they do **not** pass through walls.
- Can hit multiple bots in a single turn if they lie along the bullet's path.

### Bombs (BomberBot)
- Fly straight over walls, water, and bots.
- On the turn a bomb reaches or passes its target tile (distance $\le 20$), it **snaps directly to the target** and explodes exactly on it.
- If the target is farther than the max range (**20** tiles), it runs out of TTL after 4 steps and explodes at the nearest tile to where it stopped.
- The explosion hits every enemy occupying any tile in a **3×3 square** around the explosion tile for **7 damage**.

### Mines (MinerBot)
- Placed at the miner's center tile and never move (`speed = 0`).
- Last for **30 turns**.
- Do not hit the miner that placed them, and do not disappear after hitting an enemy — they just hit each enemy that steps onto their center tile once.

---

## 8. Vision & Bushes

- Vision is a circle around your **center tile** with radius `vision_range`, blocked only by **walls** and map edges. Water, bushes, and other bots do not block line of sight.
- **Bushes:** A tile occupied by a bot on a bush tile is hidden if it is more than **7** Euclidean tiles away from the viewer's center.
- **3×3 edge case:** A bot is visible if **any** of its 9 tiles is visible — if even one corner sticks out of a bush or around a wall, the entire bot is revealed.
- **Bullets:** Visible if their tile is within `vision_range` and has unobstructed line of sight. Bushes do **not** hide bullets.

---

## 9. Zones & Scoring

- Every zone is a circle of radius **7** worth **15, 20, or 25 points per turn**.
- A bot counts as inside a zone if **any** tile of its 3×3 body is within the circle (counted at most once per zone).
- Each turn, the team with **strictly** the most bots in a zone gets its points. On a tie, nobody scores.

---

## 10. Death & Respawning

- A bot dies when its HP drops to `0` or below and is queued to respawn **8 turns** later at its assigned spawn point.
- **Telefragging:** When a bot tries to respawn, if any other bot is standing on its 3×3 spawn area, **every blocking bot is instantly killed**, and the respawn is delayed by **1 turn**.
- You are asked to choose a bot class again on every respawn.
