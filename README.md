# ksp-proboj-2024-jar

# Čo je to Proboj a ako funguje? 

Proboj, skratka pre progamátorský boj, je aktivita z KSP sústredení, kde hráči (vy) programujú vlastného bota, ktorý
súťazí v predom pripravenej hre. K hre je taktiež pripravený template bota, ktorý zvláda komunikáciu so serverom a nejaké
užitočné funkcie. Taktiež obsahuje veľmi jednoduchý príklad jednoduchého bota, ktorého môžete dalej upravovať.

Počas nasledujúcich **dvoch** dní bude bežať proboj. Na stránke %TODO budete vedieť submitovať vášho bota. Tu sa tiež budú pravidelne odohrávať hry s ostatnými botmi. Za ne budete dostávať nejaké body, ale v 2. deň niekedy ráno sa zresetujú. Po konci sa zbehne veľmi vela hier s väčšou váhou ako tie odohrané doteraz.

Na [discorde](https://discord.gg/gQbYEexx) budeme posielať pravidelné updaty o zmenách v proboji.

## Ciele

Zabaviť sa a vyskúsať si niečo pekné nakódiť.

A pre tých kompetetívnejších z vás: Počas hry (matchu) bude váš bot získavať body za rôzne úkony (vid. pravidlá) počas hry. Tieto body sa sčítavajú medzi hrami (matchmi). Kto bude mať na konci najviac bodov, vyhráva.

# Pravidlá hry

## Krátky opis hry

Počas hry získava váš tím **body**. Body sa získavajú za kontrolu **zón** - každé kolo dostane hráč, ktorý ju ovláda, istý počet bodov.
Na jednej mape proti sebe bojuje 2 alebo viac tímov, v každom sa nachádzajú 3 boti.

Cieľom vášho tímu je teda obsadiť a udržať tieto **zóny** a poprípade popri tom eliminovať nejakých botov z iných tímov.

Hra sa hrá na kolá, v jednom kole vie každý bot spraviť niekoľko akcií.

## Ako vyzerá mapa ?

Map je mriežka, v ktorej sa nachádza niekoľko rôznych typov políčok. Nachádzajú sa na nej aj špeciálne oblasti: **spawn pointy** a bodové **zóny**. Každý bot má priradený jeden **spawn point**, kde začína hru a oživuje sa, keď zomrie. Spawn pointy botov z rovnakého tímu sú pri sebe. Ostatné políčka si vysvetlíme neskôr.

## Čo je to vlastne bot

Bot je program, ktorý hrá túto hru. Teda na vstupe dostane aktuálny stav hry a rozhodne sa, aký bude jeho ďalší ťah. Máme pre vás predpripravené šablóny v jazykoch `c++`, `python` a `rust`, nech sa nemusíte zaoberať s hlúposťami ako komunikácia so serverom atď.

Váš tím pozostáva z 3 botov. Vaši boti spolu ale **nedokážu komunikovať** (až na jednu výnimku). Čo to pre vás znamená je, že sa každý z vašich botov spustí ako samostatný proces a komunikovať budú môcť len pomocou nami sprostredkovaného protokolu (ako ho využijete je len na vás).

## Ako sa správa v hre

Bot má tvar nejakej súvislej oblasti políčok (štvorec 3x3) so stredovým políčkom. Toto stredové políčko je jeho hlava, z ktorej strieľa a pozerá sa.

Bot má zopár dôležitých statov:
- **aktuálne životy**, ktoré keď klesnú pod 0, tak zomrie
- **shoot cooldown**, počet kôl, dokým môže znova vystreliť
- **vision range**, vzdialenosť, po ktorú dovidí

Teda váš bot má obmedzený výhľad. Jeho videnie je blokované stenami. Teda keď si nakreslíme úsečku, medzi hlavou bota a stredom políčka, tak je viditeľné len vtedy, ak táto úsečka nepretína **stenu**.

Bot dokáže robiť nasledovné 3 akcie:

### Hýbať sa

Počas jednej akcie hýbania sa stred daného bota môže presunúť na jedno zo 4 s ním hranou susediacich políčok (samozrejme sa s ním pohnú aj ostatné políčka jeho tela). Na každé z políčok, na ktorých sa bot teraz nachádza, musí vedieť stúpiť, inak sa pohyb neuskutoční.

### Pripnúť k políčku štítok

Toto je jediná forma komunikácie medzi vašimi botmi. Váš bot môže raz za kolo k ľubovoľnému políčku na mape pripísať nejaké číslo menšie ako **4** %TODO. Toto číslo uvidia v nasledujúcom kole **všetci** vaší boti, bez ohľadu na to, ako ďaleko od tohto bota alebo políčka sú.

### Vystreliť na ľubovoľné políčko na mape

Každý bot dokáže zo svojho stredu vystreliť náboj, ktorý poletí po priamke priamo na cieľové políčko. Následne niekoľko ťahov musí prebíjať, teda nedokáže strieľať.
Náboj sa postupne presúva po tejto polpriamke niekoľko ťahov (**ttl**), v každom ťahu prejde **speed** políčok. Ak sa v nejakom kole jeho trajektória pretína s botom, tak ho zasiahne. Ak niekedy narazí do **steny**, tak svoj let skončí.

% obrazok bulletu

## Herné mechaniky


### Políčka

Existujú tieto typy políčok:
- **Prázdne políčko**
- **Stena** - blokuje náboje, viditeľnosť a pohyb
- **Voda** - blokuje len pohyb, náboje cez ňu letia
- **Krík** - keď sa v ňom nachádza bot, tak ho nie je vidno zo vzdialenosti väčšej ako **7** políčok
- **Zóna**
- **Spawn point**

### Zóny

Zóny majú tvar kruhu so stredom v políčku typu **Zóna** s polomerom **7** a hodnotou **15 / 20 / 25** bodov za kolo. Každé kolo dostane tím, ktorý má v zóne najviac botov **score** bodov. Ak sú takéto tímy 2, tak body nedostane nikto.

### Respawn pointy a oživovanie

Po tom, čo bot zomrie sa po **8** kolách ide oživovať. Oživuje sa na jemu pridelenom **spawn pointe**. Ak sa ale náhodnou stane, že políčka, na ktorých sa chce objaviť sú obsadené inými botmi, tak všetci títo boti zomrú a respawn práve sa spawnujúceho bota sa presnie na nasledujúce kolo.

### Rôzne classy

| Class (ID) | HP | Vision | Cooldown | Bullet Speed | Damage | TTL | Max Range | Poznámka |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| **ShooterBot** (1) | 15 | 26 | 5 | 6 | 4 | 5 | 30 | Univerzálny strelec s najdlhším dostrelom |
| **HealerBot** (2) | 20 | 36 | 3 | 10 | -2 | 3 | 30 | Podpora a scout s najväčším dohľadom |
| **BomberBot** (3) | 12 | 24 | 7 | 5 | 7 | 4 | 20 | Bomba letí ponad steny, výbuch 3×3 |
| **MinerBot** (4) | 26 | 14 | 6 | 0 | 11 | 30 | 0 | Tank, kladie míny pod seba |