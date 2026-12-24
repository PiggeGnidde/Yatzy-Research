# Hur mycket minne kostar en poäng?

Med tomt protokoll ger Bellman 248,439989378 poäng i nordisk Yatzy. Kravet är därför minst 247,439989378 poäng. Vi letade efter en modell som även ryms under 500 byte. Bästa verifierade resultatet under storleksgränsen blev 246,82536. Minsta verifierade modell som klarade poängkravet blev 999 byte. Vi har ingen undre gräns för vad som går att åstadkomma.

[Hämta den interaktiva figuren](Yatzy-Pareto.html) och öppna den lokalt. Välj gärna ”Verifierade nära gränsen”. [Hela tabellen](points.csv) innehåller 133 nya modeller och sex referenser. [Verifierad front](verified-front.csv) använder bara de tio modeller som räknats igenom fullständigt. [Skattad front](pareto.csv) inkluderar även simuleringar.

| Fil | Antal vikter | Byte | MAC | Medelpoäng | Förlust |
| --- | ---: | ---: | ---: | ---: | ---: |
| [r28](models/r28.bin) | 961 | 492 | 29 784 | 246,825358 | 1,614632 |
| [b3](models/b3.bin) | 1 822 | 922 | 57 026 | 247,394334 | 1,045655 |
| [b4](models/b4.bin) | 1 936 | 979 | 60 248 | 247,435354 | 1,004635 |
| [b6](models/b6.bin) | 1 976 | 999 | 62 323 | 247,471872 | 0,968117 |

I den första simuleringen av b4 fick vi 247,44744 och i en ny körning 247,44086. Båda skulle ha gett godkänt. Den fullständiga beräkningen visar hur lätt det är att övertolka en liten marginal.

## Sökning

1. Fyra familjer (A–D) utgick från var sitt tränat nät. 16 individer per generation under sju generationer gav 112 olika kombinationer. Generna styrde familj, antal kvarvarande insignaler, bredderna i de två dolda lagren, tre eller fyra bitar per vikt i de två första matriserna samt val av kvantiseringsnivåer. Utgången hade fyra bitar. Vilka signaler och neuroner som fick vara kvar bestämdes av vikter och gradienter vid beskärningen. Modellens indata är konstruerade från reglerna, öppna rader, bonusläge och tänkt handling.
2. Föräldrar valdes bland de fem bästa enligt simulerad poäng med varierande straff för lagring och MAC per handling. En avkomma ärvde gener genom korsning, följt av mutation. Det förekom även nya slumpade individer. Omkring två tredjedelar av förslagen begränsades till under 500 byte. Varje kandidat utgick från familjens grundvikter. Vi tränade 3 000 steg och screenade med 800 partier. Se [släktlinjer och mätningar](population.csv) och [algoritm](evolve.py).
3. Sex utvalda arkitekturer fick längre träning, bland dem r28 från kandidat 28. Vi följde upp med 15 riktade varianter, däribland familj E med en större startmodell. b6 kommer från denna uppföljning. De 21 körningarna finns i [refit](refit.csv), [bigger](bigger.csv) och [bridge](bridge.csv). Sökningen gav ingen garanti för global optimalitet.
4. 33 modeller testades med 12 000 nya partier vardera. Skattningen summerar avståndet till bästa Bellmanbeslut i de tillstånd modellen själv besöker. [Kontrollkörningen](holdout.tsv) innehåller standardfel och förlust per kast. Urvalet av vinnare innebär risk för överskattning. Fyra nya modeller kontrollerades därför med fullständig dynamisk programmering från packad fil. Den verkliga strategins förväntade poäng beräknas över alla kast, i flyttal. Ingen korrigering av handlingarna görs. Vid spel används varken sökträd eller Bellmantabell.
5. [Figuren](Yatzy-Pareto.html) väljer i första hand fullständig utvärdering, sedan kontrollkörning, till sist första simuleringen. Generationsvyn visar därför vilka arkitekturer som hunnit testas med senaste tillgängliga skattning. För den ursprungliga utvecklingskurvan, se generations och population.csv.

## Kostnadsmodell

Alla handlingar delar nät. För 65331 i första kastet och tomt protokoll finns 23 sätt att spara noll till fyra tärningar samt 15 radval. Att spara alla motsvarar att skriva nu. Med F insignaler, J och K neuroner samt P gemensamma insignaler blir antalet MAC för detta beslut 38 × (FJ + JK + K) − 37 × PJ. Referenserna i baseline.tsv är omräknade med samma återanvändning. För TinyFZ är kostnaden 4 300 nollskilda vikter en gång per tur. Förbehandling, val av handling, minnestrafik och aktiveringar ingår inte. Familjerna B, C och E använder kvadratrötter i aktiveringarna. MAC är därför ett begränsat mått på kiselkostnad eller energiförbrukning.

Modellfilen har elva byte för familj, kvantisering, dimensioner och 64-bitarsmask över insignalerna. Vikterna följer radvis, med lägsta bit först. Nivåerna och fasta regelbaserade radjusteringar finns i programkoden. Beräkningen använder float32. Byte avser filen, inte körbar kod eller RAM. En modell dominerar en annan om den är minst lika bra på alla tre måtten och strikt bättre på något av dem.

## Kör själv

Kör från denna katalog i Linux med GCC, OpenMP och Python 3. Ladda vid behov uppackade modeller från models.zip med unzip -n models.zip. Fyra verifierade viktfiler finns också direkt i models.

```sh
bash play models/r28.bin 65331 1 0 111111111111111
bash play models/b6.bin 65331 1 0 111111111111111
bash verify.sh
```

Argumenten är modell, fem tärningar, kastnummer 1–3, poäng upptill utan bonus samt lediga rader (1 = öppen). Raderna är ettor till sexor, par, två par, tretal, fyrtal, liten stege, stor stege, kåk, chans och Yatzy. Rangordningsvärdena gäller bara den aktuella handen. Det räcker med bash play för att se valen. bash verify.sh räknar igenom de fyra utpekade modellerna. Kör python3 chart.py för att bygga om grafen från sparade data, node test.js för att testa diagrammets urval.

För att göra om sökningen i en arbetskopia, kör bash build game, ./game, bash build samples, ./samples och bash repeat.sh. De medföljande startmodellerna seedA–seedE används. bootstrap.sh kan tränas om för A, B, C och E, medan seedD är m2 från förra fyrabitarsstudien. Omskolning kan ge andra modeller beroende på maskin och kompilator. Upprepad träning skriver över filer. De fasta kandidatnumren i uppföljningen avser ursprungskörningen.
