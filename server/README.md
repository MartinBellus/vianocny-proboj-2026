# Komunikačný protokol

POZOR súradnice ľavého horného políčka sú (0, 0) a x-ová súradnica rastie smerom doprava a y-ová smerom dole.

## Client <-> Server

Komunikácia so serverom prebieha prostredníctvom štandardného vstupu a výstupu. Každá správa sa končí znakom `.` na samostatnom riadku.

Komunikáciu v každom kole začína server (niektoré kolá ale môže vášho clienta vynechať, lebo sa respawnuje). Jeho správa sa začína jedným z dvoch riadkov.

### Init

Ak je prvý riadok vstupu `INIT #kolo`, tak váš klient sa ide oživovať. Za týmto riadkom nasleduje niekoľko blokov, každý začína headerom v tvare `HEADER #počet_ďalších_riadkov`. Tieto bloky popisujú to, ako vyzerá mapa, kde sú zóny a podobné. Správa sa končí riadkom obsahujúcim `.`.

Správa obsahuje bloky Map (len pri prvom `INIT`, pri ďalších respawnoch sa mapa už neposiela), Spawn Info a Zones (v tomto poradí, ale nespoliehajte sa na to radšej, môžu pribudnúť ďalšie bloky).

Server od vás očakáva ako správu len class id bota, na ktorého sa chce váš client v hre zmeniť. Teda môže vyzerať napríklad takto:
```
1
.
```

### Turn

Ak je prvý riadok vstupu `TURN #kolo`, tak váš klient má spraviť ťah. Za týmto riadkom nasleduje niekoľko blokov, každý sa rovnako ako v `INIT` začína headerom. Tieto bloky obsahujú informácie o hre, teda ktoré políčka, botov a náboje client vidí, aký je jeho stav (životy a prebíjanie). Správa končí riadkom obsahujúcim `.`.

Správa obsahuje bloky My Bot, Visible Bots, Visible Bullets a Pings. (v tomto poradí ale nespoliehajte sa na to radšej, nejaké bloky asi pribudnú).

Server od vás očakáva niekoľko riadkov, ktoré popisujú, aké akcie váš client chce vykonať. Ak sa na výstupe nachádza nejaká akcia viac krát, tak sa vykoná **len prvá**. Tieto akcie sú 3:
- `MOVE x y` bot sa chce pohnúť na políčko so súradnicami `x y`
- `SHOOT x y` bot chce vystreliť na políčko so súradnicami `x y`
- `PING x y value` bot chce pridať ping s hodnotou `value` (`0` až `4`) na políčko so súradnicami `x y`

*(Ak je server skompilovaný lokálne s `-DENABLE_DEBUG_DRAW`, akceptuje aj riadky `DEBUG_DOT x y [color]` a `DEBUG_LINE x1 y1 x2 y2 [color]`.)*

### Bloky

#### Map

Header `MAP #počet_riadkov`. Nasleduje riadok `width height`, ktorý špecifikuje veľkosť mapy. Nasleduje `height` riadkov, na každom je `width` čísel, ktoré reprezentujú typy políčok.
- 0 = `EMPTY`
- 1 = `WALL`
- 2 = `WATER`
- 3 = `BUSH`
- 4 = `SPAWN`
- 5 = `ZONE`

#### My bot

Header `MY_BOT 3`. Nasledujú 3 riadky. Na prvom sa nachádzajú hodnoty `x y class_id team_id` reprezentujúce polohu, botovu classu a id jeho tímu. Na ďalšom riadku je jedno číslo `hp`, aktuálny počet životov bota. Na poslednom je `shoot_cooldown`, teda čas (v počte kôl), v ktorom nemôže strieľať.

#### Visible points

*(Nepoužíva sa)*

Header `VISIBLE_POINTS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je dvojica čísel `x y`, teda súradnice políčka, kam client dovidí.

#### Visible bots

Header `VISIBLE_BOTS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je štvorica čísel `x y class_id team_id`, teda súradnice, class_id a team_id bota, na ktorého client dovidí.

#### Visible bullets

