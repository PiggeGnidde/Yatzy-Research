# WP21 · Bluff-Yatzy

[Rapport och bevis](WP21-Bluff-Yatzy.pdf) · [Interaktiv figur](Bluff-Yatzy.html) · [Numeriska resultat](results.txt)

Ladda ner HTML-filen och öppna lokalt. Inga nätverksanrop behövs. Justera sannolikheten för att A har par kvar efter en nolla. Figuren visar A:s förväntade matchpoäng när B väljer sitt bästa svar. Vid jämvikt visar den ett minimaxsvar.

## Spel

A leder med två. B börjar omgång 14 med tretal och Yatzy kvar. A har par och kåk. Lediga rader och ställning är kända vid start. Därefter är tärningar och radval privata och bara poängökningen blir offentlig. Båda har tre kast per tur och får stryka en rad. Tretal ger tre gånger högsta valören med minst tre lika. Kåk kräver en triss och ett separat par. Vinst ger 1 och oavgjort ½. Ordningen är B, A, B, A.

För det isolerade spelet i rapportens första del har B enbart tretal kvar. A ska bokföra en känd hand med fem olika valörer. B ser noll. Sannolikheten att A har par kvar är i jämvikt 41,1596 %. När A också väljer sina egna omslag i det längre spelet ingår frivilliga nollor i denna sannolikhet. Rapportens strategi stryker då kåk i 6,2957 % av de tvingade nollorna.

## Körning

Från wp21 med Python 3.10+ och dess standardbibliotek, utan flaggan -O eftersom kontrollen använder assert.

```sh
python3 exact.py
python3 verify.py
python3 curve.py
node test.cjs
```

- exact.py optimerar turer med heltal och rationella tal. pool söker skärningspunkter mellan bästa svar. penultimate kontrollerar att de faktiska signalerna 0, 8 och 12 ger samma optimala svarsvärden som de antagna. start verifierar även B:s möjliga avvikelse vid noll. I avvikelsetestet får B för positiva signaler veta A:s rad, vilket ger en konservativ undre gräns för A. Detta är en lösning för de utvalda startlägena. Funktionen kan stoppa med en assertion för andra spel.
- verify.py räknar separat upp alla sätt att spara och alla multinomiala utfall för det isolerade spelet. Den kontrollerar de två sidorna av jämvikten och jämför även öppet och dolt spel.
- curve.py genererar curve.csv och HTML-filen med exakt beräknade brytpunkter avrundade vid export. test.cjs kontrollerar diagrammet i Node.
- report.py kräver ReportLab och lokalt installerade Lato och Cormorant Garamond. Anpassa sökvägarna efter behov.
- scan.cpp är en inledande flyttalssökning efter intressanta fortsättningsspel. Kör g++ -O3 -std=c++17 scan.cpp -o scan och sedan ./scan > scan.txt. Kolumnerna är vinst mot bästa rena val, första och andra möjliga kvarvarande rad för A, B:s rad, A:s ledning, sannolikhet för första raden, blandat matchvärde och de två rena värdena. Index 0–14 i protokollsordning. Bonus är redan avgjord. Sökningen testar abstrakta radkombinationer, även sådana som inte kan nås med samma offentliga signal. Den används för urval och ger ingen frekvensskattning för riktiga partier.

Studien gör inget anspråk på att vara först i litteraturen. En jämvikt i detta slutspel säger inte hur ofta bluff lönar sig från tomma protokoll.
