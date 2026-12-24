# Kan ett litet nät spela Yatzy inom en poäng från Bellman?

Från tomt protokoll är Bellmans optimala medelpoäng 248,439989378. Gränsen för experimenten är därför 247,439989378. Den gäller medelvärdet över hela partier utan omstart.

| Modell | Tränade vikter | Medelpoäng | Förlust |
| --- | ---: | ---: | ---: |
| [MiniBellman](mini/), två dolda neuroner, z2_42 | 55 | 247,392977 | 1,047012 |
| MiniBellman, sex dolda neuroner, z6_42 | 135 | 247,763172 | 0,676818 |
| [Direktval](direct/), två täta lager med 25 neuroner, W25 | 13 850 | 247,604131 | 0,835859 |
| Direktval, gles modell med 8-bitarsvikter, TinyFZ | 4 300 | 247,446375 | 0,993614 |
| Direktval, gles modell med 8-bitarsvikter, TinyFY | 4 000 | 247,413771 | 1,026218 |

MiniBellman värderar återstående protokoll. En separat beräkning går igenom omkasten. [Kopplingsschemat](mini/MiniBellman.svg) visar tvåneuronsmodellen.

Direktval rangordnar möjliga handlingar med ett nätanrop per tur. Spelreglerna styr vilka handlingar som är tillåtna och ger radens omedelbara poäng. [TinyFZ.nn](direct/TinyFZ.nn) tar 9 060 byte inklusive mask och skalor. Aktiveringarna beräknas i flyttal. TinyFZ hade minst antal nollskilda vikter bland de testade direktmodeller som klarade gränsen. Det kan finnas mindre lösningar.

## Testa och reproducera

Hämta [Yatzy-Direkt.html](direct/Yatzy-Direkt.html) och öppna lokalt. Sidan innehåller modellen och fungerar utan nätanslutning. Med 65331 i tomt protokoll sparar TinyFZ femman och sexan i första och andra kastet. I sista kastet stryker den liten stege.

Se [resultat för MiniBellman](mini/results.txt) och [hela jämförelsen för Direktval](direct/results.tsv). Utvärderingen räknar över kastens sannolikheter och följer modellens egna beslut hela vägen. Kör från respektive underkatalog enligt [MiniBellmans instruktioner](mini/README.md) och [Direktvals instruktioner](direct/README.md).

[Originalarkiven](archives/) innehåller båda experimenten som de levererades. I den uppackade versionen arbetar demoskripten i aktuell katalog.
