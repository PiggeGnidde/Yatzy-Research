# Enbitsackumulering, styrd indatakodning och genererade vikter

Referensen är ice/dfoldround med 14 607 NAND2-ekvivalenter och de ursprungliga four1-vikterna. Vi jämför hela beslutsmotorer med identiska externa gränssnitt. Kostnad = NAND + INV + 9 × D-vippor. Stabilt protokoll och tärningar tillhandahålls externt. Ingen extern viktlagring. Fysisk layout och klockträd ingår inte.

## Resultat

| Variant | Viktblock | Hela motorn | Bellmanförlust per parti |
|---|---:|---:|---:|
| alu1tiny | 2 797 | 14 499 | ca 0,989 enligt referensstrategin |
| micro | 2 797 | 14 670 | avsedd referensstrategi |
| g7 | 479 | 12 309 | 45,120 ± 0,128 |
| p7 | 487 | 12 317 | 42,657 ± 0,152 |
| g8 | 684 | 12 514 | 49,837 ± 0,140 |
| p8 | 693 | 12 523 | 22,608 ± 0,108 |
| g9 | 1 042 | 12 872 | 18,395 ± 0,071 |
| p9 | 1 079 | 12 909 | 19,133 ± 0,089 |

För de tränade modellerna anges ett standardfel från 12 000 fullständiga partier vardera. Vid varje beslut summerar vi tappet relativt Bellmans bästa handling givet optimal fortsättning. I förväntan är summan skillnaden från 248,439989378. Spelaren fattar själv alla beslut. Bellman används vid träning och mätning. baseline, scores och scores2 ger adressbitar, partier, snittförlust, standardfel och faktiskt poängsnitt. Samma testfrön används. Referensens simulering gav 0,986 ± 0,013. Den snävare tidigare gränsen 0,9885–0,9898 bygger på trio/four1.ev. Vi har inte upprepat den fullständiga sannolikhetsberäkningen eller formellt bevisat likhet mellan arkitekturerna.

## Viktgenerator

g7 har 282 NAND, 107 inverterare och tio vippor. Mask-modulen innehåller trestegs återkoppling, fröladdning, fasstyrning, adressblandning och 128 inbyggda fyrabitarskoder. Ordinarie nät tillhandahåller lagernummer, neuronindex och bitposition samt tolkar koden till tecken och magnitud precis som tidigare. Hela motorn inkluderar även dessa funktioner. En kod tar fyra förberedande cykler. Sex bitar för lagertyp och rad laddas, tillståndet skiftas tre gånger med XOR av 3 när toppbiten är satt. XOR med kolumnen ger adressen. Dessa varianter genererar nya vikter med delade parametrar. De återger inte four1:s ursprungliga 1 976 värden.

Träningen använder 3 500 separata partier med Bellmanval. g tränas på individuella värden, p på skillnader mellan bästa drag och ett alternativ med högre urvalssannolikhet nära toppen, plus en svag absolut term. Båda använder en mjuk aktiveringsapproximation, successiv kvantisering och 20 000 uppdateringar. Slutsimuleringen använder heltalsmodellen inklusive aktiveringssteg, avrundning, mättnad och 21-bitars omslag. Det går inte att sluta sig till en generell nedre gräns för andra viktgeneratorer.

## Aritmetik och kodning

alu1, alu3 och alu7 delar nätets 21-bitars produktackumulering i steg om en, tre och sju bitar, med roterande ackumulator och sparad överföringsbit. alu1tiny väljer en bit direkt ur det teckenutökade talet. Slutaddering och delar av kodaren är fortfarande breda. För w bitar per steg är kostnaden per alternativ 153 + 31 416 × (147/w + g) cykler, där g är fyra för viktgeneratorn och noll annars. Högst 46 alternativ. Ett stängt fält tar två cykler i stället för en full värdering. alu1tiny ger högst 212 442 030 cykler, cirka 2,1244 s vid antagna 100 MHz. Ingen verifiering av fysisk frekvens.

micro delar en adderare mellan fyra ackumuleringar, microwide utökar delningen till sex. swap växlar de två normaliseringsregistren för att dela adderare. Styrningen är hårdkodad i fas och delsteg. Detta är ett delförsök på kodarens ackumuleringar. En generell mikroprogrammerad ALU för alla 64 signaler återstår. I g7microwidealu1tiny kombineras de tre spåren, med 12 619 GE och samma avsedda vikter som g7.

## Kontroll och reproduktion

Kör bash run.sh med samma verktyg som ice, GCC med OpenMP och NumPy. Argumentet train genererar träningsdata och tränar om med fasta frön. Standardkörningen använder sparade vikter. area.txt listar variant, kodare, viktblock, nät, styrning, totalsumma, vippor, NAND och inverterare. summary redovisar ABC-jämförelser före och efter grindmappning, inklusive varningar om odrivna nät. Alla 17 synteser klarade jämförelsen.

Verilator kontrollerade alla 1 976 logiska adresser under sju multiplikationssteg för både g7 och p7. Detta kontrollerar RTL mot den tränade kodboken. test.log redovisar 62 riktade beslut för nio varianter totalt, inklusive fyra för alu1tiny och 16 vardera för g7 och p7. Kolumnerna är fallnummer, uppmätta och beräknade cykler, valt och förväntat handlingsindex, uppmätt och förväntat värde. swap jämfördes separat på 20 000 kodarfall.
