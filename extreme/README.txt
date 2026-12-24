Svensk Yatzy, 15 rader. 374 är 324 + 50 i bonus för övre summa minst 63.
Poänggränserna gäller minst angiven poäng. tail.csv har kolumner för mål, sannolikhet för fast snittstrategi, sannolikhet för optimerad måljakt, väntetid i partier i snitt för respektive strategi, antal partier som ger minst 50 procents chans samt utfall i ett separat sparat miljonexperiment med 19 regler.

Linux, GCC, Python 3 med NumPy
g++ -O3 -march=native -fopenmp tail.cpp -o tail
g++ -O3 -march=native -fopenmp goal.cpp -o goal
OMP_NUM_THREADS=5 ./tail >avg
OMP_NUM_THREADS=5 ./goal >aim
python3 make.py

tail.cpp beräknar en medelvärdesoptimal policy med Bellman, sedan fördelningen för samma policy med exakta sannolikhetsvikter i dubbelprecision. Vid likhet behålls första optimala alternativet i kodens ordning. Man kan få andra svansar vid andra skiljeregler. Koden fördelar sannolikhet på slutliga händer genom att följa de sparade omslagsbesluten och kombinerar dessa med kommande omgångar. F[m][b][l] anger chans att förlora högst l poäng mot återstående radmaxima och få bonus. b är redan intjänad övre summa, klippt vid 63. Bara tillstånd och felbudgetar som kan nås inom totalt 45 förlorade poäng behöver fyllas.

goal.cpp räknar alla mål samtidigt, med ett separat max för varje gräns. Återstående total förlustbudget l är först 374 minus målet. Övre delen får tappa högst 42 för att få bonus. Utan bonus kan man aldrig nå 329. delta är max(0,l minus kvarvarande övre förlustbudget). Vid sifferrad sjunker båda budgetarna lika mycket. Vid annan rad minskar bara totalbudgeten. Därför räcker delta 0–3. Vid tomt protokoll sätts delta till max(0,l−42). I varje tillstånd maximeras träffsannolikheten över alla lediga rader, därefter alla möjliga delmängder att spara före omslag. 252 olika sorterade händer. Likformiga oberoende tärningar.

Varje målnivå kan kräva sin egen policy. Sannolikhet för minst en träff i N oberoende partier är 1-(1-p)^N. För stora N och liten p används log1p och expm1. Ingen anpassning till en viss spelares topplista. histogram.csv är den tidigare 19-reglerssimuleringen. Noll träffar i det stickprovet betyder inte att sannolikheten är noll.