Header `VISIBLE_BULLETS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, každý z nich reprezentuje jeden živý náboj, na ktorý client dovidí. Náboj je reprezentovaný 11 číslami `cur_x cur_y dir_x dir_y target_x target_y speed ttl damage bullet_type team_id`.
- `cur_x cur_y` súradnice, na ktorých sa náboj aktuálne nachádza. Typ: 32 bitový float
- `dir_x dir_y` rozdiel `target - source` v základnom tvare (teda `gcd(|dir_x|, |dir_y|) = 1`), potrebné na výpočet dráhy náboja. Typ: int
- `target_x target_y` políčko, na ktoré bol náboj pôvodne vystrelený, potrebné na výpočet dráhy náboja. Náboj toto políčko môže aj preletieť. Typ: int
- `speed` počet políčok, ktoré prejde náboj za jedno kolo. Typ: 32 bitový float
- `ttl` ticks to live, počet tickov, ktoré ešte bude tento náboj existovať. Typ: unsigned int
- `damage` poškodenie náboja (pre `BombBullet` počas letu je `0`, pri výbuchu `7`). Typ: 32 bitový float
- `bullet_type` typ náboja (`1` = `BasicBullet`, `2` = `BombBullet`). Typ: int
- `team_id` id tímu, ktorý tento náboj vystrelil. Typ: int

#### Pings

Header `PINGS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je štvorica čísel `x y value bot_id`, teda na políčko so súradnicami `x y` v minulom kole pridal bot `bot_id` z vášho tímu číslo `value`.

#### Spawn info

Header `SPAWN_INFO #počet_riadkov`. Nasleduje riadok na ktorom sú 2 čísla `bot_id team_id`, `bot_id` reprezentuje poradové číslo bota v tíme (teda `0` až `2` pri 3 botoch v tíme) a `team_id` je unikátne číslo určené tímu vášho clienta. Na zvyšných riadkoch sú informácie o spawn pointoch vo forme `x y team_id`, teda na políčku so súradnicami `x y` sa spawnuje bot tímu `team_id`.

#### Zones

Header `ZONES #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich sú štyri čísla `x y radius score`, teda táto zóna má stred políčko so súradnicami `x y`, má polomer `radius` a dáva `score` bodov.

## Server -> Observer

Observer dostáva pred začiatkom hry (init správa) a na konci každého kola (turn správa) stav hry reprezentovaný ako jeden JSON objekt na riadok.

Štruktúra init správy (pred začiatkom hry):
```json
{
    "turn": 0,
    "map": {
        "width": int,
        "height": int,
        "tiles": [
            [
                { "type": int },
                ...
            ],
            ...
        ]
    },
    "bots": [
        {
            "name": string,
            "class": string,
            "position": [int x, int y],
            "health": int,
            "width": int,
            "length": int,
            "vision_range": int,
            "player": int,
            "bot_id": int,
            "shoot_cooldown": int
        },
        ...
    ],
    "bullets": null,
    "pings": null,
    "zones": [
        {
            "position": [int x, int y],
            "radius": int
        },
        ...
    ],
    "scores": null
}
```

Štruktúra správy na konci každého kola:
```json
{
    "turn": int,
    "map": null,
    "bots": [
        {
            "name": string,
            "class": string,
            "position": [int x, int y],
            "health": int,
            "width": int,
            "length": int,
            "vision_range": int,
            "player": int,
            "bot_id": int,
            "shoot_cooldown": int
        },
        ...
    ],
    "bullets": [
        {
            "position": [float x, float y],
            "direction": [float x, float y],
            "owner": int,
            "id": int,
            "bot_id": int
        },
        ...
    ],
    "pings": [
        {
            "position": [int x, int y],
            "value": int,
            "bot": int,
            "player": int
        },
        ...
    ],
    "players": [
        {
            "name": string,
            "score": {
                "final_score": int
            }
        },
        ...
    ],
    "debug_draw": [
        { "type": "dot", "pos": [float x, float y], "color": "#rrggbb", "bot": int, "player": int },
        { "type": "line", "start": [float x1, float y1], "end": [float x2, float y2], "color": "#rrggbb", "bot": int, "player": int }
    ]
}
```
*(Pole `debug_draw` je prítomné len ak je server skompilovaný s `-DENABLE_DEBUG_DRAW`.)*

# Server API

## Classes

### Game

Obsahuje všetky informácie o hre

#### Fields
    - bots[]
    - bullets[]
    - Map
    - pings?

#### Methods
    - init() 
    - run()
    - tick()
    - gameEnd() - spočíta skóre a skončí

### Bot

Obsahuje informácie o jednom vojakovi

#### Fields
    - name
    - team name
    - id?
    - position
    - size
    - hp
    - Gun 
        - range, damage, ammo

#### Methods
    - move()
    - shoot() - create bullet/s?
    - calculate fov()
    - take damage()


### Map

Informácie o teréne

#### Fields
    - width
    - height
    - tiles[][]
    - scoring zone[][]

#### Methods
    - is transparent()
    - is inside()
    - is solid()
    - is blocking()

### Bullet


#### Fields
    - start pos, end pos ?
    - float x, y
    - damage
    - speed
    - range

#### Methods
    - tick()
