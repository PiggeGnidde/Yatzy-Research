# Tio klocksteg från fem tärningar till beslut

Nordisk Yatzy från tomt protokoll, utan omstarter. Modell 773 ger **241,33147 poäng vid 9 246 NAND2-ekvivalenter**. Bellman får 248,439989378. Gränsen 247,439989378 missas med 6,109 poäng.

| Modell | NAND2-ekv. | Medelpoäng |
|---|---:|---:|
| [Föregående p128](../loop/README.md) | 9 963 | 234,975 |
| 4200, direkt imitation | 8 788 | 237,206–237,214 |
| 713, ändrade löv | 8 787 | 240,942 |
| 783, ändrade löv | 9 063 | 241,149 |
| [773](d773/summary), ändrade löv | 9 246 | 241,331–241,332 |

## Arkitektur

Jag valde en sekventiell uppdelning av beslutet. Klocksteg 1–6 kör samma inlärda booleska funktion en gång per valör i fallande ordning. Den väljer ingen, en eller alla tärningar av aktuell valör. Vid enstaka sparad tärning används första förekomsten i indata. Den ser vilka högre valörer som redan sparats. Klocksteg 7–10 bestämmer radnumret från högsta biten och nedåt. Tidigare valda bitar återkopplas och en gren utan lediga rader spärras. Finns omkast och masken är skild från 31 väljs masken. Annars skrivs en rad. Alla beslut tar tio steg efter start.

Den lösningen begränsar sökrymden. Den kan exempelvis inte behålla exakt två ur en triss. Indata är fem osorterade tärningar, öppenhetsmask, övre summa och antal omkast. Kretsen bildar valörantal, aktuell valörs antal och ledighet samt avståndet till 63. Inga signaler för kåk, stege, par eller värdet av en rad behövs. Modellen får inte se Bellmantabellerna vid användning. Träden kompileras till grindar. Det finns ingen extern ROM med vikter.

Utgång 0–30 är en positionsmask för sparade tärningar. Utgång 32–46 skriver rad 0–14 i ordning ettor till sexor, par, två par, tre- och fyrtal, liten och stor stege, kåk, chans, Yatzy. Indata hålls stabila till done. De 20 vipporna lagrar tolv sparbitar, fyra radbitar och fyra fasbitar.

## Träning och urval

24 000 Bellmanspel gav exempel till CART. Därefter kördes tre omgångar med 26 000 egna spel vardera för modell 773. Vid varje besökt löv testades andra svar, inklusive följden för senare delbeslut. Vi behöll ändringar som gav positiv sammanlagd förbättring av Bellmanvärdet efter ett avdrag på 0,65 gånger roten ur summan av kvadrerade förbättringar. Det är en heuristik. 1 245, 464 och 320 löv bytte svar i respektive omgång. Flera ändringar görs samtidigt och kan påverka varandra. Vi jämförde olika trädstorlekar och avdrag. Detta är riktade mutationer i en förvald arkitektur. Fullt fri evolution av registerkopplingar återstår.

Tre försök med en prioritetsordning över rader gav ca 229–232 poäng (results/screen.log). En separat omviktning av föregående fyrastegsmodell i results/loop gav ca 235 poäng. De två där syntetiserade större varianterna överskred budgeten. Kör refit.cpp i en tränad kopia av ../loop/stats med de 55, 60, 65 eller 71 första raderna av a38.full, tröskel 64 eller 128 samt för m-varianterna samma tal som tredje argument.

## Verifiering

[Poäng per omgång](results/turns) anger omgång, behandlad sannolikhetsmassa och förväntad förlust i omgången. Förlusten är Bellmanvärdet före omgången minus vunnen poäng inklusive bonus och Bellmanvärdet efter. Summan över omgångar ger totalförlusten upp till avklippning. De fem första kostar 0,515 och omgång 10–14 kostar 4,144. På [första kastet](results/opening.tsv) skiljer sig bara 55111 och 66555 från Bellmans val bland 252 oordnade händer. Dessa två har tillsammans sannolikhet 20/7776. De ingick i träningsfördelningen.

Vi propagerar sannolikhet över samtliga utfall. Sista raden i turns och rader i .ev anger modell, avklippningströskel, antal tillstånd, undre och övre skattning, avklippt massa och total massa. Återstående poäng begränsas av 400 gånger avklippt massa, med sedvanlig flyttalsavrundning. För 773 blir intervallet [241,33146509, 241,33150053]. Simuleringsloggar från eval.cpp anger modell, återkopplingsläge, antal spel, poäng via Bellmanförlust, standardfel, faktiskt poängsnitt och förlust per kast. Vid bortkoppling i befintlig 773 ger bara radåterkoppling 217,31 (läge 2), bara sparåterkoppling 161,84 (3), ingen av dem 149,14 (0). Legalitetskontrollen finns kvar. Detta mäter känslighet, inte vinsten mot omtränade modeller.

Yosys 0.72 och ABC ger 6 387 NAND2, 2 679 inverterare och 20 D-vippor à 9. Kodning, styrning, spärrar och beslutsutgång ingår. Protokollminne, tärningsgenerator, I/O-celler och klockträd är externa. Längsta strukturella vägen är 59 grindnivåer enligt depth.py. Ingen fysisk tidsanalys eller effektmätning har utförts. ABC CEC rapporterar ekvivalens före och efter mappning med varningar för odrivna BLIF-signaler bundna till noll. Verilator jämförde 30 000 fall med C++, inklusive alla 252 händer på tomt protokoll vid tre kastlägen. Jämförelsen gäller vald rad eller sparade valörer, med lika tärningar utbytbara.

## Reproduktion

Arbeta i en kopia på Linux med g++ och OpenMP, Python 3, pyosys 0.72 med ABC och Verilator 5.054. Sätt VERILATOR=verilator om den körbara filen heter så. Omträning använder NumPy och scikit-learn 1.8.0. Levererade modellfiler räcker för kontroll. Datorns flyttalsordning kan påverka de sista siffrorna.

    bash reproduce.sh
    python depth.py d773/final.v

Med argumentet train bygger reproduce.sh även om lärdata och tränar vinnaren. Efter det kan bash search.sh återskapa sökvarianterna. De komprimerade filerna i d773 innehåller SystemVerilog och mappad Verilog med Yosys interna cellnamn.
