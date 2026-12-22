# Generátor máp pre Vianočný Proboj 2026

Vytvoríš ním 24-bitové BMP mapy pre **2 alebo 4 tímy** s **1 až 6 zónami**. Skontroluje priechodnosť pre botov veľkosti 3 × 3. Ak zadáš mená hráčov, pripraví aj rozpis pre runner. Všetko beží lokálne na CPU.

## Prvý zápas

Príkazy spúšťaj z koreňa Proboja. Ak máš iba samostatný priečinok generátora, vlož ho do `tools/map-gen` v súťažnom balíku. Potrebuješ Python 3.10 alebo novší. V prostredí s NumPy a Pillow môžeš inštaláciu preskočiť.

```bash
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install numpy Pillow
```

Ak už máš funkčný runner, server a hráčov `alpha` a `bravo` v `config.json`, stačia dva príkazy.

```bash
python3 tools/map-gen/map_gen.py --players alpha bravo --style symmetric_xy --zones 3 --seed 42 --out generated --verify
./runner_linux -games generated/games.json
```

Vznikne `generated/symmetric_xy-2p-42.bmp`, zoznam máp `generated/manifest.jsonl` a rozpis `generated/games.json`. Runner zapisuje výsledky do `game_root` z konfigurácie, bežne do `matches/`. Na ďalšiu sadu vyber nový priečinok cez `--out`. Existujúce dáta zostanú zachované.

<details>
<summary>Začínam z čistej kópie repozitára na Linuxe</summary>

V súťažnom balíku už môžeš mať `server_linux`. Ak ho máš, prvý príkaz preskoč. Pri zostavení zo zdrojov potrebuješ Make a kompilátor C++23 s podporou `std::expected`.

```bash
make -C server -j 4 PROGRAM=../server_linux
make -C players/cpp
python3 tools/map-gen/map_gen.py --config config.example.json --players alpha bravo --style symmetric_xy --zones 3 --seed 42 --out demo --verify
./runner_linux -config config.example.json -games demo/games.json
```

Hráč `alpha` je ukážkový Python bot a `bravo` je C++ bot. Použi rovnaký konfiguračný súbor v oboch príkazoch. Generátor konfiguráciu iba číta.

Ak Linux hlási pri existujúcom súbore `runner_linux` chýbajúci interpreter, skontroluj ho cez `file ./runner_linux`. Niektoré zostavenia odkazujú na Nix. Použi kompatibilný runner zo súťažného balíka. Na x86-64 s glibc a dostupným systémovým zavádzačom funguje aj tento príkaz.

```bash
/lib64/ld-linux-x86-64.so.2 ./runner_linux -config config.example.json -games demo/games.json
```
</details>

## Ďalšie príklady

**Jedna mapa bez runnera** so štyrmi tímami a šiestimi rovnako hodnotnými zónami.

```bash
python3 tools/map-gen/map_gen.py --teams 4 --style symmetric_xy --width 151 --height 131 --zones 6 --price 20 --seed 17 --out arena --verify
```

**Sada 100 máp** má v oboch formátoch po 35 viaczónových a 15 jednozónových máp. Na generovanie samotných BMP netreba server, hráčov ani konfiguráciu.

```bash
python3 tools/map-gen/map_gen.py --teams both --count 100 --multi-percent 70 --seed 4000 --workers 4 --out batch --verify
```

**Rozpis pre 2p aj 4p** strieda dve prostredia. Nahraď mená štyrmi rôznymi hráčmi z vlastného `config.json`. Pri 2p nastúpia prví dvaja, pri 4p všetci štyria.

```bash
python3 tools/map-gen/map_gen.py --players a b c d --teams both --styles narrow_islands symmetric_xy --count 8 --seed 900 --out cup
./runner_linux -games cup/games.json
```

Cestu k BMP generátor vypočíta voči adresáru zápasu `game_root/gamefolder`. Spusti ho z rovnakého pracovného adresára ako runner. Cesta k mape v argumentoch servera nesmie obsahovať medzery. Pri premiestnení súborov treba cesty upraviť. Server dostane cestu k mape, limit ťahov a seed znížený modulo 2³¹. Seed mapy ostáva 64-bitový. Náhodné rozhodnutia hráčov môžu pri opakovaní hry zmeniť výsledok.

## Všetky voľby

