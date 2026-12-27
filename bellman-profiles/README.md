# Bellman-Yatzy • Tre spelprofiler

[Uppföljning med 100 000 träningspartier, tre sätt att öva och prov utan varning](TRAINING.md)
Kör bash run.sh i denna katalog med GCC och OpenMP. Färdigtränade vikter och skogar från Yatzy-hierarki ingår. Alla namn är lekfulla analogier. Ingen människa har testats. Det här är en jämförelse av mekanismer med olika resursbudgetar.

20 000 träningspartier för minnet, sedan 20 000 nya partier per variant med gemensamma frön. Jämförelsen använder summan av förluster i förväntad poäng vid spelarens egna 45 beslut. Dess väntevärde är skillnaden mot 248,439989. Ett fel är större än 1e-8. Perfekt betyder noll sådana fel. Kolumnen med 95 % felmarginal avser Monte Carlo för en given modell, inte träningsvariation. 

0 Grundmodell A från hierarki 60. Samma rangordning ger upp till tre alternativ.
1 Jonas. De 10 000 exakta lägen där grundspelaren samlat störst total förlust under träning. Nyckeln har lediga rader, övre poäng klippt vid 63, kastnummer och sorterade tärningar. Programmet lagrar vilka nycklar som lärts och hämtar det deterministiska optimala svaret från domaren enbart vid träff. Det motsvarar perfekt återgivning av 10 000 facitsvar.
2 Terence. Exakt Bellman med högst två rader kvar, alltså perfekt beräkning i sex beslut. Använder domarens lösning även här. Ingen mänsklig tidsmodell.
3 Magnus. Två skogar med 110 träd vardera för omslag respektive radval. Väljer bland de tre främsta, baserat på 54 egenskaper.
4 Kombinerar exakt slutspel, minne och därefter skog i den ordningen.
5 Som 4 men exakt slutspel med högst tre rader kvar.
6–11 Upprepar 0–5 med en varning om förlusten överstiger 0,5 poäng och det finns ett alternativ. Byt en gång till högst rankade andra val enligt grundmodellen. Varningen avslöjar information. Ingen inlärning under test och ingen ny varning för samma beslut. Det här är en förenklad variant av Andra chansen.
 
results har en rad per variant. Kolumnerna från vänster är id, medelförlust, 95 % felmarginal, antal fel, förlust sista två omgångarna, antal varningar, direkt vinst av byten, antal försämrande byten, antal aktiveringar av specialförmåga, antal förbättringar respektive försämringar mot grundbeslut på samma läge före varning, andel perfekta partier. Antal och vinster är snitt per parti. Direkt vinst och skillnad mellan två hela körningar kan skilja sig genom ändrade spelvägar.
