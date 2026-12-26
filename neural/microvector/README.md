# Evolverad mikrokod för Yatzy

Bäst i den här sökningen blev tune1 med en skattad Bellmanförlust på 14,93 poäng per parti. Det är fortfarande långt till en poäng. Vi utgick från child1 i neural/mono vid commit 20ad2297 och behöll dess gränssnitt, regellogik, poängberäkning och seriella neuron. Mikrokoden är specialiserad på vektoroperationer. Instruktionsformat, funktioner och draguppräkning är handkonstruerade.

## Slutprov

6 000 nya partier per modell, samma startfrön från 11942000. Standardfel avser medelförlust. Underlag i holdout.ev, three.ev och area.txt.

| Modell | Varv | NAND2-ekv. | Förlust ± standardfel |
|---|---:|---:|---:|
| child1, tidigare vikter | 3 | 8787 | 20,98 ± 0,16 |
| best2, evolverat program | 4 | 9353 | 19,88 ± 0,16 |
| uniform, alla uppdateras | 4 | 8922 | 21,33 ± 0,18 |
| three, tre vanliga uppdateringar | 3 | 8857 | 15,79 ± 0,14 |
| flat, selektiv sista uppdatering | 4 | 9341 | 15,96 ± 0,15 |
| tune1, evolverat program med ny träning | 4 | 9426 | 14,93 ± 0,15 |
| long, sista instruktionen repeteras | 7000 | 9653 | 14,93 ± 0,15 |

Kontrollerna uniform, three och flat utgår från samma best2-vikter och svåra exempel som tune1. three tar bort regular-modellens avslutande tomma instruktion. Träningen varierar antalet repetitioner av en aktiv slutoperation. En träningskörning per variant gör att spridning mellan träningsfrön är okänd. Skillnaden mot child1 omfattar både ny träning och mikrokod.

## Instruktioner och konvergens

Ett programord innehåller 16 bitar för uppdatering, 16 för nollställning och två för förstärkning. Omarkerade komponenter behålls. Varje varv läser föregående tillstånd och skriver ett nytt. Vikter och program syntetiseras som fast logik. Ingen skrivbar program-RAM. För tune1 blir programmet följande med index från noll.

| Varv | Uppdatera | Nollställ | Återkopplingsfaktor |
|---|---|---|---:|
| 1 | alla | inga | 1 |
| 2 | alla utom 11 | inga | 1 |
| 3 | alla | inga | 0,5 |
| 4 och senare | 11 och 13 | inga | 1 |

Vid repeterad slutoperation är 14 komponenter konstanta. Enda återstående kopplingen mellan de två aktiva är 11 till 13, med vikt 3/32. Komponent 11 är därför färdig efter varv 4 och komponent 13 senast efter varv 5. bound.py kontrollerar detta mot vikterna. Ingen ytterligare beräkning ändrar tillståndet efter varv 5. På 20 000 slumpade, delvis spelmässigt oåtkomliga lägen gav varv 4 och 7000 samma drag. Det är ett stickprov. drift.log och tunedrift.log visar antal kandidatberäkningar per första oförändrade slutsteg, 7001 betyder ingen påvisad fixpunkt inom budgeten.

Cykler efter start i värsta fall är 46 × (16 × T × 173 + 128). Även komponenter som behålls tar tid. För 4 respektive 7000 varv blir det 515 200 och 891 301 888 cykler. C++ hoppar över återstående identiska steg vid fixpunkt. RTL räknar alla. 100 MHz är antaget. GE = NAND + NOT + 9 × DFF för hela beslutsmotorn inklusive indata och urval, utan pads och klockträd. ABC jämför logik vid registergränserna efter mappning, se summary även för varningar om odrivna nät. Verilator jämför värde, drag och cykler för 64 best2- och 48 tune1-beslut. Långtestet av RTL använder marathon med best2-vikter. long utvärderas i C++ och syntes.

## Reproduktion

Kör bash run.sh med Linux, g++, OpenMP, Python 3, NumPy, pyosys 0.72 och verilator-cli 5.54. bash run.sh train tränar om och skriver över resultat. Vikter och sökordning kan variera mellan plattformar. bound.py verifierar den sparade vinnaren och kan då behöva omprövas.

evolve.py muterar program i sex generationer med sex kandidater vardera. 5200 Bellmanpartier ger träningspar. Urvalet använder prediktionsfel, stabilitet vid extra upprepningar och en längdterm. Fyra finalister och två kontroller tränas längre. Efter spelprov väljs best2. hard.cpp blandar modellens och Bellmans drag under 6000 träningspartier och samlar bådas fyra högst rankade alternativ, med möjliga dubbletter. tune.py tränar på fördelningen över dessa drag. Syntes används för budgetkontroll efter sökning. screen.ev och tune.ev använder 2000 partier, final.ev gäller första etappen.

EV-kolumner är modell, antal, medelförlust, standardfel, faktiskt poängsnitt och förlustbidrag per kast. Förlust är summerade optimala Q-skillnader på modellens egna banor. Dess väntevärde är 248,439989378 minus förväntat resultat. area.txt listar modell, GE, DFF, NAND, NOT. Se dtune1/chip.sv för färdig RTL.
