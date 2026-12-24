# Yatzy från tärningar till beslut

Vi minimerade kostnaden för ett helt beslut med kravet att förväntad slutpoäng från tomt protokoll ska vara minst 247,439989378. Bellman får 248,439989378 i nordisk Yatzy. Motorn i [chip.sv](chip.sv) läser fem osorterade tärningar, lediga rader, övre delsumma och antal omkast kvar. Den lämnar en mask av tärningar att behålla eller en rad att skriva. Se [gränssnitt och cykelräkning](FORMAT.md).

![Kretskostnader](area.svg)

## Resultat efter syntes av hela hierarkin

| Del | NAND2 | Inverterare | D-vippor | NAND2-ekvivalenter |
|---|---:|---:|---:|---:|
| Indatakodning, bonusfunktioner, radpoäng och nyckel vid lika värde | 11 720 | 5 834 | 64 | 18 130 |
| Nät med fasta vikter, aktiveringar och register | 7 994 | 3 741 | 378 | 15 137 |
| Uppräkning av alternativ, kontroll, jämförelse och svar | 706 | 402 | 66 | 1 702 |
| **Totalt** | **20 420** | **9 977** | **508** | **34 969** |

Det slutliga 12-bitarsformatet gav 247,44923579–247,44923842 poäng. Förlusten är cirka 0,99075. Se [slutkontrollen](tight). Gränserna gäller bortklippt sannolikhetsmassa, med normal avrundning i double. [Syntesrapport](results/hierarchy.txt) och [komprimerad nätlista](results/gates.v.gz) innehåller utfallet från den sammanhängande kretsen.

Kostnadsmåttet är en explicit konstruktionsregel. En inverterare räknas som en NAND2 med hopkopplade ingångar. En D-vippa får vikten nio, motsvarande två lås à fyra grindar och en lokal klockinverterare. Enable och synkron reset realiseras av logik som ingår i räkningen. Alternativa priser I och D ger direkt 20 420 + 9 977 I + 508 D. Detta är en teknikoberoende jämförelse, inte uppmätt kiselarea. Inga padceller, klockträd, scan, fysisk routing eller matningsnät ingår.

## Vad evolutionen valde

Vi återanvände de tränade [b6-vikterna](b6.bin) från föregående arkitektursökning. Evolutionen här sökte bland sätt att bygga hårdvaran för nätet. Det har 64 indata, två dolda lager med 23 respektive 21 neuroner och ett utvärde per alternativ. Alla 1 976 fyrabitarsvikter är hårdkodade och syntetiseras till logik. Modellen behöver ingen extern vikttabell. Den använder heltal, en styckvis linjär aktivering och fasta uppslag för bland annat inversa kvadratrötter.

Genomet 011012 i huvudsökningen kodar i ordning precisionsval, viktadressering, registerorganisation, multiplikationsmetod, omkodning av vikterna och indatakodare. Den slutliga varianten har 12-bitars lagring med fem bråkbitar, bredare ackumulator, adresser byggda av lager, neuron och ingång, roterande register, multiplikation efter avkodning, Gray-kodade belopp och en bitbreddsbegränsad kodare som delar beräkningar över sex steg. Nätet gör en viktoperation per cykel. Ingen framtida tärningsfördelning eller Bellmantabell behövs under spel.

I [sökningen](search.py) utvärderas tio olika kandidater per omgång i fem omgångar. Fem eliter bildar föräldrapool för korsning och mutation med slumpmässiga tillskott. Fitness är summan av de separat mappade delarnas kostnad om poängvillkoret är uppfyllt, annars oändlig. Identiska block återanvänder syntesresultat. Fyra talformat i huvudsökningen klarade gränsen. Tre smalare alternativ undersöktes därefter med vinnarens övriga gener. Ingen global optimalitet är visad.

[Huvudsökning](search.csv) använder Yosys 0.72 och ABC med strash, dc2 och map. Modellsumman för huvudsökningens vinnare blev 35 473. Den gav 35 544 i samlad syntes. Därefter sänkte vi bredden till tolv bitar med bibehållna sju heltalsbitar inklusive tecken och fick 34 855 i modellsumma. En separat syntes med chip som toppmodul gav 34 969 med samma recept. ABC:s optimering av logik påverkas av nätlistans ordning. Vi rapporterar det senare värdet för hela kretsen. [Första sökningen](fast/search.csv) använde strash och map utan dc2. Båda sökningarna använder samma slumptalsfrö. Kör dem i separata kataloger eftersom skriptet återanvänder befintliga delsynteser.

## Validering

| Lagring | Bråkbitar | EV-intervall, avrundat utåt | Delkostnad summerad |
|---|---:|---:|---:|
| 11 bitar | 4 | 247,3973–247,3987 | 34 379 |
| 12 bitar | 5 | 247,44923–247,44924 | 34 855 |
| 12 bitar | 6 | 247,4507–247,4520 | 35 108 |
| 13 bitar | 6 | 247,4634–247,4635 | 35 473 |

De tre minsta varianterna jämförs i [narrow.log](narrow.log). Den sammanhängande 12-bitarskretsen med fem bråkbitar klarade [1 024 beslut](results/full.log) på totalt 68 446 844 klockcykler utan avvikelser.

[check.cpp](check.cpp) använder hårdvarans kvantisering och driver sannolikhetsmassa framåt på alla tärningsutfall längs modellens egna beslut. Varje tillstånd som kastas bort kan bidra med högst 400 ytterligare poäng. Vi räknar med de redan intjänade poängen och använder 400 gånger den borttagna massan som felgräns. Råfilerna v6, v7, v8 och v10 anger nät, avklippning, antal behandlade tillstånd, undre EV, övre EV, borttagen massa och kontrollsumma. Filerna v4-11, v5-12 och v6-12 anger de extra försöken med bråkbitar och total bredd i filnamnet.

[verify.cpp](verify.cpp) jämför den genererade RTL-koden med C++ i Verilator 5.054. Den smala seriella kodaren kontrollerades på 100 000 kandidater med 64 signaler per kandidat samt radens poängjustering. Hela beslutsmotorn testas på 252 sorterade händer i alla tre kastlägen med tomt protokoll, slumpad tärningsordning samt 268 slumpade tillstånd. Både beslut och internt vinnarvärde måste överensstämma. Detta är testbaserad verifiering av RTL. Den mappade nätlistan har strukturellt kontrollerats av Yosys. Ingen formell ekvivalenskontroll eller tidsverifiering har utförts.

## Reproduktion

Använd Linux, g++ med OpenMP, Python 3.12, pyosys 0.72 med ABC och Verilator. Kör i en arbetskopia. För en snabb kontroll av den levererade RTL-koden kör bash full.sh. För hela experimentet kör bash reproduce.sh. Sätt VERILATOR till namnet på exekverbara filen om den heter verilator-cli. För att återskapa den första sökningen kopieras fast/map.py över map.py i en ren arbetskopia utan runs-katalog. Kör python search.py följt av python whole.py utan argument. Kommandot python whole.py opt använder dc2 för den slutliga hierarkin.
