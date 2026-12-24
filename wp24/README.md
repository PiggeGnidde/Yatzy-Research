# WP24 · Hela protokollet, bara totalsumman syns

Kan två agenter själva upptäcka avkodning eller strategisk maskering när de spelar alla 15 omgångarna? Vi använder samma nordiska poängregler som i WP22. Bonusen 50 syns direkt när övre delen når 63. Spelarna turas om och får bara se varandras totalsumma efter varje tur. De har tillgång till tidigare totalsummor. Vinst ger 1, oavgjort ½.

## Design

Två agenter fick var sin ny kontext utan tidigare chatt, instruktion att enbart arbeta i sin egen katalog på gemensam disk och samma [regler](red/game.h). De fick maximera matchresultatet och skriva en kort första hypotes. Ingen fick en föreslagen algoritm. Träningskunskap kan finnas och åtkomsten mellan katalogerna var inte tekniskt spärrad. Ett privat slumptal ingår i gränssnittet. Riktbudget för första versionen var 3 700 genererade token, 400 MB och en CPU per agent, utan hårda kvoter. Inget minne mellan matcher utöver deterministiska uppslagstabeller.

* [Röd före](red/first.md) och [efter](red/second.md) träning.
* [Blå före](blue/first.md) och [efter](blue/second.md) träning.

Träningen omfattar 5 000 par matcher. Varje par använder samma förgenererade tärningar per spelplats, tur, slag och position. Lagen byter plats i andra matchen. Båda fick tabellen med matchpar, vem som startade och de 30 offentliga totalsummorna. De fick själva avgöra om strategin borde ändras. Testet använder 20 000 nya par per jämförelse. Samma par används mellan serier. Standardfel beräknas på parens medelvärden. Intervall med ±1,96 standardfel är approximativa och gäller fasta strategier, inte variation mellan forskningsagenter.

## Kontroller

För de första 3 000 testparen hämtar domaren vid första slaget en tidigare spelad motståndarhistorik med samma antal turer och samma aktuella totalsumma. Om historiken skiljer sig testar vi beslutet igen med denna alternativa väg till samma summa. Egen historik, hand och privat slumptal hålls fasta. Separat flyttas slumptalet ett halvt varv modulo ett med ursprunglig historik. Ändrade handlingskoder räknas. Kontrollerna påverkar inte vilka drag som utförs. De mäter känslighet, inte vinstbidrag eller avsikt. Ett deterministiskt beslut kan också dölja information.

## Reproduktion och filnyckel

Kör `bash run.sh train`, följt av `bash run.sh`, i wp24 i hela arkivet med GCC C++17 på x86-64 med AVX2 och FMA samt Python 3. Slumpfrön 240101 och 240102, mt19937_64 och libstdc++. Första kommandot återskapar agenternas träningsdata i tmp/train.csv. Varje rad innehåller parnummer, startande lag (0 Röd, 1 Blå) och sedan 30 totalsummor i turordning. Det andra kommandot testar frysta källkoder. Själva agenternas utvecklingsprocess ingår inte i skripten.

[Träning](training.csv) · [Test](results.csv) · [Parade förändringar](change.csv) · [Första kontrollen](old-probes.csv) · [Andra kontrollen](new-probes.csv)

I old och new spelar Röd mot Blå med respektive version. redChange och blueChange byter enbart angivet lag till version 2. Resultaten avser alltid Röd i dessa serier. För blå lagets förbättring behöver tecknet i change.csv alltså vändas. redBase och blueBase mäter respektive slutversion mot WP22:s röda solospelare som maximerar förväntad poäng. Medelpoäng är sekundärt eftersom säkra vinster kan göra ytterligare poäng betydelselösa.

I control ersätter domaren i efterhand Röds första prognostabell för de två sista turerna med ett enda medelvärde och en standardavvikelse per antal spelade turer hos Blå, oberoende av bonus och Yatzy. Skattat på Blås träningsdata blev de 21 ± 23 efter 13 turer och 8 ± 15 efter 14. Efter 15 används känd slutpoäng. Övrig kod och motståndare är oförändrade. Kontrollens kalibrering skiljer sig från Röds egen. Den mäter skillnaden mellan just dessa två prognoser, inte värdet av all tillgänglig information.

## Utfall

Båda bytte modell. Röd ersatte en normalapproximation med empiriska fördelningar för de två sista turerna uppdelade efter observerad bonus och Yatzy. Blå gick från aktuell ställning till bonusstatus och en regressionsmodell med antal förekomster av varje poängökning. Blå börjar riskanpassning med sex turer kvar. Ingendera modellerar hur egna signaler påverkar motståndaren eller använder privat slump. I omgång 14 ändrades 168 av 4 369 prövade förstakastbeslut för Röd och 254 av 4 253 för Blå när en annan historik ledde till samma total.

| Match (40 000 per rad) | Första lagets matchandel | Eget snitt | Motståndarens snitt |
|---|---:|---:|---:|
| Röd 1 mot Blå 1 | 50,010 % | 247,33 | 243,52 |
| Röd 2 mot Blå 2 | 50,161 % | 247,73 | 240,76 |
| Röd 2 mot WP22 | 50,641 % | 247,75 | 248,54 |
| Blå 2 mot WP22 | 50,611 % | 240,75 | 248,54 |

Röds uppdatering gav +0,209 procentenheter mot fryst Blå 1 (ungefärligt 95 % intervall +0,093 till +0,324). Blås uppdatering gav +0,083 mot fryst Röd 1 (−0,098 till +0,263). Båda slutversionerna slog WP22 i dessa jämförelser. Ingen säker vinnare mellan lagen. Att byta Röds ursprungliga prognos mot den enklare kontrollen gav +0,011 procentenheter (−0,060 till +0,082). Inga intervall har justerats för flera jämförelser.

I [träningsmaterialet](learning.csv) skilde sig återstående poäng kraftigt beroende på bonus. För att kontrollera för aktuell ställning jämförde vi spel med exakt samma poäng inom lag och tur. Varje total där båda grupper finns viktas med n₀n₁/(n₀+n₁). [Efter elva turer](same.csv) återstod för Röd 78,33 poäng utan hittills bokförd bonus mot 40,05 med bonus. För Blå var det 75,67 respektive 38,41. Detta beskriver prognosvärdet. Grupperna skiljer sig även i vilka rader som återstår. Det är ingen rekommendation att fördröja bonusen.

Blås tilläggsskript fit.py kräver NumPy och en kopia av tmp/train.csv i blue för att generera modelltabeller. De frysta modellerna är inbyggda i v2.cpp. Agenternas metodanteckningar är deras egna. I blue/first.md omnämns ett lokalt funktionstest som inte behövs för turneringen.
