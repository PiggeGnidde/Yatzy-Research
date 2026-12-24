# Fyra klocksteg för att välja ett Yatzydrag

Bellman ger 248,439989378 i nordisk Yatzy från tomt protokoll utan omstarter. Målet var minst 247,439989378 och strikt under 10 000 NAND2-ekvivalenter för samma spelare. Ingen av de testade kretsarna uppfyllde båda villkoren.

| Spelare | NAND2-ekv. | Förväntad poäng, intervall avrundat utåt |
|---|---:|---:|
| 50 par på grundkodning, hybrid/base.50 utan nät | 8 282 | 201,1224–201,1813 |
| 55 par, stats/p384 | 8 870 | 233,6479–233,6481 |
| 55 par, stats/p256 | 9 406 | 234,2052–234,2054 |
| 55 par, [stats/p128](stats/p128/chip.sv) | 9 963 | 234,9745–234,9747 |
| Nät + 3 par, [hybrid/h3](hybrid/h3/chip.sv) | 19 573 | 247,4525–247,4527 |
| Nät + 9 par, hybrid/h5 | 20 298 | 247,4607–247,4609 |

Det här är observerade lösningar. Sökningen bevisar ingen undre gräns. De tre p-varianterna har samma registerpar före optimering och olika trösklar för att sätta läsvikter till noll. Syntes används för sluturval och kontroll av kostnad. Den inre evolutionen optimerar fel på par av drag med begränsat antal register och kvantiserade vikter. Varje mutation syntetiseras alltså inte.

## Vad kretsen gör

Fem osorterade tärningar (3 bitar vardera, värden 1–6), öppna rader (15 bitar), övre summa (7 bitar) och antal omkast kvar (0–2) hålls stabila externt. Styrenheten provar 31 sparmasker om omkast är tillåtna, sedan de lediga raderna. Maskerna 0–30 väljer vilka positioner som sparas. Utgång 32–46 skriver rad 0–14. Kretsen väljer högsta värdet med deterministisk ordning vid lika värden. p128 kräver upp till 322 klockcykler efter start, sju per giltigt alternativ och två per stängd rad. Tillståndet i paren nollställs för varje alternativ. Det finns inget minne mellan spelbeslut.

Varje rad i en .loop-fil beskriver ett par. De första sex talen väljer tre signaler till vardera biten. Nästa två är 16-bitars sanningstabeller. De sista två är signerade vikter i enheter om 1/1024 poäng. Vid varje steg läser båda föregående tillstånd samtidigt.

    A' = LUT_A[x0 + 2*x1 + 4*x2 + 8*B]
    B' = LUT_B[x3 + 2*x4 + 4*x5 + 8*A]

Signalerna kan också komma från tidigare pars föregående tillstånd. Efter steg fyra summeras viktade bitar, eventuell radpoäng och modellens fasta bidrag. Grundkodningen har 48 signaler för öppna rader, bonusunderskott, antal sparade av varje valör, kastläge för sparbeslut, rad och antal träffar på övre rad. base.50 använder enbart detta och spelreglernas poäng. stats lägger till 16 handgjorda bitar om bl.a. vanligaste valör, multiplicitet och bonusmöjlighet samt en fast radkostnad och en enkel bonusmodell i [raw.h](stats/raw.h). h3 och h5 använder den tidigare neurala spelaren med ett lärt tillägg. Bellman är lärare och jämförelse, ingen uppslagstabell på chipet.

## Reagerar maskinen på återkopplingen?

På första kastet 65331 väljer p128 vid steg 1–5 att spara 331, spara 651, kasta om allt, spara 33 respektive spara 63. Bellman sparar 33. Vid fast avläsning efter 3, 4 och 5 steg över hela spel blir medelpoängen cirka 114,65, 234,975 och 144,72. Data för 1–12 finns i stats/tick*.ev med steg 4 i final.ev. Övriga steg är mjukvaruexperiment. Vi tränade uttryckligen på steg 4. Utfallet visar tidskänslighet, inget krav på att maskinen ska konvergera.

Att låsa båda återkopplingarna inom varje par till noll efter träning ger 118,396–118,462 poäng (cut.ev). Det mäter hur beroende de befintliga tabellerna är av sina ingångar. Vid omträning med samma sökbudget och 50 par blir effekten betydligt mindre.

