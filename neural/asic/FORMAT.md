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

Radordningen är ettor till sexor, par, två par, tretal, fyrtal, liten stege, stor stege, kåk, chans, yatzy. Rader kan skrivas redan på första kastet. Tärningar med samma valör kan ge dubbletter. Vid lika värde väljs först omkast, därefter lägst antal sparade och sedan lägst lexikografiska räknarvektor från sexor ned till ettor. För samma multiset vinner den första masken. Vid lika värde bland rader vinner lägst radnummer.

Beslutet tar 1 985 cykler per utvärderat alternativ efter startflanken. En stängd rad kostar två cykler. Med R lediga rader och K omkast kvar blir antalet cykler

    1 985 × (R + 31 × [K > 0]) + 2 × (15 − R)

Maximalt 91 310 cykler. Vid en antagen klocka på 10 MHz motsvarar det 9,131 ms. Ingen statisk tidsanalys har gjorts. De 31 maskerna inkluderar att kasta om allt. En hand med alla fem sparade täcks av att kunna skriva direkt.

Kretsen håller inte spelhistorik mellan anrop. Värden för öppna rader och övre delsumma kommer från värdenheten. Om spelet ska köras fristående tillkommer bland annat protokollminne, tärningsgenerator och användargränssnitt.
