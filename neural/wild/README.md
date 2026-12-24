# En Yatzyspelare byggd av sanningstabeller

En spelare utan neuralt nät nådde ungefär 230,11 poäng. Den använder 234 evolutionärt framtagna bitfunktioner direkt på de kodade speltillstånden och lägger till ordinarie radpoäng. Hybriden som bäst uppfyllde båda målen nådde **247,4855 med 19 868 NAND2-ekvivalenter**. Bellman får 248,439989378. Gränsen var 247,439989378 i förväntat resultat från tomt protokoll, utan omstart.

## Jämförelse

| Krets | Lagrade neuronvärden | Extra tabeller | NAND2-ekvivalenter | Förväntad poäng¹ |
|---|---|---:|---:|---:|
| [bare2](bare2/chip.sv) | Inget nät | 234 | 17 091 | 230,1053–230,1093 |
| [run0](run0/chip.sv) | 12 bitar | 0 | 19 081 | 247,4441–247,4442 |
| [small](small/chip.sv) | 12 bitar | 6 | 19 713 | 247,4830–247,4832 |
| [run8](run8/chip.sv) | 12 bitar | 8 | 19 868 | 247,4855–247,4856 |
| run12 | 12 bitar | 12 | 20 158 | 247,4813–247,4815 |
| [odd](odd/chip.sv) | 11 bitar | 24 | 20 604 | 247,4539–247,4540 |

¹ Intervallen avrundas utåt. [Råvärden](logs/ev.txt) anger modell, avklippningsgräns, antal behandlade tillstånd, undre och övre EV, borttagen sannolikhetsmassa och kontrollsumma. blank och blank4 är motsvarande nät utan bitfunktioner vid fem respektive fyra bråkbitar. [Utvärderingen](check.cpp) för sannolikhetsmassa framåt längs modellens beslut och tillåter högst 400 återstående poäng på varje borttagen gren. Intervallen täcker avklippningen, med sedvanlig avrundning i double. Detta är värden för C++-modellerna. RTL kontrolleras separat.

Det går att skilja två effekter. Nätet med tolv bitar klarar båda gränserna redan utan de nya tabellerna. De åtta tabellerna förbättrar medelpoängen med cirka 0,0414 för 787 extra grindekvivalenter. Vid elva bitar lyfter 24 tabeller resultatet från 247,3894 till 247,4540 och gör att modellen klarar poängkravet, men kretsen blir större.

## Kastet 65331 i tomt protokoll

![Funktion 9 i modellen odd](65331.svg)

I första kastet värderar elvabitarsnätet sexan till 7 528 steg och treparet till 7 500. Stegen är 1/1024 i modellens interna rangordning. Tre tabeller ger olika svar för dessa alternativ.

| Funktion | Adress för 6 | Adress för 33 | Ändring för 6 | Ändring för 33 |
|---|---:|---:|---:|---:|
| 3 | 31 | 27 | +64 | 0 |
| 6 | 59 | 42 | −64 | 0 |
| 9 | 61 | 29 | 0 | +64 |

De andra funktionerna bidrar lika för båda. Efter korrigeringen står det 7 848 mot 7 884. Bellman föredrar också treparet och ger det 0,11525 poäng högre värde vid optimalt fortsatt spel. I andra kastet med samma hand väljer hybriden 65 trots att Bellman föredrar 33. Se [samtliga ändrade val vid tomt protokoll](logs/odd.open). Filen anger kast, omkast kvar, gammalt val, nytt val, Bellmans val, ändring enligt Bellman, båda rangvärdena före och efter samt individuella bidrag till skillnaden. De 17 ändrade valen bland 252 × 3 testfall förbättras alla enligt Bellman. Testfallen är besläktade och utgör inget oberoende statistiskt bevis. [small](logs/small.open) har också exempel på försämringar.

## Hur bitfunktionerna uppstod

Varje alternativ beskrivs av [48 bitar](FORMAT.md) med protokollinformation, antal tärningar av respektive valör i förslaget och en kod för handlingen. Varje kandidat i evolutionssökningen har nio tvåingångsgrindar. Både operatorer och kopplingar kan ändras. De sista sex utgångarna ger adressen till en tabell med 64 bitar. Sökrutinen väljer tabellinnehåll och ett tecknat poängbidrag i tvåpotenser. Oanvänd logik kan försvinna vid syntes.

