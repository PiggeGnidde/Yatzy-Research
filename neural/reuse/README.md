# Tre radkandidater med samma beräkningskärna

P0 bestämmer om spelaren ska kasta om eller skriva, precis som i neural/micro. Vid bokföring får den vinnande raden en korrigering, varpå den spärras. Samma P0-kärna körs igen på återstående lediga rader, högst två gånger. Spärren gäller bara vilka kandidater som jämförs. Protokollet som kärnan värderar ändras först när vinnaren bokförs. Även tidiga stopp går genom denna slinga.

## Vad som återanvänds

* acc lagrar en 15-bitars spärrmask när omkastberäkningen är klar.
* peak och fyra bitar i draw minns bästa justerade värde och rad.
* best, choice och tiekey väljer nästa råkandidat. Vid lika råvärde vinner lägsta radnummer. Vid lika korrigerat värde vinner den först granskade kandidaten.
* sum och den befintliga adderaren adderar en vikt per cykel i tillstånd 91. Tillstånd 92 jämför och avgör om ytterligare ett varv behövs.
* passno är den nya tvåbitarsräknaren. P0 har 171 vippor, dessa versioner har 173. Återanvändningen kräver också ny kombinatorisk styrlogik, val av registerdata och en tabell med korrigeringar.

Grundnätets vikter är frysta. Varje ny regel väljer tre booleska signaler, slår upp ett svar i åtta bitar och adderar en signerad vikt om svaret är ett. P0:s kvantiserade värde justeras i steg om 1/16 poäng och mättas till 0–2047 efter sista regeln. Återkopplingen sker via spärrmasken och bästa justerade kandidat. Korrigeringen för den enskilda raden beror bara på dess egna uppgifter och protokollet.

## Inlärning och mätning

learn3.cpp extraherar 478 007 jämförelser från de första 40 000 P0-partierna i neural/rows. Ettan jämförs med tvåan och trean om avståndet är högst fem poäng. Målet är felet i skillnaden mellan deras P0-värden jämfört med skillnaden enligt Bellman. Ursprungligt fel begränsas till ±4 poäng. För varje ny regel söker fyra generationer med 640 kandidater efter tre signaler och lämplig sanningstabell på ett stickprov. Vikten skattas på alla jämförelser och nästa regel tränas på återstående fel. Indata innehåller även handgjorda bonussignaler. Bellmantabellen används under träning.

measure3.cpp propagerar sannolikhet från tomt protokoll genom hela spelet. Avskurna tillstånd tilldelas 0 respektive 400 återstående poäng. Intervallen gäller avskärningen, utan separat flyttalsgräns. Kolumnerna i loop.ev anger grundprogram, antal kandidater och regelfil, avskärning, lägsta och högsta EV, radbyten jämfört med P0 på besökta protokoll, extra cykler, total sannolikhetsmassa och grundcykler. Cykeltalen i filen summerar bara besökta tillstånd.

För n lediga rader, k = min(n,3) och R regler är tillägget exakt

    k*(R+1) + 30*(k-1) + 31614*sum(n-j for j in range(1,k))

Summerat över ett helt parti blir det 42 regelpass, 27 extra sökningar och 196 extra råvärderingar. Vid 100 MHz är tillägget cirka 62 ms. Den verkliga tiden beror även på att andra protokoll besöks. Frekvens, effekt och fysisk layout är inte verifierade.

## Reproduktion

Kör bash repeat.sh med miljön från neural/rows. Lägg till argumentet train för att återskapa reglerna med GCC, OpenMP och samma indata. Utan argument används de sparade reglerna. Bara tre kandidater finns i RTL. Två och femton är mjukvarukontroller med samma 32 regler. Kostnad enligt tidigare modell med en enhet per NAND och inverterare, nio per D-vippa. ABC:s jämförelse före och efter grindmappning redovisas i summary inklusive varningar om odrivna nät. Verilator jämför beslut, värde och antal cykler med C++ för riktade stickprov, även byten och tidiga beslut.

## Resultat

| Regler | NAND2-ekv. | Förlust, mittpunkt | Byten/parti | Total tid vid 100 MHz, s |
|---:|---:|---:|---:|---:|
| 4 | 12 936 | 1,431 | 0,088 | 789,6 |
| 12 | 13 021 | 1,374 | 0,206 | 788,6 |
| 32 | 13 284 | 1,328 | 0,232 | 788,8 |
| 64 | 13 647 | 1,302 | 0,251 | 789,2 |

Med 32 regler ligger två kandidater på 1,33237–1,33345 i förlust, tre på 1,32770–1,32877 och alla på 1,32768–1,32875. De två sista intervallen överlappar. Det finns inget mätbart stöd här för en stor vinst av att granska fler än tre. Alla fyra konstruktioner klarade 13 RTL-stickprov var. Ingen klarade båda målen, högst en poängs förlust och under 10 000 NAND2-ekvivalenter.
