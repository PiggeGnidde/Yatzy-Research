# Hur mycket av nätverket kan ersättas?

Den bästa uppmätta varianten under 10 000 NAND2-ekvivalenter är best med 9 945 ekvivalenter. Den når 245,95255–245,95344 mot Bellmans 248,439989378. Vid full spelplan krävs som mest 1 454 336 cykler, motsvarande 14,54336 ms vid antagna 100 MHz. Fysisk timing har inte verifierats.

## Vad försöket visar

Föregångaren H i ../attack gav 245,85492–245,85582 vid 9 968 ekvivalenter. Small ger samma beslut med 9 609 ekvivalenter genom att återanvända summan vid slutjämförelsen och minska talbredderna. Best behåller alla 53 aktiva första neuroner och sju aktiva andra neuroner. Den lägger till 14 regler för andra kastet. Det ger cirka 0,098 poäng mer för 336 ekvivalenter relativt small. 

Vid lika antal regler på båda sidor av jämförelsen, 26 för första och 26 för andra kastet och 12 för bonusdelen, ger max 245,989 vid 10 178 ekvivalenter. Att ta bort 80 vikter i all ger 245,939 vid 9 993 ekvivalenter. All förlorar mot best i både area och poäng. Syntesens area varierar även med hur logiken förenklas. Att ta bort sex vikter i six gav en större krets än max.

## Experiment

* rank.cpp kopplar bort en neuron i taget på beslut från 4 500 partier med H. rank.txt visar index, antal ingående vikter och lokal ökning av Bellmanförlust per spel. Neuron 14 var minst känslig. gn tar bort dess 24 ingående vikter och packar om ROM. 
* edges.cpp prövar 1 314 ingångsvikter en och en på beslut från 3 200 partier. Alternativ mer än 20 poäng efter dåvarande ledare kan hoppas över. edges.txt visar ingång, neuron, lokal förluständring och antal ändrade beslut. gl väljer lägst förluständring, gr minst antal ändrade beslut. Suffixet anger antal vikter. Lokala effekter behöver inte vara additiva. screen.log är ett separat stickprov på 3 500 spel per modell.
* På 16 000 nya träningsspel med H optimeras extra regler mot Bellmans dragvärden, separat för första kastet, andra kastet och övre raderna. Filerna med ändelsen extra innehåller dessa regler i tillägg till ../attack. Tidigare båda-kasten-regler används här efter andra kastet. Sökningen för extra bonusregler gav små lokala vinster och de ingår inte i slutmodellerna. Signaler och bonusindelning är delvis handgjorda. Urvalet av kretsar görs med area efter syntes.
* front.csv utvärderar policyerna från start genom sannolikhetspropagering för hela spelet. Obehandlad massa vid tröskeln 1e-9 får mellan 0 och 400 återstående poäng. Gränserna gäller med sedvanlig flyttalsavrundning. H:s värde återanvänds för identisk policy. Frontkolumnen avser enbart dessa försök och två mål, area och förväntad poäng.

## Hårdvara och kontroller

variants använder rom.py, leanlist använder lean.py och tightlist använder tight.py. Lean använder summaregistret direkt och sänker h från 10 till 9 bitar. Summan av positiva respektive absoluta negativa ingångsvikter per neuron är högst 166. Tight minskar z från 17 till 15 och summan från 23 till 20 bitar. Skriptet kontrollerar gränser från viktmatriserna för de senare två, med 40 000 i marginal för radpoäng och korrektioner. Varje kandidat tar 7 × (85 × antal aktiva första neuroner + 4) + 3 + antal regler cykler. Fullt protokoll med alla rader öppna ger 46 kandidater.

area.txt anger namn, ekvivalenter, DFF, NAND, NOT. Kostnaderna är 9, 1, 1. Råa tärningar, mask över öppna rader, övre summa och återstående kast matas in. Kodning, vikter, styrning, beslutsurval och utgång ingår. Protokollminne, klockträd, I/O-celler och fysisk layout ingår inte. ABC jämför logiken före och efter grindmappning vid registergränserna. Verilator jämför värde och val mot C++ i stickprov. Det är ingen uttömmande ekvivalenskontroll mot C++.

## Köra om

Kör bash repeat.sh i en arbetskopia med systerkatalogerna swift och attack. Använd GNU C++17, OpenMP, Python, Pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator vid behov. För enbart best räcker kopieringsraderna i skriptet följt av bash build dp, ./dp 1e-9 11 0 36 12-26-12:g64-16pfr och bash map.sh best 12-26-12:g64-16pfr. Den genererade RTL-filen finns i dbest/chip.sv.
