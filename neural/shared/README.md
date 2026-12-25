# Delad räknelogik och omprövning efter första kastet

8-5 ger 246,91209–246,91299 poäng vid 11 904 NAND2-ekvivalenter. Bellmans referens är 248,439989378. Förlusten minskar med cirka 0,371 från 16-5 i ../adaptive. Båda använder samma grundmodell och samma tröskel efter andra kastet. Vid 100 MHz ökar genomsnittlig sammanlagd beräkningstid från 25,33 till 269,14 sekunder per parti. Första kastet står för 243,91 av dessa sekunder. 4-216 är en kompromiss med 29,83 sekunder och cirka 1,743 poäng i förlust. Ingen variant i denna omgång klarar grindbudgeten.

## Metod

Om de två bästa olika sparalternativen ligger nära varandra gör kretsen ett andra svep. Den granskar alla sparalternativ inom marginalen från det bästa. Vid omprövning efter första kastet värderas varje tänkbart nästa kast med samma nät, alla 31 sparmasker och alla öppna rader. Efter andra kastet behöver bara öppna rader värderas. Sökningen går ett kast framåt per beslut. Värderingen av nästa kast startar aldrig en ny sökning. Att skriva direkt prövas även efter omprövningen.

För 4- och 8-varianterna är marginalerna 0,25 respektive 0,5 poäng efter första kastet och 1 poäng efter andra kastet. Suffix 5 betyder uppräkning av alla utfall för upp till fem nya tärningar. Suffix 36 och 216 begränsar antalet utfall per sparmask. 36 är det fasta urvalet i ../swift. För 216 räknas upp till tre nya tärningar exakt. För fyra och fem används samtliga tripplar x,y,z från 0 till 5 med extra koordinater (x+y+z+1) mod 6 och (x−y+9) mod 6. Lägg till ett för att få valörerna. Urvalet ger jämna marginaler men inte alla gemensamma utfall. Quick använder 216 och kräver lika nätvärden efter första kastet samt högst 0,5 poängs skillnad efter andra. C9 och c10 använder 9 respektive 10 beslutsbitar, 36 regler och samma nominella marginaler som 8-5. Lägre upplösning kan ge fler omprövningar.

## Vad kostar delningen?

Ref är samma beslutsregel som 8-5 med separat ackumulatoradderare och separata register för divisionsräknare och rest. Delning återanvänder nätets adderare, neuronräknare och del av ett mellanregister. Själva ackumulatorregistret och det yttre söktillståndet behövs fortfarande. Ref gav 12 020 ekvivalenter och 180 DFF. 8-5 gav 11 904 och 172 DFF. Nettovinsten var 116 ekvivalenter, till kostnaden av en extra cykel per uppräknat utfall. Den tidigare kretsen för enbart andra kastet kostade 11 857.

## Kontroller

results.csv sammanfattar sannolikhetspropagering från spelstart. Tillstånd med massa högst 1e-9 utelämnas. EV-gränserna sätter 0 respektive 400 återstående poäng på den massan, med vanlig flyttalsavrundning. Tidsmåtten räknas på behandlad massa vid antagna 100 MHz. Längsta observerade beslut är ingen garanterad övre gräns. Fysisk timing har inte verifierats. Area inkluderar ingångskodning, vikter, styrning, omprövning och beslutsurval från råa tärningar och externt protokoll. Protokollminne, I/O-celler, klockträd och layout ingår inte. area.txt listar ID, ekvivalenter, DFF, NAND, NOT med kostnaderna 9, 1, 1. ABC kontrollerar logik före och efter grindmappning. Verilator jämför drag, värde och cykler i stickprov mot C++.

probe.log visar valda exempel för 8-216. Med 35666 på första kastet, femmor, par och kåk öppna och noll upptill byter kretsen från 3666 till 5666, också Bellmans val. Med samma kast men tvåor, femmor och kåk öppna byter den från 3666 till 666 och tappar cirka 0,34 poäng på bytet. Exemplen är sökta och inte representativa. screen.log visar pilotkörningar med 3 200 partier per konfiguration, en annan 216-sampling och tider före delningen.

## Reproduktion

Kör bash repeat.sh i en arbetskopia med systerkatalogerna swift, attack, prune och adaptive. Använd GNU C++17, OpenMP, Python, Pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator vid behov. För enbart 8-5 räcker kopieringsraderna följt av bash build run, ./run 1e-9 11 16 5 8 12-26-12 och bash map.sh 8-5 8 5 1.
