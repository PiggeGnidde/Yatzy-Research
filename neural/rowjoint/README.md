# Radval och framåtsökning i nordisk Yatzy

S ger 247,66265–247,66383 från tomt protokoll mot Bellmans 248,439989378. L är den minsta syntetiserade varianten här med mindre än en poängs förlust. Båda ryms inom en miljard cykler enligt arkitekturens tidsgräns. Ingen når 10 000 NAND2-ekvivalenter.

| Variant | NAND2-ekv. | Förlust, mittpunkt | Sekunder per parti vid 100 MHz |
|---|---:|---:|---:|
| Forward960 E | 13032 | 1,451 | 28,36 |
| T, liten korrigering efter tredje kastet | 13579 | 1,471 | 28,36 |
| Z, heltal med 13-bitars viktord | 93892 | 0,778 | 29,73 |
| Q, omtränad med åtta bitar i dolda lager | 82900 | 0,777 | 29,72 |
| S, samma vikter med direkt ackumulering | 67620 | 0,777 | 29,72 |
| L, sex bitar i dolda lager | 61737 | 0,830 | 29,64 |

[Fullständiga resultat](results.csv) · [Grindar](area.txt) · [Cykler och heltalsgränser](audit.log) · [RTL S](dS/chip.sv) · [RTL L](dL/chip.sv)

## Vilket ingrepp hjälpte?

Vi utgår från program 15 i ../forward960, commit 617caab1. Om Bellman väljer rad först när E bestämt sig för bokföring blir förlusten 0,938. Med Bellmans marginalvärden för rader genomgående och de ursprungliga sparvärdena blir den 1,966. De två försöken använder Bellmantabellen och är enbart diagnostik.

rows.cpp genererar 22000 Bellmanpartier med en extra slumpad hand per protokoll. Ett 52–96–64–1-nät med 11200 vikter tränas på radens fortsättningsvärde relativt aktuellt tillstånd inklusive eventuell bonus. Direkt poäng läggs till separat. Indata omfattar öppna rader, radidentitet, antal träffar, bonusläge och härledda avstånd till bonuströsklar. Regler och indatakodning är handkonstruerade.

I flyttal ger enbart omval av rad 1,026. När nätet även värderar varje möjligt slutkast vid omprövning efter andra kastet och jämför med direkt bokföring i samma skala blir förlusten 0,861. Efter första kastet ligger gamla sökmotorn kvar. Vid direkt bokföring utanför den nya omprövningen väljer specialisten rad i en separat genomgång.

joint.cpp mäter sju marginaler på beslut i 6500 partier med specialisten. evolve.cpp varierar villkoren i ett beslutsträd i 16 generationer, 72 platser, tolv överlevande, fem tidspriser. Program 20 ger 0,778 i flyttal. Detta är stegvis samoptimering. Specialisten hålls fast under evolutionen. Grindantal mäts sedan via syntes och ingår inte i mutationsurvalet.

## Komprimering och kontroll

qat.py tränar om med 4, 6 och 8 bitar i de två dolda lagren. Utgångsvikterna har separat skala och ryms i nio signerade bitar. Alla lagras i ett gemensamt 13-bitarsformat med fasta nollor som syntesen kan förenkla. Fyrabitarstestet ger 1,118 i heltal och syntetiserades inte. S och L summerar utgångsbidragen direkt när varje aktivering i andra lagret är klar. Därmed försvinner den andra registerbanken. T använder en inlärd korrigering med upp till 180 poster i det gamla nätet.

GE är NAND + NOT + 9 × DFF för hela beslutsmotorn, inklusive program, logik för indata och urval samt hårdkodade vikter. Klockträd, pads och lagring av externt stabila indata ingår inte. Yosys/ABC jämför före och efter grindmappning vid registergränserna. Se summary för varningar om odrivna nät. Verilator kontrollerade drag, värde och cykler i 11 fall för Z och 14 vardera för S och L. Ingen fullständig formell verifiering eller fysisk timinganalys gjordes.

Den seriella specialisten gör en multiplikation och ackumulering per vikt. Efter första kastet tillkommer högst 15 × 11203 cykler för nytt radval utöver Forward960:s gräns. Efter andra kastet kan den värdera alla 1682 grupper. audit.py ger gränserna 990326833, 289268173 och 168045 cykler efter respektive kast. Sannolikhetspropageringen i play.cpp utelämnar tillstånd med massa högst 1e-9 och räknar 0–400 återstående poäng för denna massa. Intervallen avser denna trunkering. Snittid och längsta observerade beslut gäller besökta tillstånd.

## Reproduktion

Kör bash reproduce.sh med Linux, g++, OpenMP, NumPy, Python 3, pyosys 0.72 och verilator-cli 5.54. Filerna .b64 innehåller little-endian float32. Kör bash reproduce.sh train för omträning som skriver över lokala resultat. För separata simuleringar ska weights.hex för rätt variant ligga i simulatorns arbetskatalog. S och L har samma RTL och olika viktfiler.
