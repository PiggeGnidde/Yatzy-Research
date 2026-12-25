# Adaptiv betänketid efter andra kastet

Enkel återkoppling ryms under 10 000 NAND2-ekvivalenter men förbättrar inte rekordet. För lägst uppmätt förlust i försöket vinner 16-5 med cirka 1,898 poäng från Bellman vid 11 857 ekvivalenter. För kort väntan är 8-36 bättre med cirka 2,165 poängs förlust och 1,14 sekunder sammanlagd beräkningstid per spel vid antagna 100 MHz. Föregångaren best i ../prune ger 2,487 i förlust vid 9 945 ekvivalenter och högst 14,54 ms per beslut. Ingen variant i denna omgång når båda målen.

## När lönar det sig att räkna igen?

* Första och sista kastet använder direktmodellen. Efter andra kastet jämförs värdena för de två högst rankade olika kombinationerna av sparade tärningar. Att skriva direkt prövas alltid i slutvalet. En skillnad på högst 8 eller 16 enheter i nätets skala motsvarar 0,5 respektive 1 poäng. Då körs ett extra svep för alla sparalternativ inom marginalen. Kretsen räknar även upp likvärdiga positionsmasker under svepen. Samma kombination får samma värde.
* I 8-5 och 16-5 räknas alla utfall av upp till fem omkastade tärningar upp. Varje utfall värderas med bästa öppna rad enligt den kvantiserade modellen. Den fortsatta spelvärderingen är approximativ även vid full utfallsuppräkning.
* I 8-36 prövas sex utfall vid en omkastad tärning och 36 i övriga fall. För tre till fem omkastade tärningar används ett fast balanserat urval. Varianten safe lägger dessutom till kravet högst fem öppna rader. Intern kod 35 betyder denna begränsning med 36 utfall. Ingen av dem har en hård tidsgräns på en sekund.
* Light20 och light26 gör om rankningen med 8 respektive 14 extra booleska regler när båda ledarna ligger i samma tvåpoängsintervall. De simulerar inga omkast. Light24 är bara en synteskontroll. Grundmodellen där är 12-12-12. De större varianterna utgår från 12-26-12.
* screen.log visar pilotförsök där partiell utfallsuppräkning blandades med råa nätvärden och även skrivbeslut ingick i tröskeln. screen2.log visar det ändrade urvalet. I båda fallen användes 3 200 partier per konfiguration. Dessa stickprov är inte slutmåtten.

## Exempel

Efter 23445 på andra kastet i första rundan föredrar direktmodellen 44 framför 2345 med 886 mot 878. Marginalen räcker precis för omprövning. 8-36 sparar i stället 2345. Bellmans skillnad är 0,31054 poäng till fördel för 2345. Se demo.log och d8-36/open.log. Vid 13666 med endast ettor, tvåor, treor och femmor öppna och noll upptill förbättrar samma metod sitt val men missar Bellmans bästa drag, att spara ettan. Exemplen är utvalda testfall.

## Mätning och reproduktion

results.csv samlar area, spelvärde och tidsmått. Beräkningen i run.cpp propagerar sannolikhet för alla kast från spelstart. Tillstånd med massa högst 1e-9 utelämnas. EV-gränserna sätter återstående värde för den massan till 0 respektive 400 med vanlig flyttalsavrundning. Tidsmåtten räknas på behandlad massa. Längsta observerade tid är inget bevisat maximum. Antal ändringar, omprövningar och beslut över en respektive fem sekunder är väntevärden per spel. Andelen omprövningar har alla beslut efter andra kastet som nämnare. Beräkningstid för hela spelet omfattar alla kast, exklusive tärningskast och protokollhantering.

En öppen rad tar 31 615 cykler per simulerat utfall, en stängd tar två. Ett nytt svep kostar 31 × 31 616 cykler i sökvarianterna. Dessutom tillkommer summering och seriell division per kandidat enligt policy.h. Tiderna antar 100 MHz. Fysisk timing är oprövad. Alla grindtal omfattar indatakodning, nätvikter, styrning, ranking och val från råa tärningar och externt protokoll. Kostnad är 9 per DFF och 1 per NAND eller inverterare. Externa minnen för spelprotokoll, I/O-celler, klockträd och fysisk layout ingår inte. ABC jämför före och efter grindmappning vid registergränserna. Verilator jämför drag, värde och cykler mot C++ i stickprov. Ingen uttömmande RTL-verifiering har gjorts.

Kör bash repeat.sh i en arbetskopia med systerkatalogerna swift, attack och prune. Kräver GNU C++17, OpenMP, Python, Pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator vid behov. För endast 8-36 räcker kopieringsraderna följt av bash build run, ./run 1e-9 11 8 36 12-26-12 och bash map.sh 8-36 8 36.
