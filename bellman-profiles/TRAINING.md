# Kan man träna bort Bellmanförlusten?

[Resultat](#resultat) · [Simulator](learning.cpp) · [Kontrolltest](diagnostics.cpp) · [Försiktigare modell](guard.cpp)

Kör `bash train.sh` med GCC, OpenMP och Python 3 i en egen kopia av katalogen. Skriptet räknar om värdetabellen och skriver om CSV-filerna. De förtränade träden och grundvikterna finns i katalogen. `check.py` kontrollerar bland annat att kontrolltestet reproducerar ordinarie prov vid 1 000 partier.

## Frågan

Kan extra repetition av stora misstag ge bättre beslut i nya partier när spelaren inte längre får någon signal? Vi simulerar en avgränsad möjlig effekt av Andra chansen. Spelaren får facit efteråt och befäster svaret extra vid en varning. Inget omval påverkar själva träningspartiet. Det är handledd felinlärning med Bellman som lärare. Experimentet mäter varken mänsklig inlärning eller ett beroende av appens knapp.

## Försöksplan

Varje profil har tre separata träningsförlopp. Alla får se bästa förslaget bland grundmodellens högst tre kandidater efter varje fel över 1e-8. Det globala optimumet kan ligga utanför listan. Även i det fallet sparas den bästa tillgängliga kandidaten. Spelaren uppdaterar minnet efter partiet.

* Arm 0 repeterar varje fel en gång.
* Arm 1 repeterar felet en extra gång vid förlust över 0,5 poäng.
* Arm 2 får samma kumulativa antal extra repetitioner, slumpade utan återläggning bland egna fel i varje parti. Om felen inte räcker förs underskottet vidare.

Vid 10, 100, 1 000, 10 000 och 100 000 partier fryses spelarna. Varje prov har samma 3 000 testfrön, skilda från träningen. De spelar hela partier på egna vägar. Inga rättelser, varningar eller minnesuppdateringar ges under proven. Den fasta slutspelsförmågan i två profiler använder fortfarande exakt Bellman för de två sista omgångarna. Den är en idealisering. Provresultat från olika steg är korrelerade.

| Id | Profil | Grundförmåga | Träningsbart minne |
|---|---|---|---|
| 0 | Jonas | 60 regler | Exakta lägen |
| 1 | Terence | 60 regler och exakt slutspel | Mönster |
| 2 | Magnus | 60 regler och förtränade beslutsträd | Mönster |
| 3 | Bengt | Träd och exakt slutspel | Båda |

Namnen är analogier. Här får även Terence lära sig mönster. Grundförmågorna, inklusive träden, är konstanta. Resultaten är inte direkt jämförbara med [ursprungstestet](README.md) som hade perfekt återkallning och inga uppmärksamhetsfel.

## Antaganden som går att ändra

* Exakt minne har 10 000 platser för kombinationen lediga rader, övre summa klippt vid 63, kastnummer och sorterade tärningar. Mönsterminnet har 8 192 platser. Kollisioner ersätter gamla poster.
* Mönstret bevarar kastnummer, spelfas, tecken på bonussaldo, antal kandidater samt typ, valör och antal för de två första förslagen. Det sparar vilket **rangnummer** man ska välja. Exempelvis kan tredjeplatsen vara en helt annan handling nästa gång. Det här är avsiktligt en grov approximation.
* Styrkan halveras på 5 000 partier. Vid motstridigt svar återstår 15 % av föregående styrka. Varje repetition stänger 45 % av återstående avstånd till 1. Styrkan anger sannolikheten för återkallning. Exakt minne går före mönster och slutspelsberäkning går före båda.
* Med sannolikhet 1 % vid ett beslut med flera alternativ går spelaren vidare ett steg cykliskt i grundlistan. Detta kan kosta mycket. I slutspel görs steget från den underliggande heuristikens val och ersätter beräkningen. Ingen parameter har skattats från mänskliga speldata.

## Mätning

Filerna profile0.csv till profile3.csv innehåller genomsnittlig summerad Bellmanförlust per parti, nominell 95-procentig felmarginal, andel perfekta partier, kumulativa repetitioner utöver grundträningen och antal träningsfel. De två sista kolumnerna ger parad skillnad mot arm 0 och dess felmarginal. Negativ skillnad betyder förbättring. Osäkerheten avser provpartierna för en bestämd träningshistorik. Huvudstudien har en träningshistorik per cell och ingen korrigering för multipla jämförelser.

I diagnostic.csv upprepas 1 000-steget. Testvarianterna är 0 normal, 1 utan inlärda mönster, 2 utan uppmärksamhetsfel, 3 utan båda, 4 utan något nytt minne. De förtränade träden finns kvar i alla varianter.

I guard.csv används sex nya fröpar för hybriden med riktad repetition, 1 000 träningspartier och 1 500 testpartier per frö. Variant 1 jämför alla kandidater med trädens förslag även vid korrekta beslut. Den grupperar även efter tredje alternativet, trädens val och grova poängskillnader. Byte kräver minst fem observationer och positiv skattad nettovinst efter avdrag för två standardfel. Det är en heuristik. Gruppstatistiken saknar minnestak och glömska. Variant 0 stänger av denna regel på samma tränade spelare. Variant 2 tränar den ursprungliga grova metoden separat från början. Detta är ett utforskande test med flera samtidiga ändringar.

## Resultat

Genomsnittlig förlust utan hjälp under provet efter 100 000 partier. Lägre är bättre. Kolumnerna visar olika sätt att träna.

| Profil | Vanlig återkoppling | Riktad repetition | Slumpad repetition | Riktad minus vanlig ± 95 % felmarginal |
|---|---:|---:|---:|---:|
| Jonas | 6,782 | 6,756 | 6,791 | -0,026 ± 0,017 |
| Terence | 12,081 | 11,890 | 12,082 | -0,191 ± 0,403 |
| Magnus | 12,345 | 14,023 | 14,091 | 1,678 ± 0,482 |
| Bengt | 10,437 | 9,900 | 12,018 | -0,537 ± 0,384 |

Förlust efter riktad repetition vid alla fem träningstillfällen.

| Träningspartier | Jonas | Terence | Magnus | Bengt |
|---:|---:|---:|---:|---:|
| 10 | 6,847 | 6,337 | 5,597 | 4,961 |
| 100 | 6,807 | 12,030 | 9,289 | 8,201 |
| 1000 | 6,752 | 10,182 | 11,621 | 9,270 |
| 10000 | 6,687 | 11,229 | 11,861 | 9,895 |
| 100000 | 6,756 | 11,890 | 14,023 | 9,900 |

**Varför försämras hybriden?** Efter 1 000 partier med riktad repetition gav den 9,270 i förlust. Utan det grova mönsterminnet blev det 4,216. Utan både detta minne och uppmärksamhetsfel blev det 1,931. De förtränade träden användes fortfarande. En modell som bara övar på missar kan lära en ändring som förstör många redan korrekta beslut. Poängtappet är specifikt för hur simulatorn sparar och hämtar svar.

**Kontroll på sex nya träningsserier.** Den grova metoden gav 10,611 mot 4,181 för kontrollen med nytt mönsterminne avstängt. Den försiktigare regeln gav 4,179. Förändringen mot kontrollen var −0,0016 ± 0,0127 poäng (parat 95-procentigt t-intervall över sex fröpar). Den försiktigare modellen undviker den stora försämringen men någon nettovinst har inte visats.

