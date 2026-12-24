Svensk Yatzy, 19 tumregler
Bygg med g++ -O3 -std=c++17 yatzy.cpp -o yatzy
Kör ./yatzy > results.txt
Standardargument 1000000 20261223 (antal spel, MT19937-frö). Upp till en miljon spel.
Inga tabeller från Bellmanmotorn används vid spel. Referensvärde 248.4399893778553.
Träningskörningar för urval och parameterjustering använde andra frön, 1234 och 4321.
Varje spel förgenererar tre jämnt fördelade femtärningskast för varje omgång.
Vid omslag används så många av de fem nya talen som behövs. Samma omgång
och slag får samma slumptal i alla varianter. Kasten genereras med rejection sampling.
Hållmasken använder bitar 1–6 för valör, bit 7 för högst en per valör.
126 behåller alla. Frivilligt stopp följs alltid av ordinarie radval.

results.txt
Första raden visar huvudstrategins medelvärde, standardavvikelse, antal med bonus,
antal med Yatzy, antal med minst 300 samt percentiler 10, 50 och 90.
Andra raden visar snittet per rad i ordning ettor–sexor, par, två par, tretal,
fyrtal, liten, stor, kåk, chans, Yatzy. Bonus tillkommer.
Kontroll 1 sparar högsta sidotärningen med exakt triss och två olika sidotärningar
när kåk är ledig, efter både första och andra slaget. Kontroll 4 bara efter första.
Kontroll 2 respektive 3 ändrar priset för Chans till 17 respektive 24.
Differenser beräknas parat mot huvudstrategin, ±1,96 standardfel.
histogram.csv visar slutpoäng inklusive bonus för huvudstrategin.