| Slumpfrö | Utan återkoppling | Med återkoppling | Skillnad |
|---|---:|---:|---:|
| 17 | 229,69 | 229,47 | −0,22 |
| 42 | 226,22 | 233,87 | +7,65 |
| 71 | 226,13 | 230,79 | +4,67 |

Medelvinsten är 4,03 poäng för tre frön. Jämförelsen gäller samma antal par och samma procedur, med egna svåra exempel i andra steget. Den fjärde ingången är låst i kontrollen. En generell framåtkopplad fyringångstabell eller exakt samma syntetiserade area har inte testats här. Även hybriden h3 klarar poängkravet med återkopplingen bruten, 247,4438–247,4439. Där bidrar kopplingen med cirka 0,00875 poäng.

## Mätning

Sannolikhet förs framåt från tomt protokoll över samtliga tärningsutfall enligt respektive policy. Kolumnerna i .ev är modell, tröskel, antal behandlade tillstånd, undre och övre poängskattning, borttagen sannolikhetsmassa och total massa. Återstående bidrag från avklippta grenar begränsas av 400 gånger deras massa. Intervallen gäller avklippning, med vanlig flyttalsavrundning. base.scan är en separat Monte Carlo-kontroll. Inga konfidensintervall från simulering används i huvudtabellen.

Samma abstrakta kostnad som [tidigare](../wild/README.md). En NAND2 eller inverterare kostar 1, en D-vippa 9. p128 har 5 743 NAND2, 2 654 inverterare och 174 vippor. Styrenhet och val kostar 1 635, kodning och beräkning 8 328. Av 110 logiska bitar i paren återstår 108 vippor i kodaren. Vid 10 per vippa blir totalen 10 137. Protokollminne, klockträd, pads, fysisk ledningsdragning och tärningsgenerator ingår inte. Ingen fysisk area eller maximal frekvens har uppmätts.

Yosys och ABC kontrollerar logiken före och efter mappning med CEC. BLIF-varningar om odrivna nät som binds till noll finns i summary. RTL jämfördes separat med C++ för drag och internt värde i 4 096 fall för p128, 1 024 vardera för p256 och p384 samt 24 för h3. Det är stickprov. För h5 och base.50 redovisas syntes och mjukvaruresultat. HTML-motorn matchade C++ för alla 252 händer på tomt protokoll, tre kastlägen, två återkopplingslägen och tolv avläsningar, totalt 18 144 beslut och vinnande värden.

## Reproduktion

Arbeta i en kopia. Linux, g++ med OpenMP, AVX-512 för batch.h, Python 3 med pyosys 0.72 och medföljande ABC, Verilator och Node. Sätt VERILATOR=verilator-cli om paketet använder det namnet. Kör i stats för poäng, syntes och den fristående demon.

    bash build fast
    ./fast 1 4 0 0 1e-10 r128.loop r256.loop r384.loop
    bash pairedEV.sh
    bash clock.sh
    bash build beyond
    for i in {5..12}; do ./beyond 1 "$i" 0 0 1e-8 r128.loop; done
    bash map.sh p128 r128.loop 0
    bash test.sh p128 r128.loop 0 1 1024
    bash build game && ./game
    bash build trace && ./trace >hands
    node validate.js && python demo.py

För omträning i stats efter att game genererat V används nedanstående. Varje söksteg arbetar med 48 kandidater, åtta eliter, 14 generationer och 4 096 exempel i den inre jämförelsen. De fyra främsta prövas på hela träningsmängden. Slumpfrö 42 gav 46 par, därefter kompletterades de med nio par från frö 38. Kompilator och SIMD kan påverka träningsutfallet. Sparade modeller räcker för verifiering.

    bash build samples && ./samples
    bash do.sh && bash improve.sh
    bash build refit
    for q in 128 256 384; do ./refit a38.55 "$q" >r"$q".loop; done
    bash control.sh && bash paired.sh && bash pairedEV.sh

Kör i hybrid för grundkodningen och de neurala varianterna. b6.bin läses även av den gemensamma testmiljön i stats. Det neurala nätet utelämnas vid generering av p-kretsarna.

    bash build check
    ./check 1 4 0 0 1e-8 base.50
    bash more.sh
    ./check 1 4 5 12 1e-10 five.loop
    bash map.sh h3 five3.loop 5
    bash test.sh h3 five3.loop 5 0 6
    bash map.sh h5 five.loop 5
    bash map.sh s50 base.50 0

De två komprimerade final.v.gz innehåller mappade nätlistor med Yosys interna cellnamn.
