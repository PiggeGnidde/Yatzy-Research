# 36 booleska regler på den seriella Yatzykretsen

H ger 245,85492–245,85582 poäng per helt spel vid 9 968 NAND2-ekvivalenter. Bellman ger 248,439989378. Det återstår cirka 1,585 poäng till målet. De 36 reglerna tillför 1 656 cykler vid 46 kandidater. Max 1 453 692 cykler motsvarar 14,537 ms vid antagna 100 MHz. Fysisk timing är oprövad.

Se front.csv för hela jämförelsen av area och spelvärde. C ger drygt 0,30 poäng extra för 105 ekvivalenter relativt swift/direct. H ger cirka 0,535 poäng extra för 637. A isolerar första kastet och B isolerar bonusändringarna. F och H använder samma bonusregler. När första kastet får egna regler i H ökar spelvärdet med cirka 0,065 poäng jämfört med F.

## Metod

collect.cpp spelar 26 000 partier med fyralägesmodellen från ../swift och samlar optimala dragvärden från Bellman. Vi destillerar direkt från Bellman med en fast grundmodell. Vid spel gör kretsen ingen framåtsökning. evolve.cpp gör tre parallella sökningar på beslut där minst två alternativ ligger inom 2,75 poäng från grundmodellens favorit. Den begränsningen gäller endast träningen. De tre sökningarna använder samma träningspartier.

Varje rad i first, both och bonus anger tre signalindex, en åttabitars sanningstabell och ett tillägg i sextondels poäng. Vid varje steg muteras 100 kandidater i fem generationer med tio överlevare. Ett delurval används före slutlig rangordning på alla utvalda träningsbeslut. Regeln optimerar lokalt val med en kvadratisk straffterm. Loggarna är träningsmått. Signalerna och bonusindelningen är delvis handgjorda. Evolutionen väljer kombinationer, funktioner och tillägg. Kretskostnad jämförs efter syntes och ingår inte i varje mutation.

Specifikationen a-b-c tar de första a reglerna ur first på kast ett, b ur both på kast två och c ur bonus vid val av övre rad. Om a är noll används both även på kast ett. Tabellen both tränades på båda kasten. Reglerna använder samma adderare i serie. I tillstånd 85 är k noll och token på adress 6144 har positivt tecken för den fasta viktuppsättningen.

## Ett konkret beslut

Med bara tvåor, triss och Yatzy ifyllda, sex poäng upptill och 62222 på första kastet väljer H att spara sexan. Om enbart regel 8 i first stängs av sparar den alla tvåorna. Regeln sänker värdet för att spara fyra lika med 29/16 när tvåor och triss redan är använda. Bellman ger sexan 3,3807 poängs fördel vid optimalt fortsatt spel. Exemplet är utvalt genom sökning och säger inget om frekvensen.

## Verifiering

Kör bash repeat.sh i en arbetskopia med systerkatalogen ../swift. Kräver GNU C++17, OpenMP, Python, Pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator vid behov. Programmet återskapar även träningsdata och Bellmantabell. För enbart H kan man köra kopieringsraden i skriptet, sedan bash build dp, ./dp 1e-9 11 0 36 12-12-12 och bash map.sh H 12-12-12.

EV beräknas genom sannolikhetspropagering för hela spelet. Utelämnad massa vid tröskel 1e-9 får mellan 0 och 400 återstående poäng. Detta ger intervallen i front.csv med sedvanlig flyttalsavrundning. Två extra mjukvarutest finns i mixed.ev. area.txt anger variant, ekvivalenter, DFF, NAND och inverterare med kostnaderna 9, 1, 1. Hela beslutsvägen från råa tärningar och externt protokoll till mask eller rad ingår. Protokollminne, I/O-celler, klockträd och layout ingår inte. ABC jämför före och efter grindmappning vid registergränserna. RTL-stickprov mot C++ finns för H och F, utan uttömmande bevis av policyn.
