# Radval efter avslutad kastserie

Bellman ger 248,439989378. Gränsen för en poängs förlust är alltså 247,439989378 i väntevärde. P0 bestämmer vilka tärningar som sparas och när vi skriver, även vid tidigt stopp. Först därefter får specialisten byta rad. Den befintliga strategin får därmed andra protokoll att spela vidare från.

| Spelare | Förväntad poäng, nedåt och uppåt avrundade gränser |
|---|---|
| P0 | 246,99852–246,99944 |
| P0 + 96 bred, 7 bitar | 247,43914–247,43920 |
| P0 + 96 bred, adaptiv, tröskel 2 | 247,44769–247,44776 |
| P0 + 96 bred, 8 bitar | 247,45003–247,45010 |
| P0 + 128 bred, 7 bitar | 247,45823–247,45959 |
| P0 + 128 bred, 8 bitar | 247,47448–247,47580 |
| P0 + 128 bred, adaptiv, tröskel 1 | 247,47000–247,47134 |
| P0 + Bellman för radval | 247,51495–247,51622 |
| P1 + 128 bred, 8 bitar | 247,43601–247,43733 |

128-modellen med 8 bitar ändrar i snitt 0,524 beslut per parti jämfört med vad P0 skulle valt i samma lägen. Den tar hem cirka 92 procent av förbättringen med Bellmans radval. Oraklet optimerar för fortsatt optimalt spel. Det ger ingen garanterad övre gräns för en spelare som fortsätter med P0.

## Tre försök

1. Träna på 600 000 beslut från 40 000 P0-partier, testa lokalt på 2 000 andra. För varje ledig rad lär sig nätet V(efter) + eventuell ny bonus − V(före). De sex övre raderna har vardera sex möjliga antal, de nio andra har en utgång var. Addera kastets verkliga radpoäng och välj största summan. De 83 ingångarna omfattar handgjorda bonuströsklar och protokollbitar. Ingen Bellmantabell behövs under spel. Tre dolda ReLU-lager. Den lokala förlusten på fasta testlägen sjönk från 0,478 till 0,025 med flyttal och bredd 128.
2. Mutera lagerprecision och nollning på bredd 128 i tio generationer. Urvalet använder 30 000 träningsexempel och en kostnad för lagringsbitar. Båda slutkriterierna valde sju bitar rakt igenom utan extra nollning. Det gav ingen vinst mot enhetlig kvantisering. Den separata breddsökningen var effektivare. Heltalsfilerna använder en byte per vikt även vid lägre precision, 32 146 respektive 50 962 byte inklusive skalor och bias. Aktiveringar i dolda lager har nio bråkbitar, ackumulatorer är 32 bitar. C++ använder även flyttal för indata och slutjämförelser.
3. Avrunda bort två låga viktbitar i första passet. Kör om med originalvikter när marginalen är under en poäng. Vid bredd 128 blir det 2,275 extra anrop per 15 radval. Parametrarna måste fortfarande finnas i full precision. Energi och körtid för nätet har inte mätts.

## Grindar

P0 ensam kostar 11 977 NAND2-ekvivalenter. Nätet ovan tillkommer och är ännu inte syntetiserat. För de små kretsarna tränade vi i stället fasta tillägg med fyra koordinatsvep mot Bellman. De används enbart efter tredje kastet. small har ett värde per rad och wide har 153 värden. one-filerna isolerar ett enda värde från small.

| Hela kretsen | NAND2-ekvivalenter | Förlust, cirka |
|---|---:|---:|
| Direct + one152 | 9 924 | 2,474 |
| Direct + small | 10 111 | 2,463 |
| Direct + wide | 10 414 | 2,442 |
| P0 + small | 12 176 | 1,427 |
| P0 + wide | 12 426 | 1,403 |

one152 sänker värderingen av Yatzy-raden med 0,25 poäng vid sista kastet. Ändringen inkluderar strykningar. Små skillnader i area kan bero på hur ABC mappar logiken. Samma kostnadsmodell som tidigare, en enhet per NAND och inverterare, nio per D-vippa. Inkluderar indatakodning, tillstånd och urval. ABC jämför före och efter grindmappning, med varningar för odrivna nät i summary. Verilator jämför rad, värde och cykler mot C++ på samma 20 sista kast för varje konstruktion. Det är stickprov.

## Reproduktion

Kör bash repeat.sh replay här för färdiga modeller utan Bellmantabell. Kör bash repeat.sh för att även träna om, generera RTL, mappa och testa. Använd Linux x86-64, GCC med OpenMP, NumPy, Pyosys med ABC och verilator-cli. Sätt VERILATOR=verilator vid behov. Omträning kan bero på BLAS och kompilator. Skriptet hämtar gemensamma källor från syskonkatalogerna i repot.

EV-filerna visar program, modell, tröskel, nedre och övre EV, byten per parti, extra anrop och total sannolikhetsmassa. Vi propagerar sannolikhet genom spelet, inklusive nya tillstånd efter radbyten. Tillstånd med massa högst tröskeln bidrar med 0 till 400 återstående poäng. Intervallen avser denna trunkering, utan separat gräns för flyttalsfel. Tecknet ~ anger antalet bortavrundade bitar. @ anger grov modell, fin modell och marginal, med modellindex från noll i respektive fil. main.ev använder flyttalsaktiveringar. int.ev, int96.ev och tight.ev visar heltalskärnan. I tight.ev är @0,0,1 en kontroll med samma modell i båda passen.
