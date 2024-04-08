# ksp-proboj-2024-jar

# Čo je to Proboj a ako funguje? 

Proboj, skratka pre progamátorský boj, je aktivita z KSP sústredení, kde hráči (vy) programujú vlastného bota, ktorý
súťazí v predom pripravenej hre. K hre je taktiež pripravený template bota, ktorý zvláda komunikáciu so serverom a nejaké
užitočné funkcie. Taktiež obsahuje veľmi jednoduchý príklad jednoduchého bota, ktorého môžete dalej upravovať.

## Ciele

Zabaviť sa a vyskúsať si niečo pekné nakódiť.

A pre tých kompetetívnejších z vás: Počas hry (matchu) bude váš bot získavať body za rôzne úkony (vid. pravidlá) počas hry. Tieto body sa sčítavajú medzi hrami (matchmi). Kto bude mať na konci najviac bodov, vyhráva.

# Pravidlá hry

## Krátky opis hry

Počas hry získava váš tím **body**. Hlavný zdroj bodov sú **zóny**, ktoré kým ovládate, konštantne dostávate body (existujú aj iné zdroje bodov, o nich neskôr).
Na jednej mape proti sebe zpravidla bojuje 2 alebo viac tímov, v každom sa nachádza 5 botov.

Cieľom vášho tímu je teda obsadiť a udržať tieto **zóny** a poprípade popri tom eliminovať nejakých botov z iných tímov.

% TODO toto neviem ci uplne plati
Hra sa hrá na kolá, v jednom kole vie každý bot spraviť jednu akciu.

## Ako vyzerá mapa ?

Map je mriežka, v ktorej sa nachádza niekoľko rôznych typov políčok. Nachádzajú sa na nej aj špeciálne oblasti: **spawn pointy** a bodové **zóny**. Každý tím má priradený jeden **spawn point**, kde sa oživujú jeho boti, keď zomrú. 

## Čo je to vlastne bot

Bot má tvar nejakej súvislej oblasti políčok (napríklad štvorec 3x3) so stredovým políčkom. Boti spolu ale **nedokážu komunikovať** (až na jednu výnimku). Čo to pre vás znamená je, že sa každý z vašich botov spustí ako samostatný proces a komunikovať budú môcť len pomocou nami sprostredkovaného protokolu (ako ho využijete je len na vás).

% obrazok bota?
% Stats, hp, vision range, fog of war

Bot teda dokáže robiť nasledovné 3 akcie:

### Hýbať sa

Počas jednej akcie hýbania sa sa stred daného bota môže presunúť na jedno zo 4 s ním hranou susediacich políčok (samozrejme sa s ním pohnú aj ostatné políčka jeho tela). Na každé z políčok, na ktorých sa bot teraz nachádza, musí vedieť stúpiť, inak sa pohyb neuskutoční.

### Pripnúť k políčku štítok

Toto je jediná forma komunikácie medzi vašimi botmi. Váš bot môže raz za kolo k ľubovoľnému políčku na mape pripísať nejaké číslo. Toto číslo uvidia v nasledujúcom kole **všetci** vaší boti, bez ohľadu na to, ako ďaleko od tohto bota sú.

### Vystreliť na ľubovoľné políčko na mape

Každý bot dokáže zo svojho stredu vystreliť náboj, ktorý poletí po priamke priamo na cieľové políčko. Následne niekoľko ťahov musí prebíjať, teda nedokáže strieľať.
Náboj zasiahne eventuálne všetky políčka, ktoré sa pretínajú s polpriamkou začínajúcou v strede bota a prechádzajúcou cez koncový bod. Náboju to ale trvá, preto v jednom kole prejde len časť z týchto políčok. Ak niekedy narazí na hráča alebo stenu, tak svoj let skončí a vyhodnotí sa zasiahnutie cieľa týmto nábojom.
% TODO toto tiež neplatí - bullety majú range

% obrazom bulletu

## Herné mechaniky


### Políčka


### Zóny


### Respawn pointy a oživovanie


### Rôzne classy



## Hodnotenie

Váš tím môže dostávať body z nasledovných zdrojov:

+ **Zóny**: 
+ **Eliminovanie hráčov**: počet zlata, ktoré akutálne má v základni a lodiach.

### Vzorec hodnotenia
