Yatzy med ärvda tärningar
Kompilera och kör ett program i taget, ungefär 5 GB ledigt minne.
g++ -O3 -march=native -mcmodel=large -fopenmp main.cpp -o run
OMP_NUM_THREADS=7 ./run >results.txt
g++ -O3 -march=native -mcmodel=large -fopenmp probe.cpp -o probeout
OMP_NUM_THREADS=7 ./probeout >example

Första omgången är alltid vanlig Yatzy. Mode 0 är vanlig Yatzy hela vägen. Mode 1, 2 och 3 ger respektive antal frivilliga omslag från ärvd hand i alla senare omgångar. Mode 12 ger två omslag varav minst ett måste göras, med minst en tärning. EV beräknas med dynamisk programmering i dubbelprecision. Värdet för en rad är poängen plus fortsättningsvärdet för exakt samma hand efter att raden fyllts. Bonus räknas vid spelets slut. MC bygger på en miljon spel per variant, lika startfrö men olika antal slumptal per spel. ya är andelen med 50 poäng på yatzy, ya6 andelen med yatzy på sexor skriven som yatzy. rolls är antal faktiska kast per parti. reuse räknar direkt återanvändning utan kast. Rader 0–14 i protokollsordning visar medelpoäng och andel direkt återanvändning. + anger antal som når minst tröskeln.
example innehåller rankning OPEN för huvudvarianten mode 2. HAND visar exempel med protokollmask, återstående värde, optimalt val (stay betyder skriv direkt), bästa direkta rad samt möjliga positiva raders värden inklusive framtida poäng. Vid likvärdiga beslut väljer algoritmen ett av dem.
