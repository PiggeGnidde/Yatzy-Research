# Pixel – delad aritmetik för nordisk Yatzy

Minsta verifierade konstruktionen i denna sökning under en poäng är fold3. Hela beslutsmotorn tar 24 560 NAND2-ekvivalenter mot 61 737 för RowJoint L. Vi sparar 37 177 ekvivalenter, 60,2 procent. Målet under 10 000 kräver att minst 14 561 till försvinner.

[Resultat](results.csv) · [Grindar](area.txt) · [Kontroll av cykler](audit.log) · [RTL](dfold3/chip.sv) · [Vikter](dfold3/weights.hex)

| Variant | Storlek på dolda lager | Aktiveringar i första lagret | GE | Förlust, mittpunkt |
|---|---|---:|---:|---:|
| RowJoint L | 96 × 64 | 16 bit | 61737 | 0,830 |
| ms48 | 48 × 24 | 12 bit | 32895 | 0,907 |
| mr36 | 36 × 16 | 12 bit | 29524 | 0,952 |
| mr32 | 32 × 16 | 12 bit | 27975 | 0,961 |
| pack3 | 32 × 16 | 9 bit | 25333 | 0,991 |
| fold2 | 32 × 16 | 10 bit | 24936 | 0,980 |
| fold3 | 32 × 16 | 9 bit | 24560 | 0,992 |

Pack3 och fold3 har identisk aritmetik. Skillnaden i sista decimalen beror på trunkeringen i helspelsberäkningen. Jämförelsen gäller denna sökning och referensen i ../rowjoint vid 2349e8c4.

## Tre försök

1. Destillation från RowJoint med Bellmanvärden som kompletterande mål. Studentmodellerna använder 52 indata med binär skalning. distil.py ger lärarnätet vikt 0,65 och kör 55000 uppdateringar. refine.py ger lärarnätet vikt 0,35 och kör 105000 uppdateringar med ett annat startfrö. Båda använder 22000 Bellmanpartier från rows.cpp. De 32 × 16 vikterna i andra lagret ingår i totalt 2192 vikter. Ytterligare beskärning med 35–60 procent gav över en poäng i första urvalet.
2. symbol.cpp utvecklar 96 additiva heltalsuttryck för felet i P0:s radvärde. Varje uttryck kombinerar tre tröskeltester med en boolesk tabell. På 2200 partier blev förlusten 1,718 ± 0,043 standardfel. Därför stannade det spåret vid mjukvarutest. Uttrycken finns i expressions. Klockkostnaden i denna diagnostik är en platshållare och används inte som resultat.
3. serial.py använder en gemensam 24-bitars adderare för specialistens seriella produkter och den ursprungliga sökmotorn. rotate.py ersätter adresserade aktiveringar med ett roterande register. fold.py lånar P0:s h, z, sum och räknarbitar medan specialisten arbetar. I fold3 används 496 vippor, 14260 NAND och 5836 inverterare. Vikterna ligger i fast ROM. Ett ord har en teckenbit och åtta magnitudbitar, med åtta seriella steg i dolda lager och nio i utgången.

## Mätning

Spel från tomt protokoll utan omstarter. Program 20 styr sökningen. screen.cpp summerar lokal Bellmanförlust på 2200 spel per kandidat. För slutprovet propagerar play.cpp sannolikhetsmassan genom alla 15 omgångar. För fold3 används cutoff 1e-10. För kvarvarande utelämnad massa 1,4464e-7 sätts återstående poäng till intervallet 0–400. Det ger EV 247,44820047–247,44825833 mot referensen 248,439989378. Intervallet avser trunkeringen i den numeriska modellen. Övriga slutprov använder 1e-9. Testet av bred sökning i *.wide är enbart diagnostik.

audit_serial.py kontrollerar ackumulatorgränser och arkitekturens cykelbudget. För fold3 behövs högst 990422113, 449624413 och 263325 cykler efter respektive kast. Snittiden 35,22 sekunder per parti och gränsen 9,9043 sekunder per beslut antar 100 MHz. Fysisk timing, pads och klockträd är inte verifierade eller inräknade. GE = NAND + NOT + 9 × DFF för hela beslutsmotorn inklusive indata, viktlogik och urval.

Verilator jämförde 60 beslut för fold3 med C++ avseende val, värde och cykler. 48 av dem varierar bonusläget och testar sista kastet. ABC jämförde nät före och efter grindmappning vid registergränser, se summary även för varningar om odrivna nät. Detta är inte ett fullständigt formellt bevis av RTL mot spelmodellen.

## Reproduktion

Kör bash run.sh med Linux, g++, OpenMP, NumPy, pyosys 0.72 och verilator-cli 5.54. bash run.sh train tränar om med lärarvikterna i ../rowjoint/net.b64 och ersätter lokala resultat. dS/chip.sv är en mall från RowJoint. För simulering av vinnaren ska dfold3/weights.hex ligga i simulatorns arbetskatalog som weights.hex. Använd stabila indata från start till done. Utdata 0–30 väljer sparmask och 32–46 bokför rad.
