# Rättvis Yatzy, första sökningen

resultat.csv är semikolonseparerad med svensk decimalmarkering. De fem första kolumnerna anger reglerna. Vid noll bonus ignoreras gränsen och bonusfrekvensen lämnas tom. De sista 15 kolumnerna visar procent nollor i svenska protokollordningen. SD är populationsstandardavvikelsen över alla rader, RMS är roten ur medelkvadraten. Max är största strykprocent. Lägre är bättre för dessa mått. Medelpoäng är endast jämförbara inom samma poängsystem.

Kompilera med g++ -O3 -march=native fair.cpp -o fair och kör exempelvis ./fair 50 63 50 15 20. Använd gräns 1–105 vid positiv bonus. Programmet skriver de fem regelvärdena, förväntad poäng, sannolikheten att nå gränsen (ignorera vid noll bonus) och 15 strykprocent. Varje rad i CSV kan räknas om med sina fem första kolumner. Sökningen är ett urval, inte ett komplett rutnät. För att återskapa CSV från råutdata, kör python3 export.py i den uppackade katalogen.

Bellman maximerar slutpoängens väntevärde med fem oberoende rättvisa tärningar, fria sparbeslut, tre kast och 15 omgångar. Lika bra radval inom 1e-11 avgörs i protokollordning. Vid lika bra sparval behålls först funna maximum, med företräde för att behålla fler om redan valt. Lika bra strategier kan ge olika strykfördelning. Sannolikhetsmassa förs framåt för vald policy. Programmet kontrollerar att summan blir ett och att medelpoängen stämmer med startvärdet. Flyttalsavrundning förekommer.

## Gräns för den mest strukna raden
Kompilera dual.cpp på samma sätt och kör ./dual 0 0 1 1 1. Endast liten stege, stor stege och Yatzy har värde, de övriga 12 rutorna fungerar som fria platser. Symmetriska fria platser hanteras i fast ordning. Välj vikterna 1, 1, w. Om M är maximala förväntade poängen i detta hjälpspel, måste varje strategi ha minst en strykandel på minst 1 − M/(2+w), eftersom maximum är minst det viktade snittet. dual.txt visar w, undre gräns i procent, stegarna i snitt och Yatzy. En enda vikt räcker för att ge en gräns. Ingen garanti att den uppnås med vanliga poängregler.

Kompilera bound.cpp och kör ./bound 0 0 50 15 20 -1 för att maximera antalet ifyllda rader med poäng. Vid -2 maximeras i stället bara sannolikheten att få Yatzy. Dessa två körningar finns i kontroll.txt, i ordning -2, -1. Strategin för enbart Yatzy är likgiltig inför övriga rader.
