# World Yatzy Tour och dubbelrekordet
I den publika kopian är profilnamn ersatta av löpnummer och profillänkar borttagna.

starts.csv återger antalet starter per spelare och år enligt kolumnen Matcher i de 20 offentliga profilerna som gick att följa från truppen. Detta är tävlingsstarter som kan innehålla flera partier. Sidorna kan ändras och har olika uppdateringsdatum. 2026 är preliminärt. Årsställningarna 2014–2025 anger 6, 5, 16, 18, 14, 18, 26, 26, 34, 31, 28, 45 tävlingar. Antalet spelade protokoll i Fri Hel är okänt. 5000 är ett räkneexempel motsvarande cirka tre sådana protokoll per start.

WYT anger toppresultaten 340, 340, 339 och 337. Analysen utgår från en fullständig rapportering av alla resultat på 340 eller mer. Den inkluderar enbart individuella hela partier med tre slag, bonus 50 vid 63, oberoende rättvisa tärningar, inget omspel och högsta förväntade egen poäng som mål. Regeltillägget modelleras som att ingen nollruta får skrivas före Chans. Fysiska missöden, bestraffningar och anpassning till en motståndare ingår inte.

wyt.cpp räknar först ut optimal medelpoäng för alla nåbara tillstånd och sedan sannolikheten för poäng minst 329 till 374 under den strategin. Vid lika värde används första alternativet i kodens ordning. Filerna tail och scenarios.csv innehåller beräknade sannolikheter, i skalan 0–1. För N oberoende partier med p = P(X≥340), q = P(X≥341) gäller P(exakt två 340 och ingen högre) = N(N−1)/2 · (p−q)² · (1−p)^(N−2). För delad topp summeras motsvarande uttryck över 329–374. Utelämnad sannolikhet är högst P(max<329). Toppnoteringar räknas per protokoll oberoende av spelaridentitet. Inget av dessa exakta mönster utgör i sig ett p-värde.

Kör från katalogen med GCC, Python 3 och NumPy. Förberedda resultat ingår. Slumpkontrollen samplar de tre största utfallen i en miljon syntetiska tourhistoriker via ordningsstatistik för likformiga variabler.

    g++ -O3 -march=native -fopenmp wyt.cpp -o wyt
    OMP_NUM_THREADS=8 ./wyt >tail
    python3 analysis.py

## Källor utöver länkarna i starts.csv

- https://www.svenskalag.se/wyt/sida/51320/rekord
- https://www.svenskalag.se/wyt/sida/47039/wyt-slutstallningar
- https://www.svenskalag.se/wyt/sida/47036/regler
- https://www.svenskalag.se/wyt/sida/47040/spelformat
- https://www.svenskalag.se/wyt/sida/47037/poangrakning
