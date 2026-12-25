# Yatzy på 15 687 NAND2-ekvivalenter

Nordisk Yatzy, tomt protokoll, inga omstarter. Bellman ger 248,439989378. Alla tre varianterna nedan spelar med samma strategi och beräknas förlora 0,96987–0,97114 poäng per parti. Minsta konstruktionen sparar 3 394 GE jämfört med 19 081. Målet under 10 000 återstår.

| Variant | Multiplikation | GE | Medelcykler per beslut |
|---|---|---:|---:|
| plus1 | Sju steg | 15 687 | 6 408 019 |
| plus3 | Ett till sju steg efter operand | 15 721 | 1 932 815 |
| plus0 | Parallell | 16 118 | 919 013 |

[Alla 31 synteser](results.csv) · [Förväntad poäng](short.ev) · [Cykelmodell](cycles.cpp) · [RTL](plus1/chip.sv) · [Mappning och ekvivalens](plus1/summary)

## Vad ändrades?

Fasta vikter från b6.bin, 64 ingångar med 10 bitar, 23 och 21 dolda neuroner med 12 bitar. Samma räknare och aritmetik återanvänds över flera klockor. En signal på ingång 60 togs bort. Tre tabeller från v8 korrigerar värderingen och aktiveringens svans förenklas från absolutvärde 512. Effekten av de två sista ändringarna är gemensam. Indatakodningen innehåller fortfarande handgjorda Yatzyfunktioner.

ROM-sökningen i evolve.py varierade ordning och layout i sex generationer med tio individer och tre överlevare. Isolerad kostnad gick från 2 852 till 2 778 GE. Hela konstruktioner syntetiserades separat. En extra värdering vid jämna beslut (refine) användes i 2,13 % av besluten i 40 000 spel. Skattningen 247,455 med standardfel 0,0073 motiverade inte 16 990 GE jämfört med best0. Två 11-bitarslager i grundförsöket gav cirka 247,432 (w11.ev).

## Vad ingår?

plus1 innehåller 9 299 NAND2, 3 823 inverterare och 285 vippor. Kostnadsmodellen ger dem 1, 1 respektive 9 GE. Kodaren tar 8 626, vikt-ROM 2 797, nätets aritmetik 2 805 och styrning med beslutsurval 1 459. Fem råa tärningar, öppna rader, övre summa och återstående omkast hålls stabila utifrån. Utgång 0–30 väljer en mask av tärningar att behålla och 32–46 en protokollrad. Externt protokollminne, klockträd, kapsling och fysisk implementation ingår inte. Ingen uppmätt klockfrekvens.

## Kontroll och reproduktion

Kör `bash reproduce.sh` här i en arbetskopia. Linux x86-64, g++ med OpenMP, Python 3, pyosys 0.72 med ABC och Verilator. Sätt VERILATOR=verilator om kommandot heter så. Skriptet bygger Bellmantabellen, räknar poäng, regenererar de tre RTL-varianterna, syntetiserar, testar och räknar cykler. Separat ROM-sökning med `python evolve.py`.

newcheck.cpp propagerar sannolikhet för C++-strategin genom hela spel. Tillstånd med massa högst 1e-9 utelämnas. Intervallet 247,468858–247,470118 lägger till högst 400 poäng gånger bortfallen massa i övre änden. Det täcker trunkering, med förbehåll för flyttalsavrundning. CSV-kolumnen run pekar på motsvarande .ev för delad strategi. Tomt intervall betyder att beräkningen saknas.

Verilator jämförde åtta hela beslut per plus-variant med C++ och 6,4 miljoner indatavärden för plus1. ABC kontrollerade ekvivalens före och efter grindmappning med odrivna BLIF-nät satta till noll. Stickproven ger ingen fullständig ekvivalensgaranti mot C++. CSV anger sammanlagda RTL-cykler i testfallen. Tabellen ovan använder i stället en cykelmodell över 108 644 beslut i 2 500 spel, inklusive upprepade tärningsmasker och överhoppade stängda rader.
