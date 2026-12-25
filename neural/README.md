# Kan ett litet nät spela Yatzy inom en poäng från Bellman?

Från tomt protokoll är Bellmans optimala medelpoäng 248,439989378. Gränsen för experimenten är därför 247,439989378. Den gäller medelvärdet över hela partier utan omstart.
[Evolution av bitfunktioner](wild/) gav 247,4855 med 19 868 NAND2-ekvivalenter. Den fristående spelaren utan neuralt nät når cirka 230,11.

[Hel beslutsmotor i RTL](asic/) omfattar indatakodning, nät och beslutsurval. Syntes av den vinnande kretsen gav 34 969 NAND2-ekvivalenter med den angivna kostnadsmodellen.

[Genetisk programmering och RTL](gp/) gav 247,4421 med 982 byte och 246,8573 med 498 byte. De nya modellerna använder heltal efter kodningen av indata.


| Modell | Tränade vikter | Medelpoäng | Förlust |
| --- | ---: | ---: | ---: |
| [MiniBellman](mini/), två dolda neuroner, z2_42 | 55 | 247,392977 | 1,047012 |
| MiniBellman, sex dolda neuroner, z6_42 | 135 | 247,763172 | 0,676818 |
| [Direktval](direct/), två täta lager med 25 neuroner, W25 | 13 850 | 247,604131 | 0,835859 |
| Direktval, gles modell med 8-bitarsvikter, TinyFZ | 4 300 | 247,446375 | 0,993614 |
| Direktval, gles modell med 8-bitarsvikter, TinyFY | 4 000 | 247,413771 | 1,026218 |
| [Delade fyrabitarsvikter](int4/), dense24 | 2 136 | 247,458443 | 0,981547 |
| [Arkitektursökning](nas/), r28 | 961 | 246,825358 | 1,614632 |
| [Arkitektursökning](nas/), b6 | 1 976 | 247,471872 | 0,968117 |
| Delade fyrabitarsvikter, locked | 992 | 246,790696 | 1,649294 |

MiniBellman värderar återstående protokoll. En separat beräkning går igenom omkasten. [Kopplingsschemat](mini/MiniBellman.svg) visar tvåneuronsmodellen.

Direktval rangordnar möjliga handlingar med ett nätanrop per tur. Spelreglerna styr vilka handlingar som är tillåtna och ger radens omedelbara poäng. [TinyFZ.nn](direct/TinyFZ.nn) tar 9 060 byte inklusive mask och skalor. Aktiveringarna beräknas i flyttal. I [fyrabitarsförsöket](int4/README.md) delar alla handlingar samma nät. Då klarar dense24 gränsen med 1 068 byte och fler beräkningar per beslut. Det kan finnas mindre lösningar.

## Testa och reproducera

[Öppna Paretofiguren lokalt](nas/Yatzy-Pareto.html) för att jämföra minne, beräkningsarbete och poängförlust. [b6](nas/README.md) klarar gränsen med en modellfil på 999 byte.

Hämta [Yatzy-Direkt.html](direct/Yatzy-Direkt.html) och öppna lokalt. Sidan innehåller modellen och fungerar utan nätanslutning. Med 65331 i tomt protokoll sparar TinyFZ femman och sexan i första och andra kastet. I sista kastet stryker den liten stege.

Se [resultat för MiniBellman](mini/results.txt) och [hela jämförelsen för Direktval](direct/results.tsv). Utvärderingen räknar över kastens sannolikheter och följer modellens egna beslut hela vägen. Kör från respektive underkatalog enligt [MiniBellmans instruktioner](mini/README.md) och [Direktvals instruktioner](direct/README.md).

[Originalarkiven](archives/) innehåller båda experimenten som de levererades. I den uppackade versionen arbetar demoskripten i aktuell katalog.

[Sequential Boolean machines](loop/README.md) · Four-clock policies, feedback controls, synthesis and interactive trace.

[Direkta beslut på tio klockcykler](pulse/README.md) · 20 vippor och 9 246 NAND2-ekvivalenter.

[Tre parallella spår och Paretofront](noel/README.md) · grindbudget, iterationer och fri återkoppling.

[Seriell mikroarkitektur](serial/README.md) · 15 687 NAND2-ekvivalenter inom en poäng.
