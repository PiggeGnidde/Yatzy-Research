# Hierarkisk Yatzy

Varje underkatalog är fristående. Arbeta i 20 eller 60. De sparade modellerna är färdigtränade. Spel och rådgivning kräver endast C++17 med GCC på Linux. Kör i katalogen med vikterna. Ingen Bellmantabell behövs.

    cd 60
    g++ -std=c++17 -O3 -march=native -fopenmp play.cpp -o play
    OMP_NUM_THREADS=6 ./play 250000 92100004 -1 0 5 20 49 210
    g++ -std=c++17 -O2 coach.cpp -o coach
    ./coach 210 44551 2 111101111111111 15

För 20 byter du 49 och 210 mot 47 och 196. Använd endast angivna modellnummer. play tar antal partier, startfrö och nivåer. Nivå −1 väljer A, 0 väljer B, 1 till antalet undantag använder motsvarande prefix av listan. 210 (60) respektive 196 (20) väljer träden i stället för undantagslistan. Filen final visar nivå, antal spel, medel, approximativ individuell 95-procentig felmarginal och bonusfrekvens. Frön är gemensamma för alla nivåer. Ett helt spel har 45 beslut, även att behålla alla räknas vid varje slag.

coach tar nivå, fem tärningar, antal omslag kvar (2,1,0), 15 tecken med 1 för ledig rad och 0 för tagen, samt redan skrivna sifferpoäng. Ordning ettor till sexor, ett par, två par, tretal, fyrtal, liten stege, stor stege, kåk, chans, yatzy. Stjärnan visar beslut, A är jämförelsetalet och B anger valet före undantag eller träd. Kontrollera själv att inmatningen är en möjlig spelsituation.

## Modell

A bygger på de tidigare heltalsreglerna. grund.txt visar de extra termerna utöver de två basreglerna. För en enskild valör börjar man på fyra gånger antalet, för övriga omslag på noll, för radval på verkliga poäng. V gäller en valör, O övriga omslag, S sifferrader, R andra rader. Stjärna gäller när bonus är möjlig och ej nådd. D är radpoäng minus tre av valören. Val görs bland omslag av alla, en valör i taget fallande, öppna stegar (stor före liten), båda par inklusive eventuell triss, alla 5–6, alla 4–6, alla fem. Dubbletter får bästa jämförelsetal, vid lika vinner tidigast i listan. Radval har protokollordning vid lika. Behåll högst tre kandidater.

B jämför bara kandidater som finns med. policy.h innehåller den exakta prioriteten för de sex jämförelserna, inklusive bonusregeln som kan ändra radvalet. De har anpassats till kandidatformatet, t.ex. ställs kåk mot triss och en stege måste ha fyra träffar. Ingen extern hjälp för val av nollrad.

C har två separata varianter. I list är kolumnerna nummer, skattad marginalvinst på träningslägen summerad per träningsparti, antal träffar och villkor för byte. Första matchande regel vinner, sedan högst A-rankade matchande alternativ. Vinsterna är lokala och kan inte adderas till en prognos för ett nytt parti. Regeln söker ett alternativ till B, även vid typen valfritt. Taggarna för alternativ som kan nås på flera sätt följer vinnande representation i policy.h. rules.h innehåller definitionerna. Greedy väljer största återstående nettovinst med minst 80 träffar. Varje undantag kostar här en listplats. Det mäter inte faktisk minnesbelastning.

Träden i forest0 (rad) och forest1 (omslag) lär sig log(1+3 gånger beslutsförlust) per kandidat, med information om B och alternativen. Lägsta prognos vinner. De båda grundnivåerna har olika trädstorlekar, 96 träd med högst 15 löv respektive 110 med högst 47 löv per modell. Jämför därför inte deras skillnad som en isolerad effekt av grundreglerna.

## Valfri träning och diagnos

Kör i en kopia. Kräver NumPy, scikit-learn 1.8.0 och flera GB RAM. Följande ersätter vikter och undantag. Nya plattformar kan ge små avvikelser. De tidigare heltalsreglerna är fasta ingångsdata.

    mkdir -p dist
    export OMP_NUM_THREADS=5
    for p in solve samples export greedy audit; do g++ -std=c++17 -O3 -march=native -fopenmp "$p.cpp" -o "$p"; done
    ./solve && ./samples && ./export && ./greedy >list && python3 boost.py
    ./audit 210

Använd 196 i sista kommandot för 20. solve skapar värdetabellen. samples skapar 40 000 partier med Bellmanvärderade alternativ och viss utforskning. Inget testparti ingick. audit använder tabellen endast för mätning, med andra frön än sluttestet. Filen verified har nivå, observerat snitt och tre grupper för slag 1, slag 2 och radval. I varje grupp står total beslutsförlust per parti, förlust för bästa nominerade alternativ per parti samt andel beslut där bästa möjliga drag saknades. Differensen mellan de första två talen är förlusten i själva rangordningen. Varje grupp mäts längs respektive spelares egna vägar genom 12 000 partier. Audit är ett separat experiment från final.
