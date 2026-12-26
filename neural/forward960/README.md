# Forward960 – P0 med begränsad framåtsökning

E når 246,98866–246,98957 poäng från tomt protokoll mot Bellmans 248,439989378. Förlusten ligger inom 1,4504–1,4514 poäng, med avrundning utåt. Högst 990 158 788 klockcykler per beslut enligt den strukturella gränsen. E tar 13 032 NAND2-ekvivalenter. En poäng och 10 000 grindar återstår.

| Variant | Utvärdering | GE | Förlust, mittpunkt | Sekunder per parti vid 100 MHz |
|---|---|---:|---:|---:|
| Ursprungliga P0 i ../micro | Alla ordnade utfall | 11977 | 1,441 | 787,59 |
| P | P0-program med ny motor | 13029 | 1,471 | 32,36 |
| E | Nytt program med samma motor | 13032 | 1,451 | 28,36 |
| F | Högre tidskostnad under träning | 13113 | 1,529 | 10,65 |
| C | Högst 216 utfall per sparmask | 12803 | 1,672 | 27,63 |
| B | Högst 36 utfall per sparmask | 12356 | 2,228 | 2,51 |

## Beslut

Utgångspunkt är neural/micro och dess beroenden vid 3f03df682b83451c55e1675571fb90cceb944481. Samma fasta evaluator, regelkrets och viktlogik används i grundpasset och för hypotetiska utfall. Ingen Bellmantabell i hårdvaran. Indata hålls stabila till done. Utdata 0–30 väljer vilka tärningar som sparas och 32–46 bokför på en rad.

För varje träningstyp används 6500 simulerade partier med P0-programmet i motsvarande motor. Sju sökmarginaler utvärderas mot Bellman i besökta lägen. evolve.cpp varierar sju bitvillkor i ett beslutsträd med tre nivåer via mutation och korsning. Varje löv väljer marginal efter lokal förlust plus tidskostnad. 16 generationer, 72 platser, tolv överlevande, fem tidspriser. Program 15 (E) och 18 (F) finns i programs, numrerade från noll. Evolutionen väljer när och hur brett man söker. Grupperingen, villkorsuppsättningen, budgetkontrollen och återanvändningen är konstruerade för hand.

När de två bästa distinkta sparvalen ligger nära varandra gör kretsen ett separat pass för att räkna arbetet. Om det blir för dyrt halveras marginalen nedåt tills den ryms eller direktvalet får stå kvar. Alla 31 masker räknas, även om samma valörer återkommer. Vid omprövning används samma neuronmotor för nästa kast. Efter första kastet värderas både sparval och bokföring i nästa läge. Efter andra kastet värderas bara bokföring. Urvalet av nästa drag är fortfarande approximativt.

## Tidsgräns för P, E och F

För d nya tärningar finns C(d+5,d) sorterade utfall. Räknaren besöker alla 6^d ordnade följder men startar bara nätet för en sorterad följd. Värdet adderas d! / ∏ nᵢ! gånger. En delad summerare och upprepad heltalsdivision med sex ger samma medelvärde, avrundat nedåt, som full enumeration av de kvantiserade värdena. Gammal och ny policy kan välja olika drag när budgeten begränsar sökningen.

bound.py räknar igenom maskerna och verifierar vikterna i den matematiska modellen. Alla rader öppna ger störst kostnad. Efter första kastet blir summan av högst sex budgetpass, grundpass, slutpass, radval och styrning 6 436 274 cykler. Till detta kommer högst 960 × 1 024 672 cykler för nätet och 37 394 för utfallsräkning, viktning och division. Efter andra kastet ryms alla 1682 grupper. Efter tredje görs inget sökpass. Se bound.log för alla gränser. Detta är en härledd övre gräns för arkitekturen. Ingen fysisk timinganalys eller formell verifiering av hela tillståndsmaskinen.

## Kontroll och reproduktion

evaluate.cpp propagerar sannolikhet över hela spelet utan omstarter. Vid tillståndsmassa högst 1e-9 utelämnas återstående spel och 0–400 möjliga ytterligare poäng ger intervallet. Redovisad snittid utesluter det utelämnade arbetet. results-new.csv skiljer högsta besökta cykelantal från gränsen i bound.log. De sista kolumnerna i råfilerna .ev gäller sökning efter första kastet.

GE är NAND + NOT + 9 × DFF inklusive indata, beslut, program, vikter och sökstyrning, exklusive klockträd och pads. Yosys/ABC kontrollerar ekvivalens vid registergränser före och efter grindmappning. Se summary för varningar om odrivna nät. Verilator jämför E mot C++ på fem beslut med direktval, budgetavslag och sökning efter båda kasten, se dE/test.log. Endast E testades i RTL här.

Kör bash run.sh med Linux, g++, OpenMP, Python 3, pyosys 0.72 och verilator-cli 5.54. bash run.sh train återskapar även Bellmanvärden och program, vilket skriver över resultaten. Förändrad sökordning kan ändra programmen. Färdig RTL finns i dE/chip.sv.
