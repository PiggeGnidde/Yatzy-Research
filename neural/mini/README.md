# Mini-Bellman för nordisk Yatzy

Bygg med GCC, C++17 och OpenMP i Linux. Vikter är float32 little endian. Kontrollera de sparade modellerna utan träning med följande kommandon.

```
g++ -O3 -march=native -fopenmp game.cpp -o dp && ./dp
g++ -O3 -march=native -fopenmp check.cpp -o check && ./check 8_42 16_42
g++ -O3 -march=native -fopenmp verify.cpp -o verify && ./verify z*_42 p*z2_42
```

dp skriver Bellmans tabell V till disk. Kontrollprogrammen behöver bara vikterna och skriver antal parametrar och förväntad poäng till stderr. De beräknar alla beslut för varje protokoll med nätets fortsättningsvärde T och följer parallellt de valda besluten med verklig förväntad avkastning U. Bara U används för rapporterad poäng. Flyttal och lika bra alternativ kan ge små variationer. Spelaren behöver bara beräkna T för möjliga efterföljande protokoll och göra exakt sökning inom pågående tur, inklusive sannolikheter för omkast. Koden här är en utvärderare för hela spelet.

Träna om efter ./dp med följande kommandon i en arbetskopia. De skriver över motsvarande vikter.

```
for f in net three mid bonus small tune; do
  g++ -O3 -march=native -ffast-math -fopenmp $f.cpp -o $f
  if [ "$f" = tune ]; then
    for p in 50 53 57 60; do ./tune $p; done
  else
    ./$f 42
  fi
done
```

Nätet har 15 linjära vikter för lediga rader och H tanh-enheter med 18 insignaler, bias och en utvikt vardera. Vikterna ligger i den ordningen, med bias efter de 15 radindikatorerna före de tre bonusvariablerna. Träningen minimerar kvadratfel på skillnader i Bellmanvärde mellan protokoll som skiljer en rad. Slumpfrö 42. Träningsprogrammen använder float och snabbmatematik. Kontrollen använder double för summering och tanh.

Variablerna är roten ur summan av kvarvarande övre valörers kvadrater delad med sex, bonusläge samt indikator för att bonus fortfarande är öppen och möjlig. Grundmodellen använder standardiserad marginal mot tre av varje. Modeller med z i namnet använder halva log-oddset för att nå bonus i en förenklad modell där varje ledig övre rad får oberoende Binomial(5,p) träffar. p är 0,55 eller anges i procent i prefixet. Det är en konstruerad insignal. Bonusmodellen känner inte till Bellmans värden. Se verify.cpp för klippning och specialfall. Spelregler och radordning finns i game.cpp.

Ett extra försök med annat slumpfrö körs med

```
g++ -O3 -march=native -ffast-math -fopenmp alt.cpp -o alt && ./alt 7
./verify z*_7
```

Resultaten är empiriska övre gränser för storleken som behövs under dessa förutsättningar. Ingen undre gräns. Jämförelsen avser medelpoäng för ett helt parti, utan omstarter. Ingen jämförelse med direktval av tärningar utan sökning. Modellstorleken avser enbart vikterna. All kod för bonusvariabler och sökning tillkommer.
