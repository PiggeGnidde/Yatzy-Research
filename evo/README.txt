YATZY • evolution av viktade regler
==================================
Sluttest med 1 000 000 spel per modell, samma oberoende testfrö 96103271.
Varje .w har en rad per aktiv vikt (id, vikt, engelsk etikett).
De två fasta grundreglerna ingår också i K. Summera bidrag, välj högst.
Den körbara definitionen av alla villkor finns i features.h. Id:n under 256
styr radval. Övriga styr vad som sparas, med 256 som offset.

REPRODUCERA SLUTTESTET
Linux med GCC. Inga externa data krävs. Kör bash test.sh.
För snabb kontroll kan du köra bash test.sh 10000.
Sparade råresultat i test1 och test2 har kolumnerna modell, K, medelvärde,
standardavvikelse, antal med bonus, antal med Yatzy, antal med minst 300.
Uppskattat standardfel = standardavvikelse / sqrt(antal spel).
Validering och test använder andra frön än sökningen. Vid test får varje modell
samma 45 slumptal per spel. Varje slumptal representerar 5 oberoende tärningar.
Omkast använder så många nya tärningar som behövs i ordning. Spel utan omkast
förbrukar ändå slumptalet. Utfall mellan strategierna är därmed parade.

REGLER
Svensk Yatzy, 15 rader, 50 bonus vid 63. Högsta paret. Två olika valörer
för två par och kåk. Liten/stor stege 15/20. Yatzy ger 50 utan extra bonus.
1. Omslag: Alternativen är i turordning släpp allt, alla av en valör (högsta
först), stor resp liten stege om ledig (ett ex av varje passande valör),
båda grupperna vid två par eller kåk, alla 5–6, alla 4–6, behåll allt.
Envalörsalternativen får antal tärningar som grundpoäng, övriga får noll.
Vid lika väljs första alternativet. Ett behåll-allt-drag förbrukar ett omslag.
2. Radval: Alla lediga rader får sina riktiga poäng som grundvärde.
Vid lika väljs tidigaste raden i ordning 1–6, par, två par, tretal, fyrtal,
liten, stor, kåk, chans, yatzy. Före jämförelse läggs vikterna till.
K-2: Varje aktiv term är ett villkor eller tal gånger en vikt. En vikt kan
vara gemensam för alla sex valörer. Fasta kandidater, särdrag, utslagsordning
och max-operation räknas inte separat. Detta är ett mått på modellstorlek.
Ingen garanti för att de är lika lätta att använda för en människa.
I regeltexterna: upper är sifferrad, face är valör, delta är poäng minus
tre gånger valören. Balans är övre delsumma minus tre gånger summan av
redan ifyllda valörer. Live betyder att bonusen ännu är möjlig och ej nådd.
Uncovered negative delta = min(0,delta+max(0,balans)) om live, annars 0.
Ett villkor som är sant ger 1, falskt ger 0. Avdragen ändrar bara rangordningen.

SÖKNING
C++17. Filer med träningskod ligger under research. För att köra om sista
sökningen: bash research/train.sh (kräver AVX-512, OpenMP, cirka 1 GB RAM).
Filerna a2/0-100.w till a2/3-100.w ingår som fasta startindivider.
solve.cpp räknar Bellmantabellen, samples.cpp skapar exempel på beslut.
Av 16000 träningsspel används en del med utforskning. Läraren väljer vad som
ska sparas ur kandidatlistan men räknar optimal fortsättning för värderingen.
Vid varje övning används förlusten mot bästa fri fortsättning vid just det
beslutet. Träningen approximerar den genomsnittliga förlusten med 49152
exempel på radval och lika många på omkast, de senare med dubbla vikten.
Urvalet av tillstånd är inte exakt det som slutstrategin besöker.
Evolutionsstrategi (1+lambda), åtta linjer, högst 100 mutationsförsök per
generation. Viktändring, borttagning, ersättning, tillägg eller dubbeländring.
Grovsortering på 1024 exempel. Upp till tre prövas på hela träningsurvalet.
Bästa förbättring överlever. Beskärning ett steg i taget 100 till 5 med ny
optimering vid varje steg. Tidigare pilotsökningar byggde upp från K=5 med
två särdragsbibliotek (research/old.cpp resp evolve.cpp).
I pilotmaterialet kunde ett poänglöst slutläge med likvärdiga drag generera
extra träningsexempel. Åtgärdat före beskärningen. Inga träningspoäng
används som testresultat. Simulatorn väljer alltid bland lediga rader.
Validering: 30000 spel per kandidat med frö 567821. val2, val3 och v3temp.
För K=49,51,53,54 valdes modellen med lägst träningsförlust i log3 direkt.
Övriga slutmodeller valdes efter snitt i validering bland testade kandidater
med exakt K. Inga vikter ändrades efter att respektive modell gick till test.
Alla .w som används i sluttestet finns i paketet. Nya träningskörningar kan
ge andra lokala optima. Konfidensintervall anger endast spelens samplingsfel.
