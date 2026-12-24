# Yatzy Direkt med fyra bitar per vikt

Kan en direktspelare nå 247,439989378 poäng med högst 1 000 fyrabitarsvikter? Vi fick plats med 992 vikter i 496 byte och nådde 246,790696. Den minsta viktfilen som klarade poängkravet i försöket var [dense24.bin](dense24.bin), 1 068 byte. Den gav 247,458443 poäng. Vi har ingen undre gräns för modellstorleken.

## Prova ett kast

Kör i denna katalog med GCC under Linux. Spelaren behöver ingen Bellmantabell eller internetanslutning.

```sh
bash deploy.sh
./predict24 dense24.bin 65331 1 0 111111111111111
```

Argumenten är viktfil, tärningar, kastnummer 1–3, poäng upptill utan bonus samt lediga rader (1 = öppen). Raderna är ettor till sexor, par, två par, tretal, fyrtal, liten stege, stor stege, kåk, chans och Yatzy. Utdata rangordnar alla möjliga handlingar. Värdena används bara för att jämföra val inom ett beslut. För samma hand i första, andra och tredje kastet sparar dense24 treorna, sparar treorna respektive stryker liten stege.

```sh
bash try.sh
./predict496 locked.bin 65331 1 0 111111111111111
./predict frozen.bin 65331 1 0 111111111111111
```

## Arkitektur och kostnad

För varje tillåten handling bildar spelaren en vektor från bonusläget, lediga rader och handlingen. När spelaren väljer vad den ska spara ingår bland annat antal lika tärningar, vilka rader som kan utnyttja kombinationen, återstående omkast och om tärningarna passar i en stege. För ett radval ingår rad och eventuell förändring av bonusläget. Spelaren lägger till radens ordinarie poäng. Alla handlingar använder samma nät och kan utvärderas parallellt. Ingen sökning över framtida kast sker vid spel.

Nätet har två dolda lager med leaky ReLU (lutning 1/16 på negativa sidan) och en linjär utgång. För dense24 blir det 64 × 24 + 24 × 24 + 24 = 2 136 vikter, inklusive konstant ingång. Varianten locked använder 45 × 16 + 16 × 16 + 16 = 992. De olika modellerna använder delvis olika konstruerade insignaler, se net.h och net2.h. En förändring av resultatet kan därför ha flera orsaker. Det lilla nätet tränades separat. De två mellanstora skapades genom att hela neuroner togs bort ur ett bredare nät under fortsatt träning. Vi låste gradvis vikterna till diskreta nivåer.

Fyra bitar gäller viktlagringen. De två vikterna i varje byte ligger med första vikten i höga halvan. Teckenbiten och tre bitar för belopp väljer en nivå. I dense24, dense26 och frozen är beloppen 0, 1, 2,5, 5, 9, 15, 25 eller 43 delat med 16. I locked är de 0, 1, 2, 4, 8, 16, 32 eller 64 delat med 16. Ingen mask eller modellspecifik skala lagras i filen. Nivåerna och dimensionerna ingår i programkoden. Koden, spelreglerna och arbetsminnet ingår inte i filstorleken. Referenskoden avkodar till float32.

Med 65331 finns 24 delmängder inklusive att behålla alla. Från tomt protokoll räknar vi 23 omkast och 15 radval, alltså 38 kandidater på första kastet. Direkt beräkning ger 38 × 2 136 = 81 168 multiplikationer per sådant beslut. Den gamla modellen TinyFZ kunde beräkna alla prioriteringar med 4 300 nollskilda vikter en gång per tur. Här sparar vi lagring till priset av mer beräkning.

## Reproduktion

[Resultattabellen](results.tsv) innehåller fullständig sannolikhetsutvärdering med flyttal. Från tomt protokoll är Bellmanvärdet 248,439989378 med samma nordiska regler som föregående studie. Alla resultat avser hela partier utan omstart.

- Kör bash check.sh för att rekonstruera viktfilerna med NumPy, testa rundresan och räkna om resultaten med OpenMP. För n24 och n26 utvärderas vikterna med borttagna neuroner nollställda i ursprunglig ordning. compact.py och compact26.py kontrollerar att deras utgående kopplingar är noll innan de tas bort. Nollrader och nollkolumner påverkar inte summan.
- Kör bash train.sh i en arbetskopia för omträning. Detta skriver över vikter i katalogen. Resultaten kan variera mellan kompilatorer och processorer. Den genererade tabellen V och 100 000 lärarpartier i data behövs bara vid träning och simulering.
- Filerna log* innehåller små, brusiga simuleringar från träningen. simres och sim26 innehåller separata simuleringar med 25 000 respektive 20 000 partier. Dessa skattar förlust genom att summera Bellmanförluster längs modellens egna partier. Kolumnerna är modell, antal partier, skattat medelvärde, standardfel och förlust i första, andra och tredje kastet.
- locked, frozen, n24, n26 och p1600 är avkodade träningsresultat. m1 och m2 är förstadier med flyttalsvikter. p1600 har enskilda nollställda vikter och är sparad med alla positioner kvar i binärfilen. Endast hela borttagna neuroner ger kortare filer med detta format.
