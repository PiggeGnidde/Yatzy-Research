# En bitoperation som fick Bellman att släppa en poäng

Nordisk Yatzy, 15 rader, 50 i bonus vid 63. Bellmans optimum är 248,439989378. Gränsen är 247,439989378. Vi räknar från tomt protokoll utan omstart. Samma program värderar varje lagligt beslut direkt. Spelaren väljer högsta värdet med första alternativet vid lika. Ingen sökning över framtida kast under spel.

| Modell | Byte | Medelpoäng¹ | Förlust |
|---|---:|---:|---:|
| pure, utan neuralt nät | 499 | 240,4128 | 8,0272 |
| free, efter mutation | 499 | ≈241,96 | ≈6,48 |
| r28, heltal | 492 | 246,8243 | 1,6157 |
| spruce, r28 plus två instruktioner | 498 | 246,8573 | 1,5827 |
| b4, heltal | 979 | 247,4347 | 1,0053 |
| one, b4 plus en instruktion | 982 | 247,4421 | 0,9979 |
| four, b4 plus fyra | 991 | 247,4477 | 0,9923 |
| large, b4 plus sex | 997 | 247,4484 | 0,9916 |
| top, b6 plus 66 | 1 197 | 247,4802 | 0,9597 |

¹ Avrundade nedre intervallgränser utom free som är simulerad. Förlusten beräknas mot Bellman.

## Vad hittade evolutionen?

I [one.gp](one.gp) följs det 979 byte stora b4-nätet av tre byte, hex 2e 21 3a. De betyder bitvis OCH mellan signalerna 46 och 33, med vikt 1/16. När Chans är ledig och två omkast återstår är de två signalerna identiska. I övriga fall är minst en noll. För ett förslag att behålla n tärningar med summan S blir justeringen av nätets värde därför

    (S − 4n) / 64   vid första kastet om Chans är ledig
    0               annars

Den gäller även om S är mindre än 4n. Det här är poäng i modellens interna rangordning. Att addera 1/64 där ger ingen garanti om en viss faktisk vinst. [Kontrollprogrammet](explain.cpp) jämför formeln med heltalsprogrammet över 465 alternativ, alla 64 bonusavstånd och två protokoll med Chans öppen respektive stängd.

I [samtliga 252 sorterade öppningskast](flip.cpp) ändras tre beslut. Med 52211, 53221 och 54221 byter nätet från tvåorna till femman. Bellman väljer femman i alla tre fallen. För 53221 leder tvåorna först med 7/1024 internt. Tvåorna tappar 64/1024 och femman vinner 16/1024. Bellmans skillnad är cirka 0,088 poäng för detta kast vid optimalt fortsatt spel. Se [rådata](opening.txt) i ordningen kast, före, efter och Bellman. Varje alternativ följs av båda nätvärdena i tusentjugofjärdedelar och Bellmans relativa värde i poäng.

Med [65331](65331.txt) behåller båda modellerna treparet vid första kastet. Sista kastet med samma hand ger noll på liten stege. De tre raderna per modell är separata exempel med tomt protokoll.

## Försök

