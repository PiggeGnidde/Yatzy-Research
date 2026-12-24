REGELTRAPPAN / Svensk Yatzy

En huvudtrappa B med heltalsvikter och en kontroll A med fasta decimalvikter.
Modellfilerna för varje nivå kan användas direkt. I .w-filerna står en term per
rad med id, vikt och kort etikett. Två grundregler tillkommer. Filen svenska
listar termerna för huvudtrappan i inlärningsordning efter grundreglerna.
Kör python3 levels.py för kontroll av att samtliga femstegsnivåer är nästlade.
Fem regler läggs till per steg. Testerna gäller hela block, inte godtyckliga
delmängder. Reglerna inom ett block behöver inte var för sig ge en förbättring.

SÅ KÖR DU
Linux, Bash och GCC med C++17 och OpenMP. Kör bash test.sh för en miljon spel
per nivå eller bash test.sh 10000 för snabbtest. Resultaten hamnar i rerunA,
rerunB och rerun_churn.csv. Ingen förberäknad optimal strategi behövs.
Resultat i resultA (kontroll) och resultB samt resultC (heltalsmodeller):
fil, antal regler, medelvärde, standardavvikelse, antal med bonus, antal med
Yatzy, antal med minst 300. results.csv har dessutom förlust mot 248,43998938
och approximativa simultana intervall för medelvärdet med normalapproximation
och Bonferroni för 28 mätpunkter. Samma en miljon tärningssekvenser för alla
28 modeller, MT19937-frö 7342026. Varje omgång får tre oberoende tal ur
0–7775 som representerar fem likformiga tärningar var. Varje omslag tar bara
de tärningar som behövs. Ett behåll-alla-beslut förbrukar ett slag.
Vid lika gäller första alternativet, se options() i common.h. Sättet att spara
styr vilket jämförelsetal som gäller även om två sätt sparar samma tärningar.
Spara för stege gäller bara en ledig sådan. De fasta kandidaterna, val av
största jämförelsetal och utslagsordningen räknas inte som separata regler.
En grundregel är omslag (A ger 1 per tärning av en valör, B ger 4), den andra
är radval (råpoängen). Övriga termer i B är heltalskonstanter vid ja/nej,
eller tal som adderas eller subtraheras en gång. Några villkor är sammansatta.

CHURN
churn.cpp jämför alla heltalsnivåer på samma 600000 omslags- och 300000
radvalsbeslut från 20000 partier spelade av B15, frö 222781. Olika sätt att
spara samma antal av varje valör räknas som samma beslut. change_pct är ändring
från föregående nivå, diff_100_pct skillnad mot nivå 100, i procent.
Nivå 5 saknar föregångare. Ändringsandelarna beror på vilka lägen man besöker.

TRÄNING
Kör bash train.sh på en dator med AVX-512 för att återköra sökningen i en egen
katalog. Nya sökningar kan ge andra modeller. solve bygger Bellmantabellen.
samples skapar beslut från 16000 träningsspel med delvis utforskande drag.
För val av drag under träning värderas alternativen mot optimal fortsättning.
För fitness används 49152 omslag och 49152 radval, omslagen får dubbel vikt.
I seriens A (backwards.cpp) tas den minst skadliga termen bort i taget från
8 tidigare 100-reglersmodeller utan att övriga vikter ändras. Linje 6 valdes
för dess låga träningsförlust på nivåerna 50 och 60.
I B (integer.cpp) utgår vi från 5 fasta regler och optimerar sedan bara det
nya blocket om fem. Åtta linjer av mutation och urval (1+lambda), utan
korsning. Linje 4 valdes före test för starka träningsresultat kring 50–60
och enkla första steg. Block 6–10 har förslag som start, i linjerna 0–3
hålls även dessa fasta. Linje 4 kan ändra dem under optimeringen av nivå 10.
Inga gamla vikter ändras i senare block. alog och blog är träningsmått på
Bellmanförlust per spel, inte simulerade slutpoäng.
