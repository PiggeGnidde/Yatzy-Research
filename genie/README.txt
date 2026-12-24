Julaftonsexperimentet – Genie 1
Svensk Yatzy. Samma 15 sluthänder, inga ändrade omslag. 50 bonus vid 63.
miljon.csv har en rad per parat parti. gap15.csv och ten15.csv visar de konstruerade extremfallen. Index i råfiler är nollbaserade, i protokollsordning. stats.txt kommer från stats.py. Den sista kolumnen för bonus i simuleringen är en indikator för Bellman.

Reproduktion (Linux, GCC, OpenMP, Node, Python med numpy och scipy). Kör från denna katalog.
export OMP_NUM_THREADS=7
for i in main bonus gap all ten tenties; do g++ -O3 -march=native -fopenmp "$i.cpp" -o "$i"; done
./main
python stats.py
python check.py
cat sim? | ./bonus
./ten
./tenties
./gap
./all
node replay.cjs

values.bin är appens väntevärden i dubbelprecision, little endian. Kan återskapas med solve.cpp. main simulerar en miljon oberoende spel med tio fasta frön. gen.h maximerar råpoäng med ungerska metoden. Om bonus inte redan nås prövas även möjliga överdelar som kan nå bonus. Resten löses som ett nytt tilldelningsproblem. check.py korsvaliderar 504 spel med heltalsoptimering. bonus.cpp räknar missade bonusar där en omplacering skulle göra bonus möjlig och summerar Genies vinst där.

Alla 252 sluthänder är möjliga i varje läge. Låt samma hand återkomma efter varje omslag. Om spelaren stannar tidigare är handen redan densamma.
ten.cpp söker alla poängbudgetar 0–10. Bland vägar som ger 10 maximeras Genies summa via en extra mask för lediga rader. Två sökningar görs, med och utan bonuskrav. Negativt värde betyder att kravet är omöjligt. tenties.cpp tillåter även alternativ inom 1e-8 från bästa beslutet.
gap.cpp minimerar 374 minus gapet. En båge kostar Bellmans poäng plus Genies tapp från radmaximum. Vid slutet tillkommer Bellmans bonus och Genies eventuellt uteblivna bonus. För samma nästa Bellmantillstånd och samma Genierad räcker lägsta kostnad eftersom den samtidigt maximerar Genies övre bidrag om det är en sifferrad. När Bellmans bonussumma klipps vid 63 har Genies sifferrad vid samma kostnad potentiellt olika bidrag. För kontrollen av övre gränsen ignoreras därför Genies bonuskrav helt i den separata körningen all.cpp (Genie tilldelas alltid 50 bonus i denna övre gräns).
För beskärning tillåts upprepad användning av Genierader till olika priser. Minimum för det avslappnade problemet minus priset på återstående rader ger en undre gräns. Priser skalas med 16 och varje sådan gräns är giltig oberoende av prisoptimeringens kvalitet. Första övre gränsen i loggen avser enbart relaxationen. DONE är resultat efter fullständig beskärning. all.cpp söker förbättring över 297 och tillåter alla Bellmanbeslut inom 1e-8. replay.cjs verifierar de två vittnena med appens beslutsmotor.
