# Två specialister med gemensam aritmetik

Nordisk Yatzy från tomt protokoll utan omstart. Bellman ger 248,439989378. Bästa uppmätta strategi under 10 000 GE ger 244,27016–244,27091, ungefär 4,17 poäng från Bellman. Målet inom en poäng återstår.

[32 synteser](results.csv) · [Förlust per beslut och omgång](diagnosis.csv) · [Poängberäkning](both.ev) · [Bästa RTL](dtja4/chip.sv) · [Mindre RTL](dtjbase/chip.sv)

| Variant | GE | Förväntad poäng |
|---|---:|---:|
| [Tidigare gemensamt nät](../sprout/README.md) | 9 235 | 242,441 |
| Samma nät med kortare register, tbase | 8 609 | 242,441 |
| Specialisering av poängsättning, ta4 | 9 600 | 242,533 |
| ta4 med 15 justeringar, tka4 | 9 782 | 243,633 |
| ta4 med 45 justeringar, tqa4 | 9 860 | 243,891 |
| Gemensamt nät med 55 justeringar, tjbase | 8 877 | 244,153 |
| Båda grenarna omtränade, tjc16 | 9 770 | 244,203 |
| Specialiserad poängsättning med 55 justeringar, tja4 | 9 794 | 244,271 |

## Vad som gjorde skillnad

En gemensam bitseriell enhet värderar varje möjligt drag med två uppsättningar vikter. För tja4 behålls omkastmodellen från sprout. Första lagrets vikter för poängsättning finjusteras med heltalssteg på par av drag. I blandade par hålls motparten fryst för att behålla jämförbarhet. En kostnad för vikter som skiljer sig från ursprunget gynnar gemensam logik. I RTL behöver bara 121 viktadresser ett explicit val mellan två värden för tja4. Regler och grundkodning finns kvar. Konstruktionen är inte helt fritt utvecklad ur råbitar.

På 10 000 simulerade spel per kandidat lärs sedan 55 heltalsjusteringar genom att minimera lokal Bellmanförlust med regularisering. Tio gäller antalet sparade tärningar vid de två omkasten, 36 kombinerar sifferrad med antal och nio gäller övriga rader. Indelningen är manuellt vald. Effekten av 45 mot 55 värden inkluderar ny anpassning. Grundnätet vinner cirka 1,71 poäng på kalibrering. Specialisering med egen kalibrering ger ytterligare 0,117. När tabellerna byter plats sjunker poängen till 244,008–244,030 för grundnätet och 243,977–243,999 för specialisten, se cross1.ev och cross2.ev. Effekterna beror på kombinationen.

I 15 000 separata spel med ja4 fördelas förlusten på 2,369 för valet av tärningar inom omkast, 1,785 för val av rad inom poängsättning och 0,067 för valet mellan de två grenarna. Det är additiva Bellmanförluster längs spelade banor. Ett perfekt beslut i en gren skulle också ändra framtida tillstånd. Kolumnerna after1–3 och round1–15 är alternativa uppdelningar av samma förlust.

## Kontroll och reproduktion

Yosys och ABC räknar 5 806 NAND2, 2 917 inverterare och 119 vippor à 9 GE för tja4. Vikter, indatakodning, kalibrering och beslutsurval ingår. Maximal bredd härleds ur absoluta viktsummor. Insignaler hålls stabila utifrån. Externt protokollminne, klockträd och fysisk layout ingår inte. Tio Verilatorprov av tja4 mot C++ tog 24 564 000 cykler totalt. ABC jämför före och efter grindmappning med odrivna BLIF-nät satta till noll. Stickproven ger ingen generell garanti för RTL.

MC-urval använder 3 500 spel. Intervallen i results.csv är separat sannolikhetspropagering för frysta C++-strategier med ett tillägg på högst 400 gånger utesluten sannolikhetsmassa, med förbehåll för avrundning. Tomma intervall eller testfält betyder att separat beräkning eller RTL-test saknas. Prefix t betyder smalare datapath, k, q och j använder 15, 45 respektive 55 justeringar. En första felaktig 45-tabell med ofullständig initialisering kasserades och kördes om.

Kör i en arbetskopia på Linux med g++ och OpenMP, Python 3, pyosys 0.72 och Verilator. Sätt VERILATOR=verilator om kommandot heter så. För den bästa modellen räcker följande.

```bash
bash build texact55
OMP_NUM_THREADS=4 ./texact55 1e-9 ja4
bash m55.sh ja4
bash v55.sh ja4 10
```

Hela serien körs med bash repeat.sh och skriver om mätfilerna. Modellnamn som börjar på g anger extra grindar i kodaren. Utgångsvikterna är hämtade från sprout. Filen winner.ev avser jc16 som vann det korta simuleringstestet. Den noggrannare beräkningen i both.ev placerade ja4 först.
