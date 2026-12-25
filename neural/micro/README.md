# Mikroprogram för nordisk Yatzy

P0 når 246,99852–246,99944 i förväntad poäng vid 11 977 NAND2-ekvivalenter. Bellman ger 248,439989378. Förlusten är cirka 1,441 och medeltiden 788 sekunder per parti vid antagna 100 MHz. Speed ger 1,472 i förlust på 156 sekunder. P3 tar 8,05 sekunder i snitt men enskilda beslut kan ta över tre minuter. Ingen autonom krets här når båda målen. Se results.csv för hela spel och area.txt för alla synteser.

## Isolera radvalet

Vi räknar om hela spel från tomt protokoll efter varje ingrepp. De tre oracle-raderna i results.csv är mjukvarudiagnostik. De använder Bellmantabellen V som inte ingår i kretsarna.

* o1 utgår från 8-5 i ../shared. Varje gång modellen väljer att bokföra får Bellman välja vilken öppen rad som används. Beslutet att bokföra eller slå om lämnas åt modellen. Samma ingrepp på P0 heter upper. Det gäller även tidig bokföring. Inre simuleringar använder fortfarande nätet.
* o2 utgår också från 8-5. Vid omprövning används Bellmans dragvärden för alternativen inom sökmarginalen och alla skrivbara rader. Övriga beslut inklusive sista kastet lämnas orörda. Ingreppen överlappar och vinsterna får inte summeras.
* upper ger cirka 0,924 i förlust. För att klara 1,0 enbart via bättre radval i P0 behöver vi återvinna cirka 85 procent av förbättringen i detta försök. Det är ingen garanti för att en liten klassificerare klarar det. Ett nytt radval påverkar framtida tillstånd.

## Evolution och hårdvara

data.cpp samlar beslut från 18 500 partier med 8-5. data.log visar genomsnittlig lokal Bellmanförlust för kast ett, två och tre samt radvalsdelen vid bokföring. Sista talet överlappar de första tre. Varje beslut om omkast testas med sju marginaler inklusive avstängd omprövning. evolve.cpp söker bland tre nivåer av binära hopp med mutation och korsning. Varje generation behåller tolv av 72 program. Bladens åtgärder väljs genom minimering av lokal förlust plus pris per extra sekund. train.log anger priskoefficient, lokal förlust för de två första kasten och extra sekunder. Fem program tränades. P0, P1 och P3 valdes för helspelsutvärdering och syntes.

Varje rad i programs anger sju signalindex följda av åtta instruktioner. Signalerna 0–14 är öppna rader, 15–20 återstående poäng till bonus i binär form, 21 anger första kastet, 22–24 antalet tärningar i det ledande sparalternativet och 25–26 två nivåtester på nätvärdet. Instruktion 0 hoppar över sökningen. Instruktion b större än noll sätter marginalen till (2^b − 1)/16 poäng. Vid tillräckligt liten skillnad mellan de två bästa distinkta sparalternativen omprövas alla sparalternativ inom marginalen. Se ../shared för värderingen ett steg framåt. Programmet syntetiseras till fast logik. Räknaren j fungerar som programräknare under fyra extra cykler. Sökackumulatorn lagrar avståndet till tvåan före omprövning.

Speed kör P1 och hoppar över kända nollor i ingångsvektorn. Det sänker speltiden från 227,83 till 155,70 sekunder för 39 extra ekvivalenter. S2 använder enklare hopp på direktmodellen best i ../prune, med samma beslut och beräknade spelvärde som där. Längsta beslut med öppet protokoll minskar från 1 454 336 till 1 117 097 cykler vid 9 976 ekvivalenter. S1, S3 och fast är ytterligare synteskontroller.

## Metod

Sannolikhet propageras över hela spel med gränsen 1e-9 per protokolltillstånd. Utelämnad massa ges 0–400 återstående poäng. Intervallen gäller med vanlig flyttalsavrundning. Tiderna gäller behandlad massa och längsta observerade beslut är ingen garanterad maxgräns. Fysisk timing är oprövad. ABC kontrollerar logiken före och efter grindmappning. Verilator jämför värde, drag och cykler i stickprov. area.txt listar ID, ekvivalenter, DFF, NAND, NOT med kostnad 9, 1, 1. Kodning, vikter, styrning och beslutsurval ingår. Protokollminne, I/O-celler, klockträd och layout ingår inte.

Kör bash repeat.sh i en arbetskopia med systerkatalogerna swift, attack, prune och shared. Använd GNU C++17, OpenMP, Python, Pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator vid behov. För P0 räcker kopieringsraderna följt av bash build evaluate, ./evaluate 1e-9 11 16 5 8 0 och bash map.sh p0 0.
