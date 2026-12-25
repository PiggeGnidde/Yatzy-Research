# Kan spelaren nöja sig med att byta till tvåan?

P0 fattar fortfarande alla beslut om omkast och när ett kast ska bokföras. När det är dags att skriva rangordnar vi lediga rader efter P0:s kvantiserade värden, med lägre radindex först vid lika värden. Även vid omvärdering vinner den först rankade vid lika värde. Det förklarar mindre skillnader mot föregående försök med alla 15 rader.

| Omvärdering | Två kandidater | Tre | Fyra | Alla |
|---|---:|---:|---:|---:|
| Bellmans fortsättningsvärde | 0,9795 | 0,9382 | 0,9277 | 0,9244 |
| Nät 96 INT8 | 1,0277 | 0,9957 | 0,9895 | 0,9895 |
| Nät 128 INT8 | 1,0090 | 0,9734 | 0,9658 | 0,9650 |

Ungefärlig förlust per parti mot 248,439989378 med mittpunkten av varje beräkningsintervall. Om Bellman bara får byta till tvåan efter tredje kastet blir förlusten 1,0016–1,0027. Bellman är en referens som antar optimal fortsättning. Andra regler kan teoretiskt fungera bättre med P0 som fortsättning.

## Boolesk återkoppling

Två registerpar uppdateras sekventiellt under radsökningen, varefter ett kombinatoriskt beslutsträd kan ändra rad. Inga extra klockcykler har lagts till. Frekvens och effekt är inte verifierade. Trädets 49 signaler beskriver marginal, de två radnumren, bonusunderskott, protokollmask och radindikatorer. Vid marginal över 8 poäng görs inget byte.

Från 42 000 P0-partier används 35 000 för att träna kostnadsviktade klassificeringsträd, 5 000 för evolutionärt urval och 2 000 för lokal kontroll. Träningen använder skillnaden i Bellmanvärde. I 36 generationer muteras trösklar och delträd korsas eller kapas. Urvalet bestraffar antalet förgreningar som approximation till arean. Slutlig area mäts genom syntes.

| Variant | Hela P0 med tillägg i NAND2-ekvivalenter | Förlust |
|---|---:|---:|
| Utan tillägg | 11 977 | 1,441 |
| tree8 | 12 962 | 1,433 |
| tree32 | 13 013 | 1,425 |
| tree112 | 13 248 | 1,407 |

Grindmodellen räknar 9 per D-vippa, 1 per NAND eller inverterare. ABC:s ekvivalenskontroll med varningar för odrivna nät finns i summary. Verilator jämför val, värde och cykler på 15 riktade stickprov per variant, inklusive fem framtvingade byten på sista kastet och två tidiga bokföringar. För tree112 krävs också ett tidigt byte. Testerna täcker inte alla tillstånd.

Bästa rena mjukvaruträdet med 55 signaler når cirka 1,302. Det använder även radpoäng, bonusläge, antal lediga rader, bästa värde och återstående summavikt. Det är fortfarande långt från en poäng. Nätförsöken använder vikterna från ../rows och har ingen uppmätt area. Att bara jämföra tre utgångar krymper inte automatiskt de dolda lagren.

## Reproduktion

Kör bash repeat.sh i denna katalog med samma miljö som ../rows. Lägg till argumentet train för omträning med NumPy och scikit-learn 1.8.0. Övriga körningar använder sparade träd. V behövs för referensen och träningen. De lärda spelarna läser inte V vid spel.

EV-kolumnerna anger program, variant, avskärning, lägsta och högsta EV, radbyten per parti, anrop per parti för marginalstyrning och kontrollerad sannolikhetsmassa. Sannolikheter propageras genom hela partiet. Avskurna tillstånd får mellan 0 och 400 återstående poäng, utan separat flyttalsfelgräns. I limit.ev anger minus att endast sista kastet granskas. I rerank.ev adderas 100 till kandidatantalet för bredd 128. I gate.ev och more.ev adderas 1000 till marginalen för bredd 128. Marginalen anges i sextondels poäng. Den första körningens beteckningar har räknats om till samma format som den andra. Vid minst två rader och marginal högst tröskeln omvärderas de tre bästa. Anropsantalet beräknas från spelade tillstånd. Simulatorn förberäknar nätens svar för att testa alla varianter parallellt.

Bredd 128 vid marginal 7 poäng ger 9,267 anrop och 0,9977–0,9989 poängs förlust. Bredd 96 vid 12 poäng ger 12,191 anrop och 0,9958–0,9972 poängs förlust. Med 10 poäng för bredd 96 ligger målgränsen inom intervallet. Sällsynta byten innebär alltså inte att ett enkelt marginaltest kan hitta dem med få anrop.
