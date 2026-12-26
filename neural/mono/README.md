# En fysisk neuron med återkoppling

En tidsdelad beräkningsenhet uppdaterar H virtuella aktiveringar under T varv för varje kandidatdrag. Bäst i sökningen blev child1 med 8 787 NAND2-ekvivalenter och 21,33 poängs skattad förlust. Målet på en poäng kvarstår.

| Modell | H | T | GE | Förlust ± standardfel på 6 000 nya partier |
|---|---:|---:|---:|---:|
| plain | 8 | 1 | 5746 | 62,71 ± 0,21 |
| e2 | 8 | 3 | 5855 | 47,22 ± 0,24 |
| full | 8 | 4 | 5925 | 47,22 ± 0,22 |
| nop | 16 | 1 | 8335 | 49,44 ± 0,21 |
| r16 | 16 | 3 | 8834 | 21,54 ± 0,17 |
| child1 | 16 | 3 | 8787 | 21,33 ± 0,16 |

Skillnaden mellan r16 och child1 är liten i förhållande till mätosäkerheten. Vinnaren valdes på screeningdata. Med låsta child1-vikter ger ett, två och fyra varv 159,10, 101,36 respektive 72,63 poängs förlust. nop är jämförelsen med separat träning för ett varv. På 200 andra partier gav e2 med 3 respektive 1 000 varv 48,27 respektive 134,23 poängs förlust. Detta testar extrapolering av trevarvsvikter. Ingen modell tränades för 1 000 varv.

## Vad ingår?

Håll indata stabila från start till done. Fem tresiffriga binära tärningsvärden 1–6, 15 öppna rader som bitmask, övre summa och antal återstående omkast. Utdata 0–30 är sparmask med bit 0 för lägsta tärningsfältet. 32–46 skriver rad 0–14. Lika värde avgörs till lägsta kod.

Regellogiken räknar poäng, bildar bonusunderskott och väljer giltig vinnare. Neuronen läser protokollbitar, dragtyp, rad och ett viktuppslag per vald tärning med delade vikter för samma valör. Vid skrivning används alla tärningar. Detta ger implicit ett histogram. Ingen inlärd indatakodare. En handbyggd regelmotor och kodning ingår alltså. Bellmantabellen används bara vid träning och mätning.

Varje drag startar från noll. För en ingångssumma b i kvantiserade enheter och föregående tillstånd h beräknas clip(floor((32b + hW + 16)/32),0,255) komponentvis. Linjär utgång plus 128 gånger omedelbar radpoäng. Dubbla register för gammalt och nytt tillstånd ingår i syntesen. child1 har 128 bitars återkopplat tillstånd och totalt 325 vippor.

Maximalt 46 kandidater, 15 efter sista kastet. Cykler efter start per kandidat är H × T × (8H + 45) + 8H. child1 tar högst 387 872 cykler, long 40 114 944. Frekvensen 100 MHz är ett antagande. Ingen fysisk timinganalys. GE = NAND + NOT + 9 × DFF inklusive viktlogik, indata, styrning, poäng och urval. Ingen extern spelhistorik, I/O-pads eller klockträd. ABC jämför före och efter grindmappning vid registergränserna. Se summary för varningar om odrivna nät. Verilator jämför drag, värde och cykler med C++ på stickprov, se test.log.

## Sökning och mätning

5 200 Bellmanpartier ger träningspar. Fem generationer med 33 arkitekturer, 1 100 steg vardera och proxykostnad för bredd och antal länkar. Tre eliter och jämförelser tränas 18 000 steg med kvantisering. Återkopplingsmasken utvecklas på komponentnivå. Första urvalet efter syntes minimerar förlust + 0,002 × GE under 10 000 GE. Detta är en vald avvägning. Fem mutationer av r16 tränas om och mäts.

screen, loops, wide.ev och child.ev använder 2 400 partier per modell. final.ev och more.ev använder samma nya fröserie. long.ev är ett separat stresstest. Kolumnerna är modell, antal, medelförlust, standardfel, faktiskt poängsnitt och bidrag till förlusten från kast 1–3. Förlust är summan av optimalt Q minus valt Q på modellens egna banor. I väntevärde är detta 248,439989378 minus spelstyrkan. area.txt listar modell, GE, DFF, NAND, NOT.

## Reproduktion

Kör bash run.sh i denna katalog på Linux med g++ och OpenMP, Python 3, NumPy, pyosys 0.72 och verilator-cli. Kör bash run.sh train för omträning som skriver över vikter och loggar. Träning kan variera med plattformen. Filen mono.sv är en mall. Färdig RTL för vinnaren finns i dchild1/chip.sv.
