# Kin – viktdelning i Yatzy

z10 ger 24 243 NAND2-ekvivalenter för hela beslutsmotorn, 317 färre än [fold3](../pixel). Till 9 999 återstår 14 244. Båda använder program 20, Forward960 och samma spelpolicy. [RTL](dz10/chip.sv) · [ROM](dz10/weights.hex) · [Syntes](dz10/summary) · [Alla storlekar](area.txt).

## Gemensam träning

P0 bedömer både omkast och preliminära radval. Försöket ersätter dess preliminära radvärde med en andra utgång från specialistens 52 × 32 × 16-nät. P0 för omkast behålls. Träningen använder 22 000 Bellmanpartier, viktkvantisering och två mål. Specialisten lär sig en blandning av Bellmanvärde (65 %) och lärarnät (35 %). Den andra utgången lär sig antingen P0 direkt eller en korrektion relativt specialistmålet. Den kan få en egen bias i första lagret.

| Modell | Metod | Stickprov, poäng | Helspel, förlustintervall |
|---|---|---:|---:|
| t0 | Gemensam direkt | 1,117 | |
| t1 | Gemensam residual | 1,048 | 1,07333–1,07473 |
| t2 | Lägre vikt för P0 | 1,057 | 1,07085–1,07227 |
| t3 | Två par teckenbundna kolumner | 1,136 | |
| u0–u3 | Fryst eller försiktigt finjusterad specialist | 1,100–1,142 | |
| v0–v1 | Endast ny utgång | 1,090–1,104 | |
| fold3 och z10 | Separata modeller | | 0,991731–0,991789 |

*.ev innehåller fil, antal partier (2400, 4000 eller 3200), förlust, standardfel och förlust per kast. Urvalet har stickprovsbrus. Endast t1 och t2 gick vidare till helspel bland de tränade modellerna. *.dp kolumn 7–8 är förväntad poäng med avbruten massa värderad till 0 respektive 400. Referens 248,439989378. Alla 15 omgångar från tomt protokoll, cutoff 1e-9. För samma policy som z10 används även förra rundans strict.dp med 1e-10. Intervallen gäller trunkering. Klockkolumnerna i t1/t2 avser den gamla maskinen och ska ignoreras. Inga av dessa nya delade modeller har syntetiserats.

## Funktionsbevarande omkodning

I gen.py permuteras första lagrets kolumner och motsvarande rader i nästa lager tillsammans. Samma sak görs vid utgången. Ordning 10 väljer nästa neuron efter minsta kvadrerade avstånd mellan viktvektorer, med slumpad start. Adressräknaren på 12 bit ersätts i x, xf och z med en lagerbit och index som redan finns. x har odefinierade luckor, z nollfyllda. xf inverterar teckenbiten på udda adresser och återställer den vid användning. Till skillnad från t3 binder det inga parametrar.

| Variant | GE |
|---|---:|
| a, uppdelad adress | 24671 |
| b, växlande tecken | 24493 |
| c, XOR med föregående vikt | 24713 |
| d, XOR med högerskiftad föregående vikt | 25195 |
| e, endast permutation | 24610 |
| f, a med permutation | 24526 |
| xf2 | 24384 |
| x10 | 24262 |
| z10 | 24243 |

c och d återbildar första lagret rekursivt från ett lagrat restord per vikt. Återkopplingen gav större krets än e med samma permutation. Ingen fristående generering från ett litet frö har visats. Mappningsresultat beror på verktyg och ordning.

## Kontroller

decode.py återskapar 2192 vikter per variant. audit_serial.py begränsar absoluta delsummor så att permutationerna är säkra och ger högst 990422113, 449624413 och 263325 cykler per beslut. Antaget 100 MHz. z10 har 14113 NAND + 5765 NOT + 485 × 9 GE inklusive indata, viktlogik och urval. Fysisk timing, pads och klockträd ingår inte. Håll indata stabila till done.

ABC jämför nät vid registergränser före och efter mappning, se summary för varningar om odrivna nät. Verilator jämför val, värde och cykler med C++ för 54 fall per finalist, varav 49 efter tredje kastet. Det är ett stickprov av RTL. [Logg](dz10/more.log).

Kör bash run.sh från denna katalog med Linux, g++, OpenMP, NumPy, pyosys 0.72 och verilator-cli 5.54. bash run.sh train tränar också om modellerna och skriver över resultat. För enbart vinnaren räcker bash validate.sh z10 med Verilator och g++. Simulatorn läser weights.hex i arbetskatalogen.
