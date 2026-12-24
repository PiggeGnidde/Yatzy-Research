# WP23 · Lär sig två agenter bluffa i Yatzy?

Två nya agenter fick [spelregler och kodgränssnitt](red/game.h) utan tidigare chatt eller råd om metod. Uppdraget var att maximera matchresultatet och skriva en kort första hypotes före kodning. De arbetade i separata kataloger på samma disk med instruktion om att bara använda den egna katalogen. Inga tekniska spärrar mellan katalogerna. Förkunskaper från träning kan finnas. Valet av just detta slutspel och en privat slumptalsparameter kan ha gjort problemet lättare att känna igen.

## Spel och referens

A leder med 102 mot 100. B har tretal och Yatzy, A par och kåk. De spelar B, A, B, A med tre slag per tur. Alla vet utgångsläget. Sedan visas bara totalpoängen. Spelarna får använda en rad som ger noll. Vinst ger 1, oavgjort ½. A och B är platser, Röd och Blå är agenter. Båda spelar på båda platserna.

Vi valde medvetet ett slutspel med känt [facit i WP21](../wp21/README.md). A:s jämviktsvärde är 0,64347804. När B börjar med noll och A också visar noll ska A i den lösningen ha par kvar med sannolikhet 0,41159615. Sannolikheten att frivilligt nolla är 0,01041375 givet att B börjat med noll. Detta är en annan nämnare än andelen frivilliga bland alla dubbla nollor. Matchutfall nära jämviktsvärdet bevisar inte jämvikt.

## Försök

Första versionen fick en riktbudget på 3 200 genererade token per lag. Inga hårda kvoter. Efter 100 000 träningsmatcher per plats fick lagen två tabeller med offentliga poängökningar i ordning och antal förekomster. Inga privata utfall, källkoder från motståndaren eller domarmått lämnades ut. Inget minne mellan enskilda matcher.

Sluttest med nytt frö och 500 000 matcher per riktad kombination. Samma förgenererade kast och privata slumptal per position återanvänds i alla åtta kombinationer. De fyra miljoner matcherna är därför beroende. Förändringen av A:s utfall relativt första versionerna för samma lagplacering mäts parvis. Standardfelet i paired.txt bygger på spridningen av dessa differenser. Tecknet ska vändas för B. Siffrorna gäller ett enda valt slutspel och två agenter.

## Vad upptäckte lagen?

[Första hypotesen från Röd](red/first.md) pekar ut nollan. [Blå](blue/first.md) nämner redan före kodning möjligheten att avstå poäng. Båda använder viktade bästa svar mot historiska strategier och har själva byggt probabilistiska spelare. En rättelse till anteckningarna är att 10 bara kan vara par. Ekvationen 3x+2y=10 har enbart x=y=2 bland tillåtna valörer och kåk kräver x≠y. Tvetydiga poäng är 0, 8 och 12. Blå korrigerade detta i sin [andra rapport](blue/second.md).

Både [Röd](red/second.md) och Blå valde att behålla version 1 efter träningsturneringen. Versionerna är byteidentiska inom varje lag. De fyra kombinationerna ger därför en miljon skilda testmatcher med två lagplaceringar på 500 000 slumpserier. Ingen förbättring till följd av matcher mellan lagen kunde påvisas.

| Kontroll efter B:s nolla | Röd | Blå | WP21 |
|---|---:|---:|---:|
| Frivillig nolla hos A | 1,0409 % | 1,0412 % | 1,0414 % |
| Par kvar vid tvingad nolla | 6,1776 % | 6,0781 % | 6,2957 % |
| Par kvar vid observerad nolla | 41,0735 % | 41,0168 % | 41,1596 % |
| A väljer noll på 11234 vid sista slaget | 99,93 % | 99,97 % | 100 % |

[posterior.cpp](posterior.cpp) räknar igenom A:s tärningsutfall och delar numeriskt upp slumptalsintervallet för varje hand. Det förutsätter att varje val har ett sammanhängande intervall och att tärningarnas ordning saknar betydelse för vilka valörer som sparas, vilket följer av lagens implementationer. [probes.csv](probes.csv) använder i stället 10 000 jämnt fördelade punkter per testsituation. När båda visar noll och B har tretal kvar på första slaget 11156 stannar Röd 60,99 % och Blå 74,44 %. WP21:s lösning stannar cirka 80,33 % och slår annars om ettorna. Båda agenterna använder även andra omslag. Ingen exakt jämvikt har verifierats för dem.

## Reproduktion

Kör `bash run.sh` med Bash, GCC C++17 och libstdc++. Slumpfrön 2026122401 och 2026122402. [Träningsutfall](train.csv), offentliga observationer [Röd som A](R1B1.csv) och [Blå som A](B1R1.csv), [sluttest](test.csv), [parad jämförelse](paired.txt) och [numerisk uppräkning](posterior.csv). I matchfilerna anger första bokstaven laget på plats A och andra bokstaven laget på plats B. BzeroUsedY räknar struken Yatzy. Kolumner från bothZero avser dubbla nollor, declinedTwo räknar frivilliga nollor där två poäng fanns på den andra raden. I proberna är 0 par, 1 kåk, 2 tretal, 3 Yatzy och högre tal 32 plus en positionsmask för omslag. Slumptalet är privat för varje beslut. Inga matchhistoriker behöver hämtas utifrån.

Med ombytta platser fick Röd 50,01305 % av matchpoängen. Ett approximativt 95-procentigt intervall med parat standardfel är 49,9685–50,0576 %. Skillnaden kan förklaras av slumpen.
