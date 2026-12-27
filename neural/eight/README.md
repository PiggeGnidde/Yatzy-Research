# Eight – vad kostar dåliga alternativ?

[Helspelsresultat](results.csv) · [Radval](regret.csv) · [Grindar](area.txt) · [Ny RTL](dfast/chip.sv) · [Tidsgränser](limits.log)

Referens [Replay](../replay) från 09f7e9e2139a8f42ea8bd95d04cab0817978ba63. Alla nät arbetar med nordisk Yatzy, program 20, P0 och samma framåtsökning. Målet är högst en poäng från Bellman 248,439989378 med högst en miljard cykler per beslut.

## Experiment med träningsvikter

Ett dåligt alternativ ligger här mer än fem poäng under bästa tillgängliga rad i samma läge, räknat med Bellmans fortsättningsvärde. Det gäller 68,14 % av 5 280 000 radalternativ från 22 000 optimala partier med ett extra slumpkast för varje radval. Före ändringen står de för 24,06 % av summan av träningsvikter. Dessa andelar säger inget direkt om andelen av kretsytan. Alla rader använder samma logik.

Vi finjusterar Replays 52 × 32 × 16 × 1-nät i 26000 steg med samma startvikter, frö och minibatcher. Control har tidigare viktning. Ignore multiplicerar träningsvikten för dåliga alternativ med 0,02. Pair använder dessutom ett parvist straff mot den optimala raden när nätets marginal är för liten, viktat med Bellmanförlust upp till två poäng. Valideringsmåttet för att välja checkpoint är samma viktade absoluta fel för alla. Den tidigare modellen Replay är en separat referens utan denna finjustering.

| Maximalt antal magnituder | Grova fel, kontroll | Grova fel, nedviktning |
|---|---:|---:|
| 128 | 5 | 10 |
| 32 | 7 | 14 |
| 16 | 18 | 34 |

Jämförelsen gäller samma 7500 grupper av radalternativ i slutet av datamaterialet. Utvärderingen är diagnostisk och överlappar valideringen för modellval. Den mäter radval i givna lägen, inklusive slumpkast. Helspelsresultaten propagerar i stället sannolikhetsmassan från tomt protokoll längs varje policys egna beslut. Se results.csv för förlustgränser vid utelämnad massa värderad till 0 respektive 400. Cutoff 1e-9 för nya vikter, 1e-10 för Replay och fast. Intervallen gäller numerisk trunkering. En enda träningsseed ger ingen uppskattning av variation mellan träningskörningar.

## Komprimering

Book16, book32 och book64 inför under 8500 steg en gemensam icke-linjär ordlista för absolutvärden i de två dolda lagren. Tecken lagras separat och 16 utgångsvikter har full precision. Thin16 och thin32 upprepar samma försök med nedviktning. rom.py genererar RTL med avkodning av använda magnituder. Namnen anger kapacitet.

rank.py väljer delmängder av singularvektorer i första viktmatrisen genom evolution med 20 individer och 18 generationer per rang. Fitness är viktat absolut fel på 4096 rader. Faktorerna kvantiseras och produkten återkvantiseras före spel. Det är ett mjukvarutest av rekonstruktionsfelet. Ingen faktoriserad hårdvara ingår. Rang 8, 12, 16, 19 gav 10,20, 5,70, 2,52 respektive 2,05 poängs skattad förlust på 2500 spel per kandidat. Detta utesluter inte andra faktoriseringar eller omträning av faktorerna.

## Hårdvara

Efter Replays hopp över nollor återstår 33 aktiva ingångspositioner. 22 har värde 0 eller 128. Deras produkt beräknas i ett steg genom att välja noll eller vikten skiftad sju bitar. Övriga elva använder sju steg vardera. Det ger utrymme för åtta pass med två delsummor i stället för fyra pass med fyra. Vikter, aktiveringar och summeringsordning per neuron bevaras.

8 × 32 × (22 + 11 × 7) + 32 × 16 × 7 + 16 × 9 = 29072 cykler per specialistutvärdering. Sista raden i limits.log ger övre gränser per beslut. GE räknas som NAND + NOT + 9 × DFF för hela motorn inklusive indata, viktlogik och urval. Antagandet 100 MHz är inte verifierat fysiskt. Pads och klockträd ingår inte. ABC jämför före och efter grindmappning vid registergränser, med varningar för odrivna nät i summary. Detta bevisar inte hela spelets RTL mot programmodellen.

## Reproduktion

Kör bash run.sh från neural/eight i en ren utcheckning, eller bash run.sh train för omträning och evolution. Kräver Linux, g++, OpenMP, NumPy, pyosys 0.72 och verilator-cli 5.54. Katalogen work används för mellanresultat. För simulering läggs weights.hex i simulatorns arbetskatalog och indata hålls stabila till done.

## Verifiering och slutsats

Fast gav samma EV-intervall som Replay vid 452246 besökta tillstånd före första kastet. Verilator jämförde beslut, värde och cykelantal för 54 fall med C++, varav 49 efter tredje kastet. auditrom.py kontrollerar identisk ROM för fast, 510 binära produktfall, alla 2192 packade vikter per omtränat nät och gränser för delsummorna. De omtränade modellerna har helspelsberäkning i C++ och grindmappning. RTL-stickprovet gäller vinnaren.

Fast sparar 408 GE med 46 färre vippor och sex fler kombinationsekvivalenter netto. Tidsgränserna är 990594913, 740446813 och 436125 cykler efter respektive kast. Medeltid vid 100 MHz sjunker från 49,01 till 45,31 s per parti. Till 9999 GE saknas 12037.

Vid nedviktning ändrades arean med +134, −138 respektive +89 GE för kapacitet 128, 32 och 16. Inget av dessa tre försök klarade poänggränsen. De små variationerna i logik med nya viktmönster ger inget tillförlitligt mått på antalet grindar för dåliga alternativ. Ingen dedikerad krets för dessa rader fanns att koppla bort.
