# Inlärd bitkodning under 10 000 NAND2-ekvivalenter

**9 235 GE och 242,44053–242,44058 poäng** avrundat utåt. Nordisk Yatzy från tomt protokoll utan omstart, Bellman 248,439989378. Förlust cirka 5,99943 poäng. Poängmålet återstår.

[Resultat för 31 konstruktioner](results.csv) · [RTL](dg64-16pfr/chip.sv) · [Grindnät](dg64-16pfr/final.v.gz) · [Syntes](dg64-16pfr/summary) · [Poängberäkning](tight.ev)

| Modell | GE | Förväntad poäng, ungefär |
|---|---:|---:|
| w64-1 | 7 843 | 238,25 |
| z32-2pf | 7 849 | 238,96 |
| g64-0pfr, kontroll utan extra grindar i kodaren | 8 875 | 241,99 |
| g64-16pfr | 9 235 | 242,44 |
| Tidigare direktkrets | 9 989 | 242,19 |
| [Tidigare four1](../trio/README.md) | 15 350 | 247,45 |

Tabellen visar ett urval, med två historiska referenser. Direktkretsen svarar på tio cykler. g64-16pfr tar upp till 4 006 876 cykler efter start vid 46 tillåtna alternativ. 12 RTL-fall tog sammanlagt 31 009 880 cykler. Ingen fysisk tidsanalys har gjorts.

## Hur den tar ett beslut

Kretsen får fem osorterade tärningar, öppna rader, övre summa och antal återstående omkast. Den går igenom tillåtna masker 0–30 samt protokollrader 32–46. En etta i masken behåller tärningen. Inbyggd regellogik beräknar omedelbar radpoäng. Nätet uppskattar fortsättningsvärdet relativt nuvarande läge. Högsta summa vinner, med deterministisk ordning vid lika värden.

Indatakodaren är delvis lärd. Antal per valör, avstånd till bonus, öppen rad, kastläge och val av åtgärd kodas med fasta regler. En indikator per rad och fyra tröskelbitar per valör används i vinnaren. Sifferrader återanvänder samma antalssignaler som omkast, med en separat bit för fem lika på sifferraden. Den gamla strategikodaren med bland annat normerade bonusmarginaler ingår inte.

Under träningen läggs upp till 16 AND- eller XOR-funktioner till före ett 64 × 16-nät med ReLU. Varje ny funktion väljs bland 1 200 försök med hjälp av gradienter och en kostnad på två respektive fyra GE före syntes. Vikterna justeras mellan valen. De sista 16 raderna i [viktfilen](g64-16pfr) anger två bitindex och funktion, 8 för AND, 6 för XOR. Heltalsvikter mellan −15 och 15 har skala 1/8 per lager. Till sist provas enhetssteg i vikterna med en bonus för nollor. Valet av grindar och vikter är heuristiskt.

För varje komplett syntetiserad kandidat används 1 GE för NAND2 och inverterare, 9 för vippor. Vinnaren har 5 358 NAND2, 2 617 inverterare och 140 vippor. Indatakodning, regelpoäng, viktlogik, styrning, jämförelse och utgång ingår. Protokollminne, klockträd och fysisk layout ligger utanför. rank.py ger under 10 000 GE en jämförelsepoäng lika med simulerad EV minus 0,25 per tusen GE. Denna rapporteringsvikt valdes efter sökningen. Samma kandidat har högst simulerad EV. Syntes görs per kandidat medan träningen använder lokala kostnadsestimat.

## Verifiering

Kontrollen g64-0pfr använder samma startnät och träningsschema. Vinsten är cirka 0,45 poäng för 360 GE i detta försök. Ett träningsfrö räcker inte för en generell effektuppskattning. [Separat simulering](winner_mc) med 20 000 spel skattar poängen via Bellmanförluster till 242,467 med standardfel 0,064. Förlusterna vid besluten efter första, andra och tredje kastet var 1,482, 1,415 och 3,076. Sista kolumnen är faktiskt spelat medelvärde.

exact.cpp propagerar sannolikhet genom spelet med den frysta heltalsmodellen. [Slutberäkningen](tight.ev) tar med 457 112 tillstånd med massa över 1e-10. Övre gränsen lägger till högst 400 gånger utelämnad massa. Flyttalsavrundning tillkommer. Intervallen i CSV är beräknade för utvalda modeller. MC-kolumnerna använder 3 500 spel per modell med gemensamma frön och ingår i urvalet. ABC jämför före och efter grindmappning med odrivna BLIF-nät satta till noll. Verilator jämför beslut och värde med C++ för angivna stickprov. Det ger ingen uttömmande garanti för RTL.

## Körning

Linux x86-64, Python 3, pyosys 0.72 med ABC, g++ med OpenMP och Verilator. Ange VERILATOR=verilator vid behov. Kör i en arbetskopia. För enbart vinnaren räcker följande.

```bash
bash build exact
OMP_NUM_THREADS=6 ./exact 1e-10 g64-16pfr
bash map.sh g64-16pfr
bash test.sh g64-16pfr 12
```

Hela experimentet körs med bash repeat.sh. Träningsresultat kan skilja sig mellan maskiner på grund av flyttalsoptimering. Filer med prefix g innehåller extra grindar, så behåll modellnamnen. Körningen skriver om experimentfilerna. Kandidater med p har finjusterat andra lagret, f första lagret och r ännu ett pass i andra lagret. Koden i grow.py genererar träningsprogrammet från learn.cpp.
