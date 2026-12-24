WP20. Reproduktion i Linux med GCC, OpenMP, Node, Python 3, NumPy och ReportLab.
Kör i katalogen wp20 efter att ha kört bash build.sh i roten. Värdetabellen från singelspelet är little endian float64, 32768 x 64. Bit 0 ettor, 1 tvåor osv. Bit 14 Yatzy. Ett betyder öppen rad. Kolumn är övre summa kapad vid 63. Tabellvärdet inkluderar bonus om den säkrats. Appen subtraherar redan bokförd bonus från återstående värde. Policy vid lika val följer policy.h. Körning beror på maskin och kan ta några minuter.

export OMP_NUM_THREADS=7 RUNS=50000
for f in decode prior final lead; do g++ -O3 -march=native -fopenmp "$f.cpp" -o "$f" || exit 1; done
./decode > test
python analyze.py
./prior > base.txt 2> priors
./final > final.txt 2> laws
python value.py > vals
./lead > lead.csv
python margin.py
python build.py
node check.cjs
node ui.cjs

report.py skapar PDF med lokala sökvägar för Lato och Cormorant Garamond. Anpassa typsnittssökvägen. cases är 100 kompletta referenspartier, ordningen i test kan variera. base.txt innehåller tur, sannolikhet för rätt mask, rätt mask + övre läge (kapad summa), rätt kapad summa, kvarvarande varians i prognos, kontrollsumma och medelprognos. means.txt är turmedel av test. Kolumner från noll är 0 id, 1 tur, 2 total, 3 ökning, 4 vald rad, 5 mask, 6 kapad summa, 7 prognos för återstående poäng, 8–11 högsta posterior för mask, tillstånd, protokoll, kapad summa. 12–13 antal möjliga masker och protokoll, 14–15 deras entropier i bit, 16 förväntat antal fel vid separata bitbeslut, 17 prognosvarians för det dolda läget. 18–20 förklarad varians om dessutom hela övre läget, nedre masken respektive kapad summa avslöjas, 21–35 förklarad varians vid avslöjad status för respektive rad. Alla dessa mått avser en spelare som följer singelstrategin.
lead.csv har radmask i underdelen, bytestid k, A:s ledning och matchvärde. margin.csv sammanfattar. vals har differens, matchpoäng för fyra observationsfall i rapportordning och standardfel för historikkolumnen.