* [evolve.cpp](evolve.cpp) börjar med en tom graf eller ett tidigare nät från [NAS](../nas/). För varje nytt block testas 96 individer över tio generationsbyten. Tolv föräldrar överlever. Nya uttryck kombineras, kortas, växer och byter operator eller koppling. Ett block innehåller en till fyra instruktioner. Noder får återanvändas av senare block. Urvalet anpassar skillnaden mellan två beslutsvärden mot Bellman med 4 096 stickprov och en ny dragning för finalisterna. Samma 24 000 träningslägen återanvänds.
* [mutate.cpp](mutate.cpp) öppnar sedan hela grafen för lokala mutationer. Endast förbättringar i summan av förlorade Bellmanpoäng på träningsbesluten accepteras. Från pure till free gjordes 1 600 försök, från tree till spruce 450 och från med till slim 900. Se [loggarna](logs/). ”Fri” gäller val av operationer och kopplingar inom denna grammatik. Indata, baspoäng och beslutsregel är givna.
* [results.csv](results.csv) innehåller verifierade intervall. [check.cpp](check.cpp) för sannolikhetsmassa framåt över alla tärningsutfall enligt spelarens egna beslut. Mycket små tillstånd utelämnas. Redan intjänade poäng behålls och resterande belopp begränsas av 400 gånger utelämnad massa. 400 överstiger spelets teoretiska maxpoäng. Intervallen täcker avklippningen, med sedvanlig avrundning i double. Massan kontrolleras mot ett. Ingen Monte Carlo används i dessa rader. [sim.txt](sim.txt) redovisar separata skattningar genom summerad Bellmanförlust längs egna partier, med antal partier, EV, standardfel och förlust från kast ett, två och tre. Fri GP efter mutation skattas till 241,96 ± 0,07 vid ungefär 95 procent. Resultaten visar ingen undre gräns för möjlig modellstorlek.
* [gp.h](gp.h) använder en byte noll för ren GP eller NAS-formatets hela modell följd av instruktioner på tre byte. Två källindex, fyra bitar operator och fyra bitar tecknad skalning inklusive möjligheten att bara spara mellanresultatet. Register 0–63 kommer från [C.h](C.h), 64–78 är öppna rader, 79–84 antal sparade per valör, 85 bonusavstånd gånger åtta, 86 noll, 87 nätets utvärde skiftat fem steg åt höger. GP använder 16-bitars mättnad med åtta bråkbitar, nätet och totalen tio bråkbitar. Två dolda lager med styckvis linjär aktivering ersätter NAS-modellens flyttalsberäkning. Samma vikter kan därför ge andra beslut.
* Byte avser programmets modellfil inklusive kopplingar, skalor och vikter. Fasta indatafunktioner, poängregler, grundjustering per rad, exekveringslogik och arbetsminne ligger utanför. [pack.py](pack.py) gör dessutom en förlustfri ANS-kodning av fyrabitarsvikterna med frekvenstabell i filen och kontrollerar avkodning byte för byte. Den kräver uppackning. Exempelvis tar one.gp 982 byte direkt och 924 byte arkiverad. Det senare måttet bör jämföras med 938 byte för arkiverade b6.

## Vad har syntetiserats?

[rtl.cpp](rtl.cpp) genererar en kombinatorisk SystemVerilog-modul för en kandidat. Ingången x innehåller 86 signerade 16-bitarsfält med fält 0 längst till höger. De första 64 har tio bråkbitar, resten följer GP-formatet. prior är radens grundjustering plus omedelbara ordinarie poäng med tio bråkbitar. Utgången value är ett signerat 32-bitars rangvärde i samma format. Programmet är fast inbyggt i logiken. Att lagra programmet i ROM och tidsdela en ALU är en annan konstruktion.

Sex kretsar kontrollerades vardera med 10 000 testvektorer mot C++ i Verilator 5.054. Se [resultaten från Verilator och Yosys 0.72](hardware.txt). För pure.gp gav generisk syntes utan ABC 93 502 logikceller. De övriga tabellerna visar operationer före grindmappning. Ingen cellbiblioteksmappning, fysisk layout, effekt eller klockfrekvens har uppmätts. Konstruktionen omfattar beräkningskärnan. Indatakodning inklusive rotuttryck, generering av lagliga alternativ och val av högsta värdet sker utanför modulen.

## Kör lokalt

Linux med GCC, OpenMP och Python 3.10+. Kör i en arbetskopia. Första kommandot reproducerar verifieringen av de levererade modellfilerna utan lärardata. Noll som gräns tar med alla tillstånd med positiv sannolikhet.

    bash build check && ./check 1e-10 spruce.gp one.gp large.gp
    bash test.sh pure.gp free.gp tree.gp spruce.gp one.gp large.gp
    ./rtl pure.gp > pure.sv
    yosys -p 'read_verilog -sv pure.sv; synth -top scorer -noabc; stat'

Andra kommandot kräver Verilator och Yosys. För full omträning från de sex tidigare näten och nollprogrammet, kör bash reproduce.sh. Räkna med flera GB utrymme för mellanresultat. Träningen skriver över modellfiler. Flyttalsreduktioner vid urval kan variera mellan processorer. Referensfilerna finns därför med i sin helhet.
