Yatzykatekesen 1.0, duell och underlag
GCC med OpenMP, Python 3 med NumPy. Kör i katalogen med källfiler.
g++ -O3 -march=native -fopenmp match.cpp -o match
g++ -O3 -march=native -fopenmp all.cpp -o all
export OMP_NUM_THREADS=8
./match > match.csv
./all > all.csv
python stats.py
python hidden.py
match.csv kolumner: läge, k, A:s försprång, A:s matchpoäng. 0 betyder att A byter till matchstrategi vid k egna rader kvar och B alltid optimerar för match. 1 byter roller, 2 innebär att båda byter vid k. A börjar. Raderna är fyrtal, stor stege, kåk, chans, yatzy.
all.csv har samma kolumner men den första anger bitmask för öppna rader i läge 0. Bitvikter 1 par, 2 två par, 4 tretal, 8 fyrtal, 16 liten stege, 32 stor stege, 64 kåk, 128 chans, 256 yatzy. Varje femradsmängd viktas lika. Båda har avslutat övre delen. Matchpoäng = P(seger) + 0,5 P(oavgjort).
hidden.py testar ett illustrativt dolt slutspel med prior p för stor stege. Inga empiriska antaganden om p.
report.py är PDF-källan med ReportLab och typsnitten Lato och Cormorant Garamond. Anpassa typsnittssökvägen vid lokal körning. Historiska projektdata i underlag, några sammandrag samt WP18.csv i huvudkatalogen. Detta är inte källkoden till hela singelprojektet.