| Voľba | Význam |
|---|---|
| `-h`, `--help` | Zobrazí pomoc. |
| `--list-styles` | Vypíše názvy štýlov v oboch skupinách. |
| `--out DIR` | Nový alebo prázdny adresár. Predvolene `generated`. |
| `--count N` | Celkový počet máp v sade, predvolene 1. |
| `--seed S` | Prvý seed, predvolene 1. Každá ďalšia mapa má seed zvýšený o 1. Celý rozsah musí byť medzi 0 a 2⁶⁴ − 1. |
| `--teams 2`, `4`, `both` | Počet tímov. Bez parametra sa určí z počtu hráčov, inak 2. Pri `both` je prvá mapa 2p. |
| `--style NAME`, `--styles A B ...` | Vybrané štýly sa striedajú v zadanom poradí zvlášť pre každý formát. |
| `--split train_gen`, `val_gen_ood`, `all` | Obmedzí výber na danú skupinu. Bez štýlov sa použije `train_gen`. Explicitne zadané štýly možno kombinovať aj naprieč skupinami, ak skupinu nezadáš. |
| `--zones N` | Presný počet zón 1 až 6. Inak ho určí štýl alebo zadaný pomer. |
| `--multi-percent P` | Celé percento máp s 2 až 6 zónami, zaokrúhlené samostatne pre každý formát. Zvyšok má jednu zónu. Nekombinuje sa s `--zones`. |
| `--price N` | Každá zóna má 15, 20 alebo 25 bodov. Inak sa hodnoty žrebujú. |
| `--width W --height H` | Obe strany 64 až 200 políčok. Pre `symmetric_xy` musia byť obe nepárne od 77 do 199. V automatickom výbere sa pri nevyhovujúcich rozmeroch symetrický štýl vynechá. Bez týchto volieb používa každý štýl vlastné rozmery. |
| `-j N`, `--workers N` | 0 vyberie automaticky najviac 8 procesov, 1 spracuje mapy postupne. Horná hranica je 256. |
| `--verify` | Znova načíta každý uložený BMP a porovná terén aj ceny zón so zdrojom. |
| `--benchmark` | Odmeria generovanie v pamäti bez zápisu súborov. Použi bez `--players` a `--verify`. |
| `--players A B [C D]` | Vytvorí aj `games.json`. Mená musia byť rôzne a musia existovať v konfigurácii. Pre `both` treba štyri mená. |
| `--config FILE` | S `--players` načíta konfiguráciu runnera. Predvolene `config.json`. Nastav `processes_per_player` na 3 a uveď `game_root`. |
| `--turns N` | S `--players` nastaví dĺžku zápasu. Predvolene 2 000 ťahov. |

## Štýly

| Skupina | Štýl | Čo si na mape vyskúšaš |
|---|---|---|
| train_gen | `open_arena` | Pohyb a streľbu na otvorenom priestore |
| train_gen | `water_islands` | Obchádzanie vody, cez ktorú sa dá strieľať |
| train_gen | `maze_corridors` | Pohyb bludiskom a míňanie spoluhráčov |
| train_gen | `pillar_ruins` | Krytie za blokmi stien |
| train_gen | `bush_field` | Viditeľnosť v kríkoch pri zónach |
| train_gen | `multi_zone_spread` | Rozdelenie tímu medzi ciele |
| train_gen | `asymmetric_brawl` | Rozličné vzdialenosti zo štartov a zdieľané štartovacie oblasti |
| train_gen | `symmetric_xy` | Zrkadlový terén, štarty aj hodnoty zón podľa oboch osí a stredu |
| val_gen_ood | `spiral_corridors` | Dlhé zatočené chodby |
| val_gen_ood | `bush_ring` | Skryté prístupy cez prstenec kríkov |
| val_gen_ood | `narrow_islands` | Úzke spojnice medzi ostrovmi |
| val_gen_ood | `aspect_ruins` | Dlhé a úzke arény s prekážkami |

Na všetkých 12 štýlov v oboch formátoch použi `--split all --teams both --count 24`. Na nezávislé porovnanie verzií bota si môžeš štyri štýly `val_gen_ood` odložiť až na záverečné testy.

## Rýchlosť a reprodukcia

Pri väčších sadách si môžeš nainštalovať príkaz `proboj-map-gen`. Ak je dostupný kompilátor C a vývojové hlavičky Pythonu, pri inštalácii sa zostaví aj zrýchlené prehľadávanie ciest. Inak funguje verzia v Pythone.

```bash
python3 -m pip install ./tools/map-gen
proboj-map-gen --benchmark --teams both --split all --count 1024 --workers 4
```

Výstup JSON obsahuje použitú verziu (`native` alebo `python`), čas a počet máp za sekundu. Pri bežnom generovaní zahŕňa čas aj zápis BMP a manifestu. Pri porovnávaní zachovaj rovnaké parametre, verzie knižníc a počet procesov. V manifeste je pre každú mapu seed, formát, štýl, rozmery, zóny `[x, y, body]`, počet štartov a SHA-256 uloženého BMP. Na mapách s rezervnými štartmi vyberá server tri štarty na tím.

Po inštalácii balíka možno prvú mapu z úvodného príkladu obnoviť v Pythone.

```python
import hashlib
import json
from pathlib import Path
from proboj_mapgen import generate

with Path("generated/manifest.jsonl").open(encoding="utf-8") as rows:
    row = json.loads(next(rows))
path = Path("copy.bmp")
generate(**row["parameters"]).save_bmp(path)
assert hashlib.sha256(path.read_bytes()).hexdigest() == row["sha256"]
```

Testy spustíš z `tools/map-gen` príkazom `python3 -m unittest discover -s tests`. Pre AI asistenta je pripravený [skill map-gen](.agents/skills/map-gen/SKILL.md). Ak ho nástroj automaticky nenájde, odkáž ho priamo na súbor `SKILL.md`.
