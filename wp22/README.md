# WP22 · Två lag återupptäcker optimal Yatzy

Kan två agenter lösa samma spel utan metodtips? Uppgiften gavs som [ett anonymt C++-gränssnitt](red/game.h). Båda fick maximera medelpoängen. De fick varken vår historik, referensvärdet eller referenskoden i sina uppdrag. Spelets regler är lätta att känna igen. Modellernas förkunskaper är okända.

## Försöksdesign

Två separata agentkontexter. Röd organiserade fyra roller fritt och Blå simulerade en forskningsledare och tre forskare. Varje lag var en enda agent. Arbetskatalogerna var åtskilda genom instruktion på delad disk. Varje lag fick samma riktbudget på 3 000 genererade token, en CPU, 500 MB, högst 45 sekunders uppstart och 90 sekunder för 100 000 partier. Dessa gränser angavs i uppdraget och mättes inte som hårda kvoter. Inga matcher eller domarvärden återfördes under utvecklingen.

[Första idé och rapport, Röd](red/notes.md) · [Första idé och rapport, Blå](blue/notes.md)

Båda föreslog omedelbart baklängesberäkning över lediga rader och bonussumma och representerade tärningsutfallen som multiseter. Röd minskade antalet bonuslägen och Blå behandlade 64 bonussummor parallellt i tabellberäkningen. Detta säger inget säkert om effekten av grupporganisation eller om lärande genom självspel.

## Kontroll och matcher

Kör `bash run.sh` här med GCC för C++17 och Python 3 på Linux. Domaren använder en separat implementation av värdefunktionen. För varje faktiskt beslut jämför den bästa förväntade slutpoängen med den valda handlingens värde. Skillnader upp till 1e-8 poäng ignoreras. Testet gäller observerade beslut. Det är inget bevis för alla tillstånd.

Varje lag får samma 100 000 spelplaner med fem oberoende tärningsvärden per kastposition, slag och tur. Även oanvända utfall genereras för att synkronisera serierna. Frö 24122026 med mt19937 och libstdc++ uniform_int_distribution. Matcherna parar därefter Röd på jämnt index med Blå på nästa udda index, från noll. I returen byter lagen slumpserier. De två matchserierna är beroende. Ingen spelare ser motståndarens resultat. Denna turnering mäter två frysta solostrategier.

## Resultat

Referensvärde 248,4399893779. [Röd](red/check.txt) fick 248,48466 och [Blå](blue/check.txt) 248,48349 i snitt. Standardfel cirka 0,121 för vardera. Av 4 318 814 respektive 4 318 813 beslut tappade inget mer än toleransen. I 50 000 matcher vann Röd 24 697 och Blå 24 901 med 402 oavgjorda. Vid byte av slumpserier blev siffrorna exakt omvända. [Statistik](results.txt).

Med samma slumpserier fick lagen identiska poäng i 99 987 av 100 000 partier. I parti 69 717 återstod tvåor och Yatzy. Vid 41545 sparade Röd femmorna och Blå fyrorna. En permutation av fyra och fem lämnar båda återstående poängfunktionerna oförändrade, så valen har identiskt väntevärde. Röd slog om till 11515 och sedan 11111 medan Blå fick 41342 följt av 64112. Det gav slutresultatet 330 mot 278. Skillnaden i just detta parti beror på hur framtida slump kopplas till tärningspositioner.

[Spår Röd](red/replay.txt) · [Spår Blå](blue/replay.txt). Parenteser visar bitmasken för omslag med första tärningen som lägsta bit. Rader numreras från noll. För att spela upp igen, kör exempelvis `g++ -O3 replay.cpp red/bot.cpp -o replay && ./replay`.
