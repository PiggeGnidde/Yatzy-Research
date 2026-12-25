# Tre parallella spår för Yatzy-ASIC

[Hela kretsar](results.csv) · [Isolerade viktexperiment](weights.csv) · [Utgångsmodell](../serial/README.md)

Nordisk Yatzy, inga omstarter, Bellman 248,439989378. Gränsen för godkänt är 247,439989378. Kostnaden i GE är NAND2 + INV + 9 × DFF. Samma kretsgräns som i serial, med råa tärningar, öppna rader, övre summa och återstående omkast som stabila insignaler. Inklusive indatakodning, viktlogik, nät och beslutsurval. Externt protokollminne, klockträd och fysisk implementation ingår inte.

## Sökning

* genes.py muterar borttagning och avrundning av befintliga signaler, med fasta nätvikter. 177 utvärderingar inklusive återtest på växande stickprov. Urvalet använder Bellmanförlust och en enkel kostnadsbonus. De slutliga areorna kommer från syntes. Fullt fri konstruktion från råbitar återstår. genes.log visar generation, spel, poäng, standardfel, två hexmasker och bonusunderlag. round rundar signal 4, 44 och 48 till multipler av 256. omit tar bort signal 58. joint kombinerar omit och share5.
* sub.log jämför 24 ersättningar för signal 58 på 900 spel vardera. Vid omkast används (a × x41 + b × x61) >> 2 före ordinarie kvantisering. x41 är 128 gånger summan av sparade tärningar med öppen sifferrad. sub20 och sub21 har a=2 och b=0 respektive 1, båda med share5. Koefficienterna valdes genom en separat rutnätssökning.
* feedback.py återskapar viktkoden från föregående fyrabitarskod med rotation och XOR mot ett lagrat restord. Det kostar fortfarande minne. fb0–3 anger rotationen. Varje kod hålls sju cykler. checkfeedback.py kontrollerar alla 31 416 kodsteg per alternativ. regen använder fb0 och jointAll lägger till fb0 i joint. fr-varianterna prövar alternativa ROM-värden på två oanvända ingångar vid borttagning av signal 58. De är separata blockförsök.
* share1 återanvänder nätets adderare vid slutpoängen. share2 delar ett register, share4 delar ackumulator och adderare med kodaren. share3 och share5 kombinerar respektive lösning med share1. Antalet klocksteg per alternativ är oförändrat.

## Reproduktion och gränser

Kopiera innehållet i denna katalog över en arbetskopia av ../serial. Kör `bash repeat.sh` där med samma verktyg som för serial. Skriptet bygger Bellmantabellen och kör även de dyrare poängberäkningarna. Kommandot `python count.py` skriver modell, GE, DFF, NAND2 och INV.

EV-intervallen kommer från sannolikhetspropagering i C++ med 1e-9 som gräns per tillstånd och högst 400 gånger utelämnad massa i tillägg. Flyttalsavrundning tillkommer. Identiska strategier delar intervall från short.ev, cut58.ev, round.ev, sub2*.ev eller four*.ev. ABC jämför före och efter grindmappning med odrivna BLIF-nät satta till noll. rtl_cases anger stickprov på hela beslut i Verilator mot C++. Noll betyder att varianten saknar separat beslutstest. Simuleringarna i sökningen återanvänder frön och avgör inte om poängkravet är uppfyllt.

## Gränsfall

För sub21 ligger även övre poänggränsen 247,438707 under målet. four0 och four1 är kompletterande försök där motsvarande sub20 och sub21 har fått en fjärde korrektion från v8 och en extra bit för att räkna aktiva tabeller. Korrigeringarna är fasta. Fullständiga grindkostnader inkluderar dessa ändringar.

I den första återkopplade prototypen uppdaterades historiken för varje bit. RTL-kontrollen upptäckte avvikelsen. Här uppdateras den vid bitposition sex, och alla redovisade viktkostnader avser den rättade konstruktionen.

## Paretofront i denna körning

| Modell | GE | Förlust mot Bellman |
|---|---:|---:|
| sub20 | 15 152 | 1,0126–1,0139 |
| sub21 | 15 275 | 1,0012–1,0026 |
| [four1](four1/chip.sv) | **15 350** | **0,9885–0,9898** |
| share5 | 15 512 | 0,9698–0,9712 |

Intervallen är avrundade utåt. four1 är minst av de undersökta konstruktionerna inom en poäng. Den sparar 337 GE mot plus1. Målet under 10 000 kräver ytterligare 5 351 GE.
