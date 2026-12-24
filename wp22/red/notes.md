Första hypotesen. Baklänges dynamisk programmering bör rymmas om vi slår ihop permutationer av symbolerna, komprimerar bonuslägen och beräknar omkast genom att lägga till en symbol i taget. Då kan vi jämföra varje drag efter förväntad slutpoäng.

Gruppens rapport

Fyra simulerade roller delade upp problemet. Matematikern härledde värdet för varje mängd lediga rutor och övre delsumma. Kombinatorikern ordnade de 462 multiseten med noll till fem symboler efter storlek. Programmeraren återanvände samma arbetsminne för varje omkast. Granskaren kontrollerade drag och jämförde simulering mot teorin.

Vi börjar med bonusen i slutläget. För varje komplett hand väljer vi högsta summan av direkt poäng och återstående spelvärde. För mindre händer tar vi medelvärdet över nästa symbol i tur och ordning, sedan maximerar vi över alla sätt att behålla symboler. Två sådana steg och ett medelvärde för första kastet ger turens värde. En redan säkrad eller ouppnåelig bonus kräver bara ett läge vardera per mängd lediga rutor.

Beräknat startvärde 248,44. I 100 000 partier med frö 12345 var alla drag giltiga och snittet 248,52 med standardfel 0,12. CPU-tid cirka 3,9 sekunder för tabellen och 8,2 sekunder för partierna. Testet anropade samma beslutsfunktion direkt och använde spelets poängfunktion. Det ger ingen oberoende kontroll av poängreglerna. Beräkningen använder flyttal och maximerar väntevärde, vilket kan ge andra val än om målet är att slå en viss poäng.
