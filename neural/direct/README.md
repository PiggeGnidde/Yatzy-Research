# Yatzy Direkt

Målet är högst en poängs förlust i väntevärde från tomt protokoll mot Bellmans 248,439989378 i nordisk Yatzy. Fem tärningar, 15 rader, högst tre kast, bonus 50 vid minst 63 upptill, två olika par, olika valörer i kåk, ingen joker eller extra Yatzybonus. Ingen omstart. Koden game.cpp definierar poängen.

## Spelaren

Nätet använder 64 deterministiska indata från protokoll och bonusläge. Se encode i direct.cpp för definitionen. De inkluderar 15 radbitar, antal lediga rader, bonusmarginaler och marginalen mot tre av varje efter möjliga utfall 0–5 av varje övre valör. De innehåller inga tränade eller tabellerade sannolikheter. Två fullt kopplade lager med leaky ReLU (0,05) följs av linjär utgång. Konstantan 1 ingår i indata. Inga separata biaser.

Tärningarna och kastnumret kommer in i ett fast utgångssteg. Nätet räknar samtidigt ut 210 värden för att spara 0–4 tärningar med ett omkast kvar och 210 med två kvar. Varje sparad multiset har samma framtida fördelning oberoende av vilka tärningar som kastas om. Därför kan man dela nätets svar mellan alla händer. Kasta om alla är ett möjligt val. Att spara alla fem motsvarar att skriva nu.

De sista 45 utgångarna är tillägg för att skriva poäng. Sex övre rader gånger sex möjliga antal lika tärningar ger 36 tillägg. Övriga nio rader har ett vardera. Spelreglernas omedelbara radpoäng adderas separat. Bonuseffekten lärs in i tilläggen. Endast möjliga val jämförs. Vid lika värde väljs lägsta utgångsindex. Dessa värden är relativa beslutsvärden. Varken träningstabellen, sannolikheter för omkast eller sökning används vid spel. Ett nätanrop räcker för hela turen. HTML-demon räknar om vid ändrad inmatning.

## Träning och kontroll

samples.cpp genererar 100 000 partier med Bellman, 1,5 miljoner protokoll före första kastet. Vid träning dras protokoll med återläggning och nya kast genereras. teach.h tar fram lärarens värden för alla handlingar. direct.cpp tränar nätet med Adam och mjuk klassificering över lagliga val, med temperatur som sänks under träning. prune.cpp fryser successivt vikter till noll utifrån storlek och gradienthistorik. pack.py kvantiserar med en skala per matris till signerad int8 och skriver en bit per position och en byte per kvarvarande värde, plus 16 byte metadata. Avkodning för beräkning sker till float32. Formatet beskriver lagringsstorlek, inte arbetsminne.

Slutresultaten i results.tsv är fullständig sannolikhetsutvärdering i test.cpp. För varje nåbart bonusläge och protokoll samt alla 252 händer väljer modellen handling, sedan räknar kontrollprogrammet ut verkligt väntevärde för dess val baklänges. Beräkningen använder flyttal. Den använder inte Bellmanvärdena för att välja eller rätta modellens drag. Träningsloggarna använder ett snabbare simulerat mått och är inte slutresultat. Exaktvärdet avser de sparade vikterna och C++-koden. JavaScript kan avvika i nästan lika lägen genom avrundning.

## Reproduktion

Linux, GCC med OpenMP, Python 3 och NumPy. Kör i en arbetskopia. Testet kräver varken träning eller V.

```
bash checkbuild 32
./test32 W32 S32
python3 pack.py S32 32
./test32 S32.q
bash checkbuild 64
./test64 W64 P64 P6
```

Träningsrecept för de sparade körningarna finns i train.sh. Omskolning med annan processor, kompilator eller trådindelning kan ge andra vikter. Filer med råa vikter innehåller tre matriser radvis i float32 little endian. Utgångsmatrisen är utfylld till 480 för vektorisering. De sista 15 kolumnerna används aldrig och ingår inte i modellstorleken. Antal parametrar i ett tätt nät är H × (64 + H + 465). Glesa näts antal avser nollskilda vikter före kvantisering. Den uppmätta filstorleken för .nn inkluderar mask och skalor.

## Modellnamn

W följt av bredd är ett tätt nät. R24 är fortsatt träning av W24. Övriga är glesa och har följande bredd.

- 32 för S32, Slim och Small samt varianter av dessa.
- 64 för P64, P6, P8, Micro, Tiny samt varianter av dessa.

Slutbokstäverna Q, R och F betecknar ytterligare träning med simulerad kvantisering. .nn är den packade modellen, .q är dess avkodade vikter för kontroll. Återskapa .q med python3 pack.py MODELL BREDD, där MODELL är filnamnet utan ändelse. Den packade modellen lagrar varje matris med float32-skala, närvaromask med högsta biten först och tecknade int8-värden i radordning. Filen börjar med bredden som uint32. I demon är samma byteföljd inbäddad som base64.

För att kontrollera 65331 i tomt protokoll kan man kompilera examples.cpp med samma WIDTH som modellen. Exempel för Tiny.

```
python3 pack.py Tiny 64
g++ -std=c++17 -O3 -march=native -fopenmp -DWIDTH=64 examples.cpp -o examples
./examples Tiny.q
```

Varje rad visar omkast kvar, utgångsindex, sparade tärningar eller rad och beslutsvärde. För varje kast visas tre bästa alternativ.

Demon använder TinyFZ.nn. Återskapa den med python3 make.py TinyFZ 64 247,4464 från denna katalog.

