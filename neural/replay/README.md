# Replay – fyra pass genom första lagret

[RTL](dreplay/chip.sv) · [Vikter](dreplay/weights.hex) · [Helspel](results.csv) · [Syntes](area.txt) · [Cykler](auditnew.log)

Utgångspunkt [Kin](../kin) vid d092bd5b1e8e20b39e6738f30506d80120e9060f. Samma nordiska Yatzy, program 20, tomt protokoll, inga omstarter. Målet är högst en poäng från 248,439989378 och högst en miljard cykler per beslut. Hela beslutsmotorn inkluderar indata, viktlogik och urval. Summan räknar en GE per NAND och NOT samt nio per DFF. Fysisk timing, pads och klockträd ingår inte. Håll indata stabila till done.

| Konstruktion | DFF | NAND | NOT | GE |
|---|---:|---:|---:|---:|
| Kin z10 | 485 | 14113 | 5765 | 24243 |
| Replay | 302 | 13920 | 5806 | 22444 |
| Evolution | 486 | 14170 | 5804 | 24348 |
| Delning för övre delen | 485 | 15027 | 6209 | 25601 |
| Delning för Chans | 485 | 14942 | 6262 | 25569 |

## Omräkning

Replay återanvänder z10:s ROM. I varje pass räknas 32 aktiveringar fram en i taget. Varje aktivering används direkt för fyra utgångar i andra lagret. Fyra 23-bitars delsummor roterar genom adderaren. Efter sista aktiveringen läggs gruppens fyra bidrag till utgången. Detta upprepas för alla 16 utgångar. Det gamla registret på 32 × 9 bit försvinner. Nettot är 183 färre vippor och 152 färre kombinationsekvivalenter.

Två grupper med exakt en aktiv ingång vardera gör att 15 + 6 ingångar kan läsas i två steg. Vi behöver 33 av 52 ingångar. Alla magnituder ryms i sju bitar. Totalt (4 × 33 × 32 + 32 × 16) × 7 + 16 × 9 = 33296 cykler per specialistutvärdering. Gränsen efter kast 1, 2 och 3 är 990658273, 847081693 och 499485 cykler. 100 MHz är ett antagande. Se sista raden i auditnew.log. De tidigare raderna avser sökmotorns delberäkningar.

cross.py jämför schemalagda heltalsberäkningar med originalmatriserna på 20000 träningsrader. Verilator kontrollerade val, värde och cykler på 54 beslut, 49 efter tredje kastet. ABC jämförde logiken före och efter mappning vid registergränser för alla fyra konstruktioner, med varningar om odrivna nät i summary. Inget fullständigt formellt bevis av spelet mot RTL.

## Partiell viktdelning

p0/p1 fryser specialistens första lager och tränar en egen bias, 32 × 16 vikter och utgång för preliminära radvärden. p2/p3 finjusterar även första lagret efter 10000 uppdateringar. Totalt 41000 steg per modell. Jämna index skattar P0:s radvärde direkt, udda lägger en korrektion till specialistens skattning. Den ursprungliga omkastbedömningen behålls. Vid delning på alla rader går samtliga över en poäng. p2 och p3 kontrollerades med lägre cutoff.

Mask 63 ersätter de preliminära värdena för ettor till sexor, mask 8192 enbart Chans. Resterande rader behåller P0. Samtliga får fortfarande specialistbedömning vid slutligt radval. Mask 63 såg ut att klara målet i 6000 spel, men föll i helspelskontrollen. Mask 8192 klarar poängkravet. Båda behåller större delen av P0 och kostar mer än z10. route.py genererar dessa två RTL-varianter med sju magnitudbitar och 15376 cykler per utvärdering. Detta är kortare än både den tidigare specialistens 17552 och P0:s billigaste öppna rad med 31616 − 371 × 42 cykler inklusive styrning.

## Evolution

evolve.py utvecklar ett återkopplat nät där varje bit hämtas från föregående vikt eller en konstant, med valfri invertering. 64 generationer med åtta föräldrar och 32 barn, viktade kostnader för restord, ettor och kopplingar. Det bästa nätet använder föregående teckenbit. Antalet ettor i första lagrets lagrade ord sjunker från 4613 till 4333. Syntes gav 105 fler GE än z10. Avkodning verifierades för första lagret i Python. Restord behövs fortfarande för exakt återgivning.

## Reproduktion

Kör bash experiment.sh från neural/replay i en ren utcheckning. Linux, g++, OpenMP, NumPy, pyosys 0.72 och verilator-cli 5.54. Argumentet train regenererar även modellerna från 22000 Bellmanpartier. Katalogen work används för mellanresultat. Kopiera weights.hex till simulatorns arbetskatalog när du kör för hand.

*.ev innehåller antal, skattning, standardfel och bidrag per kast efter filnamnet. *.dp kolumn 7 och 8 ger förväntad poäng vid två värden för borttappad sannolikhetsmassa, 0 och 400. Intervallen gäller trunkering. Klockkolumner gäller endast replay.dp för nya kretsen, strict.dp kommer från tidigare Kin som referens. Poängberäkningarna för p-modellerna använder de nya besluten med äldre klockmodell.

## Resultat i poäng och tid

Replay återger EV 247,4482004697–247,4482583264 vid cutoff 1e-10 på 452246 tillstånd före första kastet. Förlusten blir 0,99173105–0,99178891. Klockmodellens medeltid per parti vid 100 MHz ökar från 35,22 till 49,01 sekunder. Efter andra kastet ökar medeltiden från 1,07 till 2,01 sekunder per beslut. Det observerade längsta beslutet, 968319803 cykler, är kortare än den analytiska gränsen.

Bäst skattning med delning på alla rader fick p3 med förlust 1,03636–1,03768, tätt följd av p2 med överlappande intervall. För mask 63 fick vi 1,00270–1,00407, för 8192 fick vi 0,99205–0,99336. De två maskerna använder p0. Att minska antalet rader som får en ny värdering behåller mer av den gamla policyn. Det är därför ett svagare test av viktdelning.

För mask 63 och 8192 jämfördes vardera 14 beslut med C++ i Verilator, nio efter tredje kastet, fyra efter andra och ett efter första. Se test.log och more.log i respektive katalog.
