# Gränssnitt

Klocka på positiv flank. Sätt rst hög över en flank och ge sedan en puls på start under en ledig cykel. Håll indata stabila från start till done. Modulen kan ta emot ett nytt beslut på nästa flank. Alla indata måste vara giltiga.

| Signal | Innehåll |
|---|---|
| dice[14:0] | Fem valörer 1–6, tre bitar per tärning, valfri ordning. Tärning 0 i bit 2–0 |
| m[14:0] | En etta för varje ledig rad. Minst en ledig |
| upper[6:0] | Intjänade ordinarie poäng på de sex övre raderna. Kodaren räknar själv kvarvarande bonusavstånd |
| rolls[1:0] | Omkast kvar, 2, 1 eller 0 |
| done | En cykels puls när svaret är klart |
| choice[5:0] | 0–30 för mask av tärningar att behålla. Bit i väljer tärning i. 32–46 för skrivning på rad choice−32, nollbaserat |
| winner | Internt värde med tio bråkbitar. Används för test och rangordning |


## Latens

För de vikta hybridkretsarna räknas första lagret om för varje neuron i andra lagret. Detta eliminerar banken med 23 mellanvärden. En beslutskandidat tar 21 × (23 × 65 + 1) = 31 416 cykler för nätet. Förbehandling och styrning ökar detta till 31 433. En stängd rad tar två cykler. Med R lediga rader och K omkast kvar blir antalet cykler efter startflanken

    31 433 × (R + 31 × [K > 0]) + 2 × (15 − R)

Maximalt 1 445 918 cykler, alltså 144,59 ms vid antagna 10 MHz. Den rena bitkretsen bare2 använder tre cykler per tillåtet alternativ och två per stängd rad. Dess kombinatoriska väg är helt annorlunda. Ingen av kretsarna har tidsverifierats.

## Råbitar i de evolutionära programmen

| Bit | Betydelse |
|---|---|
| 0–14 | Lediga rader m |
| 15–20 | Kvar till bonus, max(0, 63 − övre summa) |
| 21–38 | Sex trebitars antal sparade av varje valör, ettor först. Noll vid skrivning |
| 39 | Ett vid förslag att behålla tärningar i första kastet |
| 40–43 | Radindex 0–14 vid skrivning, annars noll |
| 44 | Ett vid skrivning |
| 45–47 | Antal träffar på vald övre rad, annars noll |

Varje rad i ett program börjar med antalet grindar n, korrektionens storlek i 1/1024 poäng och ett 64-bitars heltal som lagrar en sanningstabell. Därefter följer n tripplar med två källor och en fyrabitars sanningstabell. Källor med nummer 48 och uppåt är tidigare grindar i samma rad. Grindens utgång är bit 2a+b i fyrabitarstalet när källorna har värdena a och b. De sista sex utgångarna adresserar den stora tabellen med den tidigaste som minst signifikant bit. Om tabellvärdet är ett adderas korrektionen till alternativets värde.
