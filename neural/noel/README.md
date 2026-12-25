# Tre vägar till en liten Yatzykrets

**9 989 NAND2-ekvivalenter, 10 klocksteg och 242,185 poäng** blev bästa verifierade resultatet under 10 000 i den här sökningen. Bellman ger 248,439989378 i nordisk Yatzy utan omstarter. Vi saknar 5,255 poäng till kravet 247,439989378. Alla kostnader gäller kompletta beslutsvägen, med stabila externa indata från protokollet och tärningarna.

[Alla 36 punkter](pareto.csv) inklusive fyra referenser. Kolumnerna anger spår, modell, etikett, grindkostnad, medelpoäng, förlust, maximalt antal klocksteg efter start, mätmetod samt nedre och övre skattning av medelpoängen. Streck eller tom cykelkostnad innebär saknat jämförelsetal. En punkt på den empiriska fronten har högre medelpoäng än alla billigare modeller i den valda mängden. Fronten är tvådimensionell. Latens och osäkerhet är separata uppgifter.

| Krets | NAND2-ekv. | Medelpoäng | Förlust |
|---|---:|---:|---:|
| C, 24 steg | 2 325 | 91,49 ± 0,97 | 156,95 |
| A, 277 | 8 416 | 241,446 | 6,994 |
| Tidigare [773](../pulse/README.md) | 9 246 | 241,331 | 7,109 |
| A, 377 | 9 281 | 242,036 | 6,404 |
| A, 5410083109 | 9 989 | 242,185 | 6,255 |
| B, 5 pass och lärt stopp | 11 450 | 241,04 ± 0,14 | 7,40 |
| A, 3200839 | 13 574 | 243,14 | 5,30 |
| A, 4100839 | 16 019 | 243,56 | 4,88 |
| Tidigare [run0](../wild/README.md) | 19 081 | 247,444 | 0,996 |
| Tidigare run8 | 19 868 | 247,486 | 0,954 |
| A, 6000839 | 20 336 | 244,09 | 4,35 |
| A, 16000839 | 35 008 | 244,79 | 3,65 |
| A, 60000839 | 80 917 | 244,98 | 3,46 |

## A · Större beslutsträd

Vi använde samma sex sparsteg och fyra radbitar som i [Pulse](../pulse/README.md). De större träden tränades med alla sparbeslut från 24 000 Bellmanspel och minsta lövstorlek ett. Tre omgångar à 30 000 egna spel med kontrafaktiska lövmutationer följde. Kapacitetsgränsen var 1 800 till 60 000 löv per träd före förenkling. compact.py delar identiska delträd och eliminerar tester med samma svar. Därför blir de faktiska syntesstorlekarna ojämna. Vi provade också kombinationer med radträden från 773 och tog bort sällan använda förgreningar. Bästa modellen under gränsen kombinerar ett sparträd med ursprungligen 4 100 löv, beskärning vid högst tio besök i den mindre grenen och 773:s radlogik. Besöksantal gäller träningsmaterialet.

Målet uppnås för poäng av tidigare neurala modeller men de använder betydligt fler grindar och mycket längre beslutstid. Större träd i den här försöksserien gav avtagande utbyte. Det bevisar ingen övre gräns. Lärdata, sökbudget och de tillåtna sparbesluten kan alla begränsa utfallet.

## B · Flera genomgångar av samma tärningar

Den nya sparfunktionen läser även kvarvarande sparbitar från tidigare pass. Den tränades med störda tidigare beslut och tre pass vid mutation. Ett pass tar sex klockor. Vid stabilt beslut efter två eller fler pass stannar maskinen. Fyra klockor för radval följer. Sista kastet tar bara fyra steg. Maximalt 1 666 pass ger 10 000 klockor.

Läs [resultat för 4 200](b/results4200), [udda tak](b/odd.log), [större jämförelse](b/fixed.log) och [lärt stopp](b/adaptive.log). Ett tak på 1 665 respektive 1 666 pass gav 240,92 respektive 237,59 i simulering. Bland 711 286 beslut med omkast kvar i träningsmaterialet nådde 677 827 ett stabilt svar före pass 16. För 32 470 observerades skilda alternerande beslut under pass 13–16. Resterande 989 klassificerades inte. Det är en diagnos på givna händer. Frekvensen i egna spel kan skilja sig.

