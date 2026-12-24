WP17 – Glidande fönster i svensk Yatzy

Efter varje radval ges tre nya slag med alla fem tärningarna fria från start. Före radval får spelaren behålla valfria tärningar vid upp till två omslag. Tillåtna rader är de N första lediga, i förutbestämd ordning. Bonus 50 vid minst 63 i överdelen utom variant 3.

fonster.csv anger medelvärde, standardavvikelse och varje rads poängbidrag i snitt inklusive bonus som egen kolumn. Dividera Yatzy respektive Bonus med 50 för sannolikheter. Varianter 0 vanlig ordning, 1 Yatzy först med övriga oförändrade, 2 helt omvänd, 3 vanlig utan bonus. cost anger tapp mot fritt spel för N=14 som funktion av sista rad med 0=ettor till 14=Yatzy. pairs har först en kontrollrad för fritt spel, sedan näst sista rad, sista rad och optimalt snitt för N=13. gap anger minsta fördelen av att välja bästa alternativ i stället för fyrtal vid slutligt radval i ett tomt protokoll.

Beräkning med dubbelprecision, utan simuleringsbrus. Värdet för en hand vid sista slaget maximeras över tillåtna rader, sedan följer två steg med max över delmängder och medelvärde över nya tärningar. Policyn används för att beräkna övergångssannolikheter och därmed också radbidrag och andramoment. Vid skillnader inom 1e-11 behålls första alternativet i kodens ordning. Andra optimala skiljeregler kan ge andra sekundära mått.
När k lediga rader överstiger N måste de sista k-N raderna fortfarande vara lediga och spärrade. När k ≤ N återanvänds värden från fritt spel. Övre summor som inte kan nå bonus får samma fortsättningsvärde.

GCC, OpenMP, Python med NumPy, valfritt Node för test
for f in window more last; do g++ -O3 -march=native -fopenmp "$f.cpp" -o "$f"; done
export OMP_NUM_THREADS=7
./window >out
./more >results 2>cost
./last >pairs 2>gap
python generate.py
node test.cjs
