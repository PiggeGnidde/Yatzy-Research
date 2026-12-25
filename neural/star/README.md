# Genererade vikter med undantag och en bitseriell kodare

Nordisk Yatzy från tomt protokoll utan omstart. Referensen är Bellmans 248,439989378. Alla areor räknar NAND + INV + 9 × D-vippor. Hela motorn inkluderar indatakodning, nät, viktlogik och beslutsurval. Tärningar, protokoll och antal omkast hålls stabila utifrån. Ingen extern viktlagring ingår eller behövs.

## Ny kontroll efter urvalet

| Modell | Undantag | Viktblock | Hela motorn | Förlust ± ett standardfel |
|---|---:|---:|---:|---:|
| e0 | 0 | 494 | 12 324 | 22,275 ± 0,087 |
| e128 | 115 | 986 | 12 816 | 10,873 ± 0,056 |
| e256 | 228 | 1 279 | 13 116 | 7,882 ± 0,050 |

fresh innehåller 15 000 nya partier per modell, samma frön mellan varianter. Den första ökningen på 492 GE i viktblocket gav 11,40 poäng per parti, cirka 2,32 poäng per 100 GE. Nästa 293 GE gav 2,99 poäng, cirka 1,02 per 100 GE. Det är skillnader mellan separat tränade modeller. Inget antagande om linjär extrapolering. Den tidigare alu1tiny i ../elf med originalvikterna är fortfarande mindre än de nya fullstarka alternativen och förväntas tappa cirka 0,989 vid 14 499 GE.

## Evolution och undantag

learn.py provar 38 genotyper under fem generationer. Tre överlevare, ändrat antal återkopplingssteg, XOR-konstant och villkor för att nolla kopplingar i de två första viktmatriserna. Lagerbredderna är fasta. Varje kandidat tränas 650 steg. Urvalet minimerar medelabsolut fel i värdeskillnader på 4096 separata träningspar. De längre körningarna tränar 24 000 steg och kvantiserar successivt. Data kommer från 3500 Bellmanpartier enligt ../elf. Träningen använder både relativa och absoluta fel. Valideringsparen används för modellval, inklusive val av slutvikter.

basic och s använder den tidigare adresseringen med XOR-konstant 3. e använder vinnaren med konstant 27, tre skift och utan kapade kopplingar. cut testar en explicit beskärning från första generationen. Den valda signalen kan därför inte tillskrivas ändrad lagerbredd eller friare topologi. Vid 6000 partier utan undantag sjönk förlusten från 23,41 till 22,40. Separat träning och få frön för optimeringen begränsar slutsatserna.

Varje undantag väljs efter storleken på ett glidande medelvärde av viktens gradient under träning och får sedan en egen träningsbar vikt. Identiska koder stryks vid export. Suffixet anger budget, inte antalet faktiska undantag. JSON innehåller generator, 128 grundkoder och de kvarvarande undantagen. .w innehåller de expanderade vikterna för simulatorn. Kretsen använder enbart generator och inbyggd undantagslogik.

scores, scores2 och scores3 visar första urvalet med 6000 hela partier per modell. Kolumnerna är modell, antal partier, snittförlust, standardfel och faktiskt poängsnitt. Förlust skattas genom att summera Bellmans ånger för spelarens egna handlingar. Det faktiska poängsnittet har högre slumpvariation. Ingen Bellmantabell behövs under spel.

## Bitseriell processor

cpu.py assemblerar ett 19-bitars styrord med källa, skift, villkor och operation. Programmet väljs med handlingsklass och nätets ingångsindex. Samma enbitsadderare med överföringsvippa bygger ett 16-bitars värde i taget för samtliga 64 nätinsignaler. Tärningsstatistik, normalisering och vissa deluttryck görs fortfarande med fast logik. Programmet är syntetiserat i kretsen. Byte av program kräver ny syntes.

Kodaren kostade 8107 GE och hela cpu med four1-vikter 15 355 GE jämfört med 14 607 för ice/dfoldround. På 3000 slumpade handlingsfall matchade alla 64 signaler, rangnyckel, korrektion och grundvärde. Ingen ny fullständig poängberäkning för cpu. Maxcykler efter start är 46 × (220065 + 16 × 64 × 23 × 21) = 32 874 222. För de testade generatorerna är motsvarande gräns 46 × (220065 + 4 × 31416) = 15 903 534. Vid antagna 100 MHz ger det 0,329 respektive 0,159 s. Ingen fysisk timinganalys har gjorts.

## Reproduktion

Kör bash run.sh med samma verktyg som ../elf. Med argumentet train regenereras träningsdata, sökning och vikter. area.txt listar modell, kodare, viktblock, nät, styrning, totalsumma, vippor, NAND och inverterare. summary visar ABC-jämförelsen före och efter grindmappning inklusive varningar för odrivna nät. Alla elva generatorer jämfördes i RTL med respektive exporterad viktlista på alla 1976 positioner. Verilator kontrollerade 69 hela beslut över fem konstruktioner, med cykler, handlingsindex och värde i test.log. Stickproven ger ingen formell likhetsgaranti mellan arkitekturerna.
