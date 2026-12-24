WP16 – Yatzy med minne
Första handen är fem fria tärningar. När en rad bokförts överförs en del av sluthanden och alla övriga tärningar slås om. Detta ger nästa omgångs första hand. Alla tärningar får därefter användas fritt under högst två omslag. 15 rader, 50 bonus vid minst 63 upptill.
K = valfritt antal upp till k. E = spelaren väljer exakt k. R = exakt k lottas likformigt bland tärningarna. P = varje tärning behålls oberoende med sannolikhet p. Spelaren väljer rad innan utfallet av arvet är känt. K=0 används även för E=R=P=0 och P=1 för E=R=5.
EV är det beräknade optimala väntevärdet med dubbelprecision. Vid poängsättning används nästa tillstånds värde givet samma hand, före övergången. Vid övergången tas max över tillåtna delmängder eller väntevärde över slumpval. För omöjlig bonus slås tillstånd med samma lediga rader samman. Omslagsskillnader inom 1e-12 behandlas som lika.
MC, standardavvikelse, andelar och medelpoäng per rad gäller simulerade spel med denna strategi. Antal ärvda och antal ärvda sexor är snitt per övergång. Alla fem är andelen övergångar där samtliga ärvs. Bonus, yatzy, yatzy_sexor och minxxx är andelar av alla partier. Sista 15 kolumnerna är medelpoäng utan bonus. Lika startfrön mellan varianter ger inte identiska kastserier.
Linux med GCC och OpenMP, cirka 4 GB fysiskt minne, använd 64 bitar.
g++ -O3 -march=native -mcmodel=large -fopenmp main.cpp -o run
OMP_NUM_THREADS=7 ./run <input >out
python3 report.py
node test.js
