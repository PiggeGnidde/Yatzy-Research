# Four1 med seriell indatakodning och smalare viktläsning

Utgångspunkt är neural/trio/four1. Samma fem tärningar, protokollmask, övre summa och antal omkast hålls stabila utifrån. Ingen extern viktlagring. Kostnaden är antal NAND + inverterare + nio gånger antalet D-vippor. Klockträd, externt protokollminne och fysisk implementation ingår inte.

| Variant | Kodare | Vikt-ROM | Nät utom ROM | Styrning | Hela kretsen | Maxcykler per beslut |
|---|---:|---:|---:|---:|---:|---:|
| base | 8251 | 2797 | 3039 | 1263 | 15350 | 10122530 |
| scan | 8985 | 2797 | 3039 | 1334 | 16155 | 10122806 |
| bit | 8251 | 2820 | 3167 | 1263 | 15501 | 14457938 |
| fold | 7678 | 2797 | 2998 | 1274 | 14747 | 10122990 |
| foldround | 7538 | 2797 | 2998 | 1274 | **14607** | **10122990** |
| foldroundhalf3 | 7538 | 2827 | 3141 | 1274 | 14780 | 11568126 |
| foldroundbit | 7538 | 2820 | 3186 | 1274 | 14818 | 14458398 |

scan räknar en valör i taget. Sex extra steg och fler register gjorde konstruktionen större. fold återanvänder i stället kodarens befintliga seriella multiplikation och registren ta och tb. Vid bokföring behövs inte dessa registers uppgifter om sparade tärningar. Vid omkast bevaras uppgifterna. I den nya fasen 14 multipliceras radnumret 1–6 med gain/16. gain är en multipel av 16 och produkten ryms i tb. Det motsvarar exakt (gain × radnummer + 8) >> 4. Fasen tar tio klockor.

round flyttar avrundningen till 32-steg in i fem konstanttabeller vars utgångar ändå avrundas vid nätets ingång. För tiondelstabellen som också används med omvänt tecken finns inget värde exakt halvvägs. Vikter, aktiveringar och de fyra korrektionerna är oförändrade.

bit läser en viktbit per cykel. De första tre lagras och den fjärde kombineras med dem under multiplikationen. half läser två i taget. En bit i taget kräver fortfarande samma information i kombinatorisk ROM. Extra styrning, register och ny adressavkodning kostar mer i detta flöde. rom.log och half.log visar isolerade ROM-kostnader för tolv adresspermutationer och sex indelningar i tvåbitarshalvor. Utgångslayouten för bit kostade 2820. Alla provade permutationer kostade mer.

## Tid

För n öppna rader är antalet cykler efter start (n + 31 om omkast är tillåtna, annars n) gånger kostnaden per alternativ, plus 2 × (15 − n). Basen är 220055 cykler per alternativ. fold adderar 10. Varje alternativ omfattar 31416 viktläsningar, så half adderar 31416 och bit adderar 94248. Maximalt 46 alternativ. För ett helt parti med tre beslut i varje omgång blir övre gränsen 1290 alternativ och 630 extra klockor. Vid antagna 100 MHz tar foldround högst 0,1012299 sekunder per beslut och under 2,84 sekunder per parti. Ingen frekvensverifiering efter fysisk implementation.

## Kontroller

Kör bash repeat.sh i denna katalog med Pyosys 0.72 och verilator-cli 5.054. area.txt listar kodare, ROM, nät, styrning, summa, DFF, NAND, INV efter variantnamnet. ABC jämför före och efter grindmappning för varje variant. Varningar om odrivna nät finns i summary. För scan och scanbit krävdes normalisering av interna vippnamn efter ABC, se fix.py. Dessa två varianter och half har endast undersökts för area.

Verilator jämför foldround med ursprunglig four1 på 20000 genererade alternativ, inklusive alla 64 indatasignaler, prior, korrektion och rangnyckel. Beslutstesterna jämför val, slutvärde och cykeltal för hela kretsar. Testloggens sju kolumner är fallnummer, gamla och nya cykler, gamla och nya val samt gamla och nya 24-bitarsvärden. Beslutstidens maxfall ingår. Testerna är stickprov, ingen formell bevisning mellan arkitekturerna. Förväntad förlust 0,9885–0,9898 poäng följer av bevarad strategi och den tidigare beräkningen i ../trio/four1.ev. Ingen ny Bellmanutvärdering har gjorts.