[learn.cpp](learn.cpp) använder 48 individer, åtta föräldrar och tolv urvalsomgångar per tillagd tabell. Individerna korsas och muteras. Varje stickprov omfattar 8 192 par av alternativa beslut. Föräldrar jämförs även på hela träningsmängden. Målet under träning är minskat fel i värdeskillnader mot Bellman. Modellstorlek och spelstyrka jämförs efteråt. Två frön, 77 och 209, användes per talformat. [v8](v8) är de första åtta tabellerna från frö 209. [odd](q4-77-24) använder 24 från frö 77.

Den fristående spelaren börjar med ordinarie radpoäng. [Första passet](pure.cpp) gav 152 tabeller. Därefter valdes nya par med den egna spelarens misstag och [ytterligare 82 tabeller](expand.sh) tillkom. Ingen handskriven bonusprognos, stegregel eller neural värdering krävs i den rena bitspelarens beslut. Reglerna för radpoäng, kodningen av tillståndet, lagliga alternativ och hur lika värden avgörs är givna. Bellman är lärare under träning. En del gemensam, oanvänd kod i bare2 försvinner vid syntes.

## Hårdvaran och kontrollförsöken

Hybriderna behåller det tränade b6-nätet och de tidigare konstruerade signalerna. Vi prövade att radera två av bonussignalerna, 58 och 63. [Simuleringen](logs/cutlog) gav cirka 247,12 efter borttagning och 247,32 efter 24 nya tabeller. Den varianten förkastades.

I den nya kretsen delar bonusberäkningarna på en normaliseringsenhet med grövre skalfaktorer. Nätet räknar om första lagret för varje neuron i andra lagret och sparar därmed register. [lean.py](lean.py) utnyttjar att många olika kurvor för aktiveringen ger samma avrundade utvärde. Kretsen behöver som mest 1 445 918 cykler per beslut, jämfört med 91 310 i föregående konstruktion. Det finns ingen uppmätt klockfrekvens, effekt eller fysisk area.

[Slutrapporten](run8/report.txt) för run8 ger 12 008 NAND2, 5 169 inverterare och 299 D-vippor. Vi räknar en NAND2 per inverterare och nio per vippa. Hela beslutsvägen från osorterade tärningar till beslut ingår. Protokollhållning mellan anrop, slumptalsgenerator, I/O-celler, klockträd och fysisk layout ligger utanför.

Vi jämförde [fem mappningsrecept](maps.py) på small. ABC med strash, dc2, dch -f och map -a gav lägst kostnad. Förra kretsen kostade ursprungligen 34 969 och ger [28 972 med det nya receptet](logs/reference_map4.txt). Jämförelsen med samma recept ger därmed 31,4 procent lägre kostnad för run8. Ingen global optimalitet är visad.

[Verilator](verify.cpp) jämför både vinnande handling och internt värde med C++. För run8 finns [28 grundfall](run8/test.log), [56 ytterligare fall](run8/extra.log) och [tre kastlägen för 65331](run8/special.log). Dessutom har small testats på 6,4 miljoner indatavärden och bare2 på 1 024 beslut. [ABC-kontrollen](cec.py) jämför de kombinatoriska näten före och efter mappningen med register som gränspunkter. ABC rapporterar ekvivalens med odrivna BLIF-signaler satta till noll, se varningarna i rapporterna. Detta är ingen fullständig ekvivalenskontroll mellan C++ och RTL.

## Reproduktion

Använd en arbetskopia på Linux med g++, OpenMP, Python 3.12, pyosys 0.72 med ABC och Verilator 5.054. Starta med bash reproduce.sh för levererade modeller. Lägg till argumentet train för omträning, vilket kräver flera GB temporärt utrymme. Kör bash build show och sedan ./show 4 q4-77-24 för jämförelsen av öppningskast. De komprimerade final.v.gz-filerna innehåller mappade nätlistor med Yosys interna cellnamn.
