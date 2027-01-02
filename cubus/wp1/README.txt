Cubus sapiens • WP1 • 2 januari 2027
Kör på Linux med g++, OpenMP, Python och NumPy
g++ -O3 -march=native -fopenmp cubus.cpp -o sim && OMP_NUM_THREADS=4 ./sim >events
python experiment.py
python rescale.py
events ingår för exakt återspelning. Tre uint8 per globalt kast anger sida 1–6, pausklass 0/1/2 och om Alice kastas om inom omgången. Första kastet i varje omgång gäller alla. 30 000 partier, 15 omgångar, optimal väntevärdespolicy enligt CSI WP5, 248.439989378 p. Likvärdiga fysiska tärningar väljs slumpmässigt. Avslut vid behåll alla. Inget separat tidsbidrag för rullning. Sista pausen räknas fram till ett tänkt nytt parti.
Endast egen sida och tid mellan egna kast går till agenten. Sidorna är rena index. 4 Hz avrundat och mättat till 63 tick. Sex signerade 8-bitars räknare, 6 bitar adaptiv tröskel, 6 bitar timer, 3 bitar sida, totalt 63 bestående tillståndsbitar. Extern händelsedetektering och kombinatorisk logik räknas inte. Alla register startar på noll. Över/under tröskel ger +1/-1 till sidans räknare och till tröskeln. Lika ger noll. I rescale halveras alla sex mot noll vid absolutvärde 127. Rescale är en efterhandsanalys på samma data.
equal 2 s per globalt kast, iid lognormal med medel 2 s, mixed lognormal med medel 2/5/20 s inom omgång/ny omgång/nytt parti. Log-sigma 0.45. shuffled permuterar sidor globalt för mixed. noClock ger konstant tid per egen landning.
Resultatfiler visar först antal och råa medel och andel över 3 s. Därefter kolumner
N, antal separata block, sexa över etta, sexa högst, strikt korrekt hel ordning, prognosträff, jämförelseprognos.
Oavgjort ger delad poäng utom vid strikt ordning. Varje block startar om mitt i den sammanhängande strömmen utan synkronisering med protokollet. Block är ej garanterat oberoende. Prognoser i andra halvan görs före varje ny väntan med fortsatt inlärning. Tecknet på sidans räknare gissar över/under aktuell tröskel, jämförelsen använder summans tecken. Lika ger halv poäng. Poängberäkning och blockindelning görs av försöksledaren.
