WP18 • Det elaka protokollet
Öppna Yatzy-WP18.html lokalt eller läs WP18.csv. Poängvärden avser optimal förväntad slutpoäng. De första N lediga raderna i angiven ordning är valbara. Spelaren ser protokollet, får fem nya tärningar varje tur och upp till två omslag. Svensk Yatzy med 50 bonus vid 63. Par och tretal får ingå i högre multiplicitet. Två par och kåk kräver olika valörer.

Koder a–o i ordning
Ettor, tvåor, treor, fyror, femmor, sexor, par, två par, tretal, fyrtal, liten stege, stor stege, kåk, chans, Yatzy.
parts.csv har protokollkod, N, medel, standardavvikelse, 15 radbidrag i kodordning, bonusbidrag. Dela bonus och Yatzy med 50 för sannolikheter. Vid lika val kan radbidrag bero på utslagsregel. Skillnaden i bonusbidrag är en uppdelning av poängen under respektive strategi, inte en skattning av hur spelet skulle se ut utan bonusregel.

Metod
fast.cpp räknar Bellmanvärden i dubbelprecision över 252 sorterade händer. Per tillstånd väljs bästa tillåtna rad med fortsättningsvärde efter sista kastet. Två omgångar med väntevärden över nya tärningar och max över alla sätt att spara ger optimal omkastning. Återstående rader och bonusgrundande summa räcker som tillstånd. Med k>N lediga rader måste de sista k−N vara spärrade. När k≤N gäller fritt spel. Suffix som sammanfaller återanvänder beräkningar. Första N platsernas interna ordning är irrelevant, alltså 15!/N! scheman. För N=1 är ordningen betydelselös eftersom bästa sättet på varje sifferrad alltid maximerar antalet träffar och övriga rader är separata.

N=9–14 uttömmande via all6, all5 och all4. För N=2–8 kommer fördelningen från 512 likformiga permutationer, samma urval för alla N. Riktad sökning utgår från en regulariserad linjär modell av positionernas effekt, tilldelningsoptimering och lokala parbyten. Sökningen ger inga globalitetsgarantier. Varje testad ordning har räknats med Bellman, utan simulerade tärningskast. Antal_distinkta räknar olika scheman efter borttagning av identiska suffix för N=2–14. P05 och P95 avser fördelning av förväntade värden, inte enskilda partier.

Universalsökningen använder även riktade startordningar och parbyten. Sluturval bland 1022 fullständigt testade protokoll minimerar max över N=2–14 av (V−min)/(max−min) med lägst medel vid lika. Min och max avser funna ytterligheter. 100 procent elakhet är lägsta funna snitt. Valet av normalisering påverkar vinnaren. data innehåller även kandidat för minsta maximala absoluta avvikelse i poäng.

Reproduktion i Linux med GCC, AVX512, OpenMP, Python, NumPy och SciPy
g++ -O3 -march=native -ffast-math -fopenmp fast.cpp -o fast
export OMP_NUM_THREADS=8 OPENBLAS_NUM_THREADS=1
python enumerate6.py | ./fast 9 9 > all6.txt
python check.py
python summarise.py
node test.cjs

all6.txt på 103 MB genereras med kommandot ovan. Generera även all4.txt och all5.txt enligt nedan innan du kör check.py och summarise.py. För att köra om fler delar i en separat katalog med källfilerna
python enumerate5.py | ./fast 10 10 > all5.txt
python enumerate4.py | ./fast 11 14 > all4.txt
python sample.py | ./fast 2 14 > random.txt
python search.py
python refine.py
python universal.py

Vid ursprunglig körning överlappade sökningarna, så universal.py läste delvis preliminära gränser under sökningen. Kandidater kan därför skilja sig vid ny körning. summarise.py räknar om sluturvalet med slutliga gränser från sparade data. För kontroll av radbidrag används
g++ -O3 -march=native -fopenmp breakdown.cpp -o breakdown
echo abcdefghijklmno angkolhbjcdmief gefldkcboajihmn gnaklbhcjdmiefo gnkalbhcjdmiefo | ./breakdown > parts.csv
