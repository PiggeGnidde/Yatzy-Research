# Kort betänketid i nordisk Yatzy

25 december 2026. Referensen är Bellmans 248,439989378. Målet är minst 247,439989378 med färre än 10 000 NAND2-ekvivalenter för beslutsmaskinen. Inget av försöken når båda målen.

| Variant | EV för helt spel | NAND2-ekv | Längsta beslut vid 100 MHz |
|---|---:|---:|---:|
| Direkt med ursprungliga vikter, 11 bitar | 244,1590–244,1598 | ej syntetiserad här | |
| Föregående c11, se ../ahead | ≈245,133 | 9 903 | 79,58 s |
| direct, fyra bonuslägen | 245,3191–245,3200 | 9 331 | 14,52 ms |
| eight, åtta bonuslägen | 245,3276–245,3285 | 9 753 | 14,52 ms |
| swift, fyra lägen och tre kandidater | 245,9377–245,9386 | 12 201 | 545,45 ms |
| full, fyra lägen och samtliga utfall efter andra kastet | 246,2185–246,2194 | 10 609 | 79,58 s |
| Båda omkasten, åtta lägen, högre precision | 246,6470–246,6481 | bara mjukvara | |

## Beslutsregel

Utgångspunkten är jbase och den seriella c11-kretsen i base.sv. För varje möjlig bokföring i ettor till sexor beräknas återstående poäng till bonus efter draget, d, och summan av kvarvarande öppna valörer, R. Fyra lägen anger om bonusen redan är säkrad, kräver högst 3R, kräver mer men högst 5R eller blivit omöjlig. Åttalägesversionen delar upp området kring 3R finare. Indelningen är handgjord. Korrigeringarna per valör, antal och läge har tränats mot Bellmans dragvärden på 32 000 spel med fem svep av koordinatoptimering. De adderas till den gamla korrektionen i syntesen. Inga Bellmantabeller ingår i kretsen.

Swift rangordnar efter andra kastet alla 31 positionsmasker i tre svep och väljer tre olika kombinationer av sparade tärningar. För varje kandidat prövas 6 eller 36 utfall och bästa öppna rad för varje utfall. Vid fler än två omkastade tärningar är detta en fast approximation med balanserade marginaler. Medelvärdet avrundas nedåt och jämförs även med att skriva direkt. Övriga kast använder direktbeslut. Plain är en synteskontroll av samma söklogik utan bonuskorrektion.

## Mätning

dp.cpp propagerar sannolikhet för hela spel genom alla kast under respektive policy. Tillstånd med massa högst 1e-9 utelämnas. Intervallen använder noll respektive 400 möjliga återstående poäng för denna massa, med normal flyttalsavrundning. I *.ev står antal behandlade tillstånd, undre och övre EV, borttagen massa och kontrollsumma sist. deep.cpp beräknar båda omkasten utan 11-bitarskvantiseringen och är en separat mjukvarureferens. screen.log är ett fristående stickprov med 3 200 spel per konfiguration. Kolumnerna anger modell, antal kandidater, utfallstak (0 ger full uppräkning), spel, EV skattat via Bellmanförlust, standardfel, antal utfall per andrabeslut och förlustbidrag för kast 1–3.

area.txt anger namn, ekvivalenter, DFF, NAND och inverterare. Vikterna är 9, 1 och 1. Hela beslutsvägen från fem råa tärningar, öppna rader, övre summa och omkast kvar till sparmask eller rad ingår, även konstanter, inmatningskodning, styrning och val. Extern protokollföring, klockträd, I/O-celler och fysisk layout ingår inte. ABC jämför logiken före och efter grindmappning vid registergränserna. Verilator jämför drag och värde i utvalda fall mot C++. Detta är ingen uttömmande verifiering av policyn.

Vid fullt öppet protokoll tar direktbeslut 46 × 31 566 cykler räknat efter start. Swift kräver som mest tre svep av 31 masker, 15 direkta radvärden samt tre gånger 36 utfall med 15 radvärden. Totalt 108 × 31 566 + 3 × (36 × 15 × 31 565 + 37) = 54 544 539 cykler. Tiderna antar 100 MHz. Fysisk timing har inte verifierats.

## Reproduktion

Kör bash repeat.sh i denna katalog med Linux, GNU C++17, OpenMP, Python, Pyosys 0.72 med yosys-abc samt Verilator 5.054. Sätt VERILATOR=verilator om binären heter så. Använd en separat arbetskopia eftersom skriptet återskapar loggar och tabeller. För enbart direct från sparade vikter räcker bash build dp följt av ./dp 1e-9 11 0 36 b4 och bash map.sh direct direct bonus. Samma standardbibliotek för C++ rekommenderas för att få samma permutationer i samples.sv.
