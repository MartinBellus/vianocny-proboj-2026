# Komunikačný protokol

POZOR súradnice ľavého horného políčka sú (0, 0) a x-ová súradnica rastie smerom doprava a y-ová smerom dole.

## Client <-> Server

Komunikácia zo serverom prebieha prostredníctvom štandardného vstupu a výstupu. Každá správa sa končí znakom `.` na samostatnom riadku.

Komunikáciu v každom kole začína server (niektoré kolá ale môže vášho clienta vynechať, lebo sa respawnuje). Jeho správa sa začína jedným z dvoch riadkov.

### Init

Ak je prvý riadok vstupu `INIT #kolo`, tak váš klient sa ide oživovať. Za týmto riadkom nasleduje niekoľko blokov, každý začína headerom v tvare `HEADER #počet_ďalších_riadkov`. Tieto bloky popisujú to, ako vyzerá mapa, kto sú botovy spoluhráči a jeho id. Správa sa končí riadkom obsahujúcim `.`.

Správa obsahuje bloky Map (v tomto poradí, ale nespoliehajte sa na to radšej, môžu pribudnúť ďalšie bloky).

Server od vás očakáva ako správu len class id bota, na ktorého sa chce váš client v hre zmeniť. Teda môže vyzerať napríklad takto:
```
0
.
```

### Turn

Ak je prvý riadok vstupu `TURN #kolo`, tak váš klient má spraviť ťah. Za týmto riadkom nasleduje niekoľko blokov, každý sa rovnako ako v `INIT` začína headerom. Tieto bloky obsahujú informácie o hre, teda ktoré políčka, botov a náboje client vidí, aký je jeho stav (životy a prebíjanie). Správa končí riadkom obsahujúcim `.`.

Správa obsahuje bloky My bot, visible points, visible bots, visible bullets a pings. (v tomto poradí ale nespoliehajte sa na to radšej, nejaké bloky asi pribudnú).

Server od vás očakáva niekoľko riadkov, ktoré popisujú, aké akcie váš client chce vykonať. Ak sa na výstupe nachádza nejaká akcia viac krát, tak sa vykoná **len prvá**. Tieto akcie sú 3:
- `MOVE x y` bot sa chce poknúť na políčko so súradnicami `x y`
- `SHOOT x y` bot chce vystreliť na políčko so súradnicami `x y`
- `PING x y value` bot chce pridať ping s hodnotou `value` na políčko so súradnicami `x y`

### Bloky

#### Map

Header `MAP #počet_riadkov`. Nasleduje riadok `width height`, ktorý špecifikuje veľkosť mapy. Nasleduje `height` riadkov, na každom je `width` čísel, ktoré reprezentujú typy políčok.
- 0 = `EMPTY`
- 1 = `WALL`
- 2 = `WATER`
- 3 = `BUSH`

#### My bot

Header `MY_BOT 3`. Nasledujú 3 riadky. Na prvom sa nachádzajú hodnoty `x y class_id team_id` reprezentujúce polohu, botovu classu a id jeho tímu. Na ďalšom riadku je jedno číslo `hp`, aktuálny počet životov bota. Na poslenom je `shoot_cooldown`, teda čas (v počte kôl), v ktorom nemôže strieľať.

#### Visible points

Header `VISIBLE_POINTS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je dvojica čísel `x y`, teda súradnice políčka, kam client dovidí.

#### Visible bots

Header `VISIBLE_BOTS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je štvorica čísel `x y class_id team_id`, teda súradadnice, class_id a team_id bota, na ktorého client dovidí.

#### Visible bullets

Header `VISIBLE_BULLETS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, každý z nich reprezentuje jeden náboj, na ktorý client dovidí. Ako presne vyzerá riadok nie je ešte šepecifikované.

#### Pings

Header `PINGS #počet_riadkov`. Nasleduje `#počet_riadkov` riadkov, na každom z nich je štvorica čísel `x y value bot_id`, teda na políčko so súradnicami `x y` v minulom kole pridal bot `bot_id` z vášho týmu číslo `value`.



## Server -> Observer

Observer dostáva pred začiatkom hry a na konci každého kola stav hry reprezentovaný ako json dict. Formát správy pred začiatkom a po kole sa líši len v tom, že niektoré polia sú `null`.

Štruktúra každej správy:
```json
{
    "turn" : int,
    "map" : {
        "width" : int,
        "height" : int,
        "tiles" : [
            {
                "type" : int
            }
            ...
            ],
        "bots" : [
            {
                "name" : string,
                "class" : string,
                "position" : [int x, int y],
                "health" : int,
                "width" : int,
                "length" : int,
                "vision_range" : int,
                "shoot_cooldown" : int
            }
            ...
            ],
        "bullets" : [
            {
                "position" : [float x, float y],
                "direction" : [float x, float y],
                "owner" : int,
                "id" : int
            }
            ...
        ],
        "pings" : [
            {
                "position" : [int x, int y],
                "vaule" : int,
                "bot" : int,
                "player" : int
            }
            ...
        ]
    }
}
```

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
