# Rättvis Yatzy

Hur ändras strykfördelningen när man ändrar bonusen, bonusgränsen, stegarna och Yatzyvärdet? [Resultat för 283 regelkombinationer](resultat.csv) med optimal strategi för varje regeluppsättning.

| Regler | Högsta strykprocent | Stryk per parti |
|---|---:|---:|
| Svensk Yatzy | 73,70 % | 2,398 |
| Båda stegarna 30, Yatzy 120, vanlig bonus | 56,69 % | 2,251 |
| Båda stegarna 25, Yatzy 200, ingen bonus | 53,90 % | 1,945 |

Den sista varianten har lägst maximal strykprocent i urvalet. Den beräknade undre gränsen är 49,71 %. Sökningen bevisar inget globalt optimum.

Se [metod och körinstruktioner](LASMIG.md). Kör från denna katalog.

```sh
g++ -O3 -march=native fair.cpp -o fair
./fair 50 63 50 15 20
./fair 50 63 120 30 30
python3 export.py
```
