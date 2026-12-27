# Clock600 – Prune med partibudget och kompakt Four1

Nordisk Yatzy, 15 omgångar från tomt protokoll, inga omstarter. Bellman ger 248,439989378. Brons kräver under 2 poängs medelförlust och strikt under 10 000 NAND2-ekvivalenter. Två tidsklasser med antagna 100 MHz. I den ena får ett beslut ta högst 10 sekunder. Den andra tillåter 600 sekunder för hela partiet.

| Motor | GE | Förlust | Max beslut i s | Övre gräns per parti i s |
|---|---:|---:|---:|---:|
| [Prune R221](dr221/chip.sv) | 9833 | 2,4544–2,4553 | 0,014548 | 0,66 |
| [Prune R261](dr261/chip.sv) | 9931 | 2,4504–2,4513 | 0,014550 | 0,66 |
| [F2](df2/chip.sv) | 9985 | 1,92268–1,92272 | 69,066 | 566,500 |
| [Four1 bit](dbit/chip.sv) | 14316 | ca 0,989 | 2,125 | 59,577 |

F2 tar brons i partibudgetklassen. Ingen av de testade kretsarna tar brons med tiosekundersgränsen. Syntesmodellen är NAND + NOT + 9 × DFF för hela motorn inklusive indatakodning, inbyggda vikter, val och klockstyrning. Tärningar, protokoll, övre summa och antal omkast hålls stabila utifrån. Ingen extern tabell under spel. Klockträd, pads, fysisk timing och spelarens hantering av tärningar ingår inte.

## F2

[Grindar](df2/summary) · [Helspel](exact.ev) · [Oberoende stickprov](m015fff.fresh) · [Tidsberäkning](bounds.py)

Prune väljer efter första kastet och skriver efter sista kastet. Efter andra kastet simulerar den alla ordnade utfall för varje prövad sparmask, värderar varje utfall med bästa öppna rad enligt Prune och dividerar nedåt i heltal. Att bokföra direkt är också tillåtet. Tolv korrigeringar för första kastet och tre för övre delen återstår, mask m015fff. Samtliga 26 särskilda korrigeringar för andra kastet försvinner.

Klockan är en konservativ budget i sökarbete. En tvåbitarsräknare startar på 2 vid reset och skiftas till 1 och 0 vid de två första besluten efter andra kastet. Då utelämnas bara omkast av alla fem. Sedan tillåts även det alternativet resten av partiet. Bokföring redan efter första kastet förbrukar inget steg. Reset en gång per parti, start en gång per beslut. Det är ingen fritt disponibel sekundräknare.

Antalet inre utfall per sådant beslut är först 9030 och sedan 16806. De extra 7776 utfallen kostar mest tid med många öppna rader. Med h öppna rader tar ett utfall 31610h + 2(15−h) cykler. Worst case nås genom att alltid använda tre kast. Att hoppa över ett andra kast kan endast förskjuta de dyrare sökningarna till senare, billigare omgångar. [Gränserna](bounds.log) inkluderar även styrning och division. 56 649 961 589 cykler är 94,42 % av budgeten. Tidig tilldelning i den större varianten budget gav ca 1,979 poängs förlust och 573,69 sekunder i snitt. Med samma nät och sen tilldelning gav late.cpp cirka 1,892 och 549,57 sekunder. Dessa två varianter har kvar full rangordning vid lika värden.

F2 väljer första mask vid positivt lika värde, sista vid enbart noll. Vid lika värden på noll för alla alternativ ska den sista öppna raden vinna. [exact.cpp](exact.cpp) antar slumpmässig ordning på tärningarna inför varje beslut, även för sparade tärningar. Alla distinkta permutationer används vid oavgjorda maskval. Sannolikhet propageras över omgångar med protokollmask, återstående bonuskrav och klockläge. Vid cutoff 1e-10 värderas borttappad massa till 0 respektive 400. Intervallet gäller numerisk trunkering. Kolumner i exact.ev är startläge, cutoff, EV nedre och övre, borttappad massa, antal andrabeslut och fulla sökningar i medel samt medeltid per parti i sekunder. Monte Carlo summerar lokal Bellmanförlust för egna beslut. 65000 nya partier gav 1,91327 ± 0,00902 standardfel. Sorterade tärningar gav 1,902 och 1,930 på 22000 partier per riktning. Dessa stickprov är känslighetstester.

## Verifiering

[Oförändrad F2](df2/test.log) kontrollerades i Verilator på 20 beslut efter första och tredje kastet. [Accelererat test](dsim/test.log) omfattar ytterligare en serie med 20 beslut, varav sju efter andra kastet. instrument.py ger testportar för att ersätta alla utom vart 2048:e inre radsvep med C++-värdet. Då räknas överhoppade cykler analytiskt. Kontrollerna jämför val, värde, cykler och räknare. Ingen fullständig cykel-för-cykel-verifiering av F2:s andrakast eller formellt bevis av hela spelmodellen. ABC kontrollerar före och efter grindmappning vid registergränser, med varningar för odrivna nät.

R221 och R261 aktiverar 22 respektive 26 förstakastregler. Se r22.ev och r26.ev kolumn 7–8 för EV, inga tidskolumner gäller för dessa sökfiler. Cykeltalen för RTL är (31616 + antal förstakastregler − 12) per öppet alternativ och två per stängd rad. Testloggarna innehåller sex respektive nio beslut. Four1 förenklar två uttryck i alu1tiny och optimerar över modulgränser. proof.py kontrollerar ändrade bitval och trösklar, fix.py normaliserar interna namn för ABC. Fyra sparade fall matchar tidigare RTL. Poängintervallet 0,9885–0,9898 är ärvt från [Four1](../trio), ingen ny helspelsberäkning för Four1.

## Reproduktion

Kör bash rerun.sh här med Linux, g++, OpenMP, NumPy, pyosys 0.72 och verilator-cli 5.54. Använd sparade RTL-filer. Generatorkedjan för F2 är generate.py, clock.py, small.py, cut.py, slim.py, lean.py, boost.py m015fff, extra.py och finish.py. För extra.py genereras även m001fff och m000fff med boost.py. area.txt listar variant, GE, DFF, NAND, NOT. Övriga modeller och loggar är sökdiagnostik, inklusive modeller utanför tidskraven. LUT-försöket exkluderas från grindjämförelsen.