Vi skattade också nyttan av att avbryta efter första passet med 16 000 egna träningsspel, givet sparmask per valör och omkastläge. En tabell på 128 bitar tillåter tidigt stopp i 12 fall. Vid högst fem pass föll antalet klocksteg per spel från 566,53 till 550,44. Skattad vinst 0,004 poäng är för liten för en slutsats. Regeln kostade 71 extra grindekvivalenter. Stoppet är lärt från kontrafaktiska beslut med ett valt tidspris, inte fritt evolverat.

## C · Fri återkoppling

128 synkrona registerbitar med varsin boolesk funktion (tre ingångar per LUT, åtta konfigurationsbitar). Varje ingång kan läsa valfri föregående bit eller någon av 41 grundbitar för lediga rader, bonusunderskott, omkast och sex binära valörantal. Även utgångstapparna muteras. Ingen fast ordning mellan registren. Arkitekturen runt kärnan är vald av oss. Den sparar hela valörer och väljer första lediga föreslagna rad, annars första lediga. Imitationsmålet väger bitfel, missade rader och felaktig prioritet. En förälder, 100 000 mutationsförsök per klockdjup, frö 42, 512 exempel per sats. Resultaten är en första kontroll av denna träningsmetod. De visar inget generellt tak för fri evolution. Syntes kan ta bort register som saknar funktion.

## Mätning och reproduktion

DP summerar sannolikhet över hela spelet. Avklippta grenar begränsas av resterande massa gånger 400. Vi visar mittpunkt och intervall med vanlig flyttalsavrundning. MC använder hela spel, ett separat simuleringsfrö per spel och ackumulerad Bellmanförlust för lägre varians. MC-loggar anger modell, läge eller passtak, antal spel, skattat snitt, standardfel, faktiskt snitt och förlust per kast. Intervallen i CSV är ungefärliga 95-procentiga intervall för respektive medelvärde, utan justering för modellurval. MC för B och C är osäkrare än DP för A. A:s rader för övriga simulerade försök finns i screen-filerna.

Kostnad efter Yosys 0.72 och ABC med samma skript som Pulse. En inverterare och en NAND2 kostar vardera 1, en D-vippa 9. Modell 5410083109 innehåller 6 991 NAND2, 2 818 inverterare och 20 vippor. Vid 10 per vippa kostar den 10 009. Indatakodning, kontroll, legalitet och utgång ingår. Protokollminne, slumptalsgenerator, klockträd, pads, fysisk area och timing ligger utanför. CEC-resultat och BLIF-varningar om odrivna nät finns i summary. RTL-kontrollerna i test.log avser 30 000 fall per markerad variant, med utbytbara tärningar av samma valör. Alla modeller har inte RTL-testats.

Kör bash verify.sh i en kopia på Linux med g++ och OpenMP, Python 3, pyosys 0.72, Verilator 5.054 och vid behov VERILATOR=verilator. För en enstaka A-modell räcker följande.

    cd a
    bash build exact
    ./exact 1e-10 5410083109
    bash map.sh 5410083109
    bash test.sh 5410083109 10

För omträning behövs NumPy, scikit-learn 1.8.0 och AVX-512 med VPOPCNTDQ för C. Skapa data i varje spår med bash build game, ./game, bash build teach och ./teach >train.dat. I A kompileras mutate och eval med bash build före run.sh och small.sh. Kopiera h773 och r773_* från ../pulse relativt denna README till a före trim.sh. Kör ./prune 410083 9 10 11 12 och python compact.py 541008310 för vinnaren. verify.sh visar kombinationerna med gamla radträd. I B körs python learn.py för 2200 och 4200 med h respektive r som andra argument. Följ med bash run.sh, python compact.py 420083 och bash adaptive.sh. I C körs bash run.sh och exempelvis bash map.sh net24. Slutmodellerna för huvudförsöken ingår så att mätningarna kan göras utan omträning.
