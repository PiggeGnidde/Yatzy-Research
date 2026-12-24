# WP13 · Yatzy på kastbudget

Målet är högsta förväntade rekord under en spelperiod. Rekordet börjar på 0. Bara färdiga protokoll räknas. Omstart och radval är gratis. Ett kast kostar 1 oavsett antal tärningar. Svensk Yatzy, 15 rader, 50 i bonus vid minst 63 upptill, ingen joker. Tärningarna är oberoende och rättvisa.

## Körning

Linux, GCC med OpenMP och Python 3. Kör bash run.sh och därefter python3 summary.py för att räkna om från stickproven. För en ny sampling kör i turordning bash sample.sh, bash price.sh och bash extra.sh före run.sh. values.bin är den vanliga Bellmantabellen i little endian double från föregående arbete. För de numeriska taken kör följande kommandon.

    g++ -O3 -march=native -fopenmp bound.cpp -o bound
    OMP_NUM_THREADS=8 ./bound 316 500 305 100 295 40 282 16 282 8 >bounds

## Försöken

Varje .dat innehåller antal för varje kombination av block, antal kast och slutpoäng. Poäng 0 inkluderar avbrutna försök. Varje försök börjar med tomt protokoll och slutar vid eget avbrott eller fullföljt parti. Vid tidsgränsen förfaller alla försök som kräver fler kast än det finns kvar. Samma fördelningar används av alla som väljer samma spelstil.

- mean väljer tärningar och rad för maximalt förväntat partipoäng. p1, p2, p4 och p7 optimerar i stället poäng minus angivet pris per kast. Alla fem spelar klart.
- t300, t320 och t340 följer tidigare beräknade strategier som minimerar väntetiden till minst målet vid fri omstart. Avbryt när fortsättningsvärdet är högst noll.
- xK optimerar ett försök med belöning R gånger max(0,poäng−K) minus kastkostnaden. K är 287, 300, 313, 322, 332 med respektive R lika med 8, 16, 40, 100, 500. Ett överskott på tio poäng är värt tio gånger ett överskott på en. Dessa R valdes nära brytpunkterna i bounds, ingen exakt rot krävs för att definiera spelstilarna.

## Besluten

För varje försökstyp a skattas den gemensamma lagen P_a(L,S) för längd och poäng på de första fyra av tio block. Resterande sex block används för oberoende utvärdering med de redan valda reglerna. För varje b kast kvar och rekord h prövar vi

    Q_a(b,h) = sum_{l<=b,s} P_a(l,s) V(b-l,max(h,s)) + P_a(L>b) h.

V(0,h) = h. Vid utvärdering används vald åtgärds Q. För sannolikheten att nå ett visst mål byts h vid slutet mot indikatorn att h når målet. Alla provade strategier optimeras för medelrekord eller sina angivna delmål.

- mean spelar vanlig Bellman varje gång.
- raw300 spelar t300 hela tiden. secured300 spelar först vanlig Bellman tills ett positivt rekord finns och sedan t300.
- rate väljer vid varje ny start högst E[max(0,S−h)]/E[L] utan klocka. Kan börja med en mycket snabb runda.
- dynamic tar max över samtliga 13 Q vid ny start. Exakt rekursion för den skattade menyn. Hela försöket följer därefter vald intern strategi, även om klockan går. Detta är en approximation till en helt fri Bellmanlösning som kan agera på återstående tid vid varje slag och radval.
- locked väljer före start den bästa testade rekordregeln för just den totala budgeten. Vid h>0 testas rate samt 20 frysta versioner av dynamic där återstående budget alltid läses som samma konstant. Vid h=0 får varje sådan regel välja fritt bland 13 öppningar som sedan upprepas så länge rekordet är noll. Totalt 273 kandidater. Detta ger en stark kontroll för värdet av själva nedräkningen. Andra stationära regler kan vara bättre.
- last45 följer locked fram till första nya försöket med högst 45 kast kvar och använder då dynamic resten av tiden.

## Filer och osäkerhet

comparison.csv är huvudtabellen. results.csv har block 4–9 separat och block 10 för det sammanslagna testmaterialet. freezeAt är det låsta antalet kast där 0 betyder rate. opening används för h=0 i locked. policy.csv visar exempel på åtgärder vid olika antal kast kvar. probability.csv anger sannolikhet för minst angivet resultat. se_dyn-locked är standardavvikelsen för sex parade blockskillnader delad med roten ur sex. Det är ett ungefärligt standardfel som avser stickprovet vid utvärdering, givet tränade regler. Det täcker varken valet av meny eller osäkerhet i träningen.

## Övre tak även för fria beslut

För varje heltal k i bounds räknar bound.cpp ut högsta väntade R·max(0,S−k)−L för ett försök med rätt att avbryta efter valfritt kast. Vid negativt värde är varje försöks väntade överskott högst dess väntade längd delad med R. Detta gäller även villkorligt givet historiken och för försök som kapas vid sluttiden. Rekordet är högst k plus summan av överskotten. Summering ger därför E[rekord] ≤ k+B/R. comparison.csv använder minsta sådana tak bland de provade paren. Beräkningen använder flyttal. Taken är ofta lösa eftersom flera överskott kan uppstå. Ingen skattning av den exakta optimala marginalen följer av detta.

Kör python3 verify.py för en separat kontroll av träffsannolikhet för fast mål 300 genom en skalär rekursion och gränser för vanlig Bellman baserade på antalet fullständiga partier. Sannolikheter på 0 eller 1 i empiriska tabeller kan bero på begränsat underlag eller avrundning.
