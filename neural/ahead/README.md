# Ett steg framåt i Yatzy

Nordisk Yatzy, tomt protokoll, inga omstarter. Bellman ger 248,439989378. Modellen c11 ger 245,13257–245,13261 och kostar 9 903 NAND2-ekvivalenter (GE). Förlusten är 3,3074 poäng. Kravet inom en poäng återstår.

[Poäng](policies.csv) · [Grindar](area.csv) · [Cykler](timing.csv) · [Förlust per omgång](rounds.csv) · [RTL c11](dc11/chip.sv) · [RTL med cache](dfast/chip.sv)

## Avvägningen

| Konstruktion | GE | Medelpoäng | Cykler efter andra kastet med alla rader öppna |
|---|---:|---:|---:|
| [Föregående ja4](../duo/README.md) | 9 794 | 244,271 | 4 006 876 |
| c10 | 9 827 | 245,097 | 7 957 696 273 |
| c11 | 9 903 | 245,133 | 7 957 696 353 |
| fast | 19 266 | 245,133 | 2 178 678 |

Efter första kastet värderar nätet både omkast och protokollrader direkt. Efter andra kastet räknar kretsen ut vad varje mask ger i genomsnitt efter ett sista kast. Den använder högsta värdet över de öppna raderna för varje utfall. Efter tredje kastet väljer den bästa raden enligt samma värdering. Nätet uppskattar resten av partiet. Alla poäng avser samma regler.

Vid fem tärningar blir det 31 masker och totalt 7⁵ − 1 = 16 806 ordnade utfall över maskerna. En behållen position har ett alternativ och en omkastad sex. Koden väljer lägsta multisetindex vid lika värden, sedan lägsta protokollrad. Vid identiska tärningar är flera positionsmasker likvärdiga.

Startpunkten är det gemensamma nätet jbase. Elva döda neuroner i första lagret och nio utan utgångsvikt i andra lagret kunde tas bort. Kvar är 53 och 7. Ett nätanrop tar 31 563 beräkningscykler. c11 klipper poängen till intervallet −64 till strax under 64 och kvantiserar med steg 1/16. Den använder ett heltalsmedelvärde avrundat nedåt. Den kodade utgången winner tolkas som winner/16 − 64. choice 0–30 är en mask av sparade tärningar, 32–46 är protokollrader.

I fast lagras nätets delvärde före tillägg av omedelbar poäng. Det beror på rad och för de sex sifferraderna även antal, alltså högst 6 × 6 + 9 = 45 poster. Varje post är tolv bitar med separat giltighetsbit. Minnet töms logiskt vid start. timing.csv ger beräknade cykler utan startpulsen, maximal cachekostnad vid givet antal öppna rader. 10 MHz är ett räkneexempel. Ingen fysisk tidsanalys har gjorts.

## Sökdjup i mjukvara

I policies.csv avser stages 1 sökning efter andra kastet, 3 efter både första och andra. full är en fullständig uträkning inom omgången med nätvärdering vid poängsättning. second söker bara efter andra kastet. limitN räknar på omkast av högst N tärningar och använder direkta nätvärden för övriga, vilket ger ett kalibreringsproblem. topN väljer nätets N högst rankade unika omkast, räknar om dem och jämför med direkt poängsättning. Ingen grindkostnad tillskrivs dessa mjukvarutest. shortlist.log visar en separat simulering med K, antal spel, poäng, standardfel, genomsnittligt antal undersökta ordnade utfall och tre förlustbidrag.

Beräkningen propagerar sannolikhet genom spelet, kombinerar identiska utfall och lägger till högst 400 gånger utesluten sannolikhetsmassa i övre änden. Flyttalsavrundning tillkommer. rounds.log använder gränsen 1e-10 för c11. Efter varje omgång används optimalt spel för återstoden. Differenserna ger förlust per omgång och summeras till gapet mot Bellman.

## Vad sätter taket?

ceiling.cpp gör baklänges dynamisk programmering över samtliga protokollmasker och bonusunderskott. Om kretsens val av rad är låst men omkast och stopp är optimala blir snittet 246,9871. Om bara radvalet efter tredje kastet är låst blir taket 247,0302. Motsvarande tak med ja4 i ordinarie precision är 247,0639 och 247,1000. Begränsningen gäller de fasta beslutsreglerna. Det är ingen undre gräns för alla små kretsar.

family.cpp och subset.cpp låter en perfekt spelare välja mellan kretsens radförslag och alla öppna rader i en viss grupp. Med de sex övre raderna som extra alternativ blir taket 247,8780. Med de nio nedre blir det 247,5357. [Delgrupper](ceilings.csv) är också orakelförsök.

## Reproduktion och kontroll

Linux, g++ med OpenMP, Python 3, pyosys 0.72 med ABC, Verilator 5.54. Sätt VERILATOR=verilator vid behov. Kör i en arbetskopia. För c11 räcker följande.

```bash
python narrow.py
bash build qexact
OMP_NUM_THREADS=6 WIDTH=11 ./qexact 1e-10 1 5 jbase
bash map.sh c11 11 c
bash test.sh c11 11
```

Hela serien körs med bash repeat.sh. Verilatorproven av den långsamma varianten kan ta flera minuter per beslut. Värderingen av alla spel sker i C++. Grindkostnaden gäller komplett beslutslogik från fem tärningar, öppenmask, övre summa och antal omkast till åtgärd. Externa protokollregister, klockträd och fysisk layout ingår inte. NAND2 och inverterare kostar 1 GE vardera och D-vippor 9. ABC jämför före och efter grindmappning med odrivna BLIF-nät satta till noll. RTL-stickprov mot C++ är inte en fullständig ekvivalensgaranti.

I area.csv är de numrerade varianterna de första registerlösningarna, l återanvänder masken, r ändrar ordningen vid lika poäng och c tar även bort overksamma neuroner med bibehållen rangordning. Endast c10, c11 och fast har separat strategivärdering i denna serie. fast använder c11:s strategi.

c11 klarade 16 direktbeslut samt två fulla sökningar på samma tärningshand med fyror respektive Yatzy som enda öppna rad. Varje sökning tog 530 985 565 cykler. fast klarade 24 blandade beslut. ABC-kontrollen gäller grindmappning, inte likhet mellan varianterna. Av 15 testade par i övre delen var ettor och tvåor mest värdefulla i orakelförsöket. Taket 247,439933268 missar gränsen med 0,00005611 poäng. Med även treorna blev det 247,582294134.
