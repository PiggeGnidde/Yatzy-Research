# Yatzy-Research
Here I and ChatGPT make deep research of all kind of  Nordic Yatzy play you can think (and not think of)

**How well can you play Nordic Yatzy?** From an empty scorecard the optimal expected score is **248.43998937786**. Maximising the chance of beating an opponent, reaching 340 or setting a record in 250 throws gives different decisions.

Start with [Yatzykatekesen](wp19/Yatzykatekesen.pdf) and [Avkoda Bellman](wp20/WP20-Avkodning.pdf). Both technical reports and most experiment notes are in Swedish.

## Reproduce the reference result

Use Linux, GCC with OpenMP and Python 3. Run from the repository root.

```sh
bash build.sh
# Optional checks require NumPy and a current Node.js with DecompressionStream
bash check.sh
```

The build regenerates the 16 MiB Bellman table, checks its starting value and creates the standalone decoder at `wp20/Avkoda-Bellman.html`. Open that file locally and enter the opponent's running totals after each turn. The decoder assumes a known mean-score policy and immediate bonus credit. Real players can violate both assumptions.

To play classic Yatzy locally, run `python3 -m http.server 8000 --bind 127.0.0.1 --directory app/dist/client` after building, then visit http://127.0.0.1:8000. For the extra Blitz and target strategies first run `(cd gen && bash run && python3 pack.py)`. This separate step is computationally expensive. Local static hosting does not provide account sync. The optional server example requires a trusted identity proxy that sets the user header and a compatible database binding. Never trust a client-supplied identity header.

## Research map

Early experiments are grouped by topic because not all original work package numbers were preserved. Run scripts from their own directories unless noted.

| Question | Code and evidence |
| --- | --- |
| What is the single-player optimum? | [Solver](app/solve.cpp), [web app](app/dist/client), [table generation](gen) |
| What can a human remember? | [19 rules](README.txt), [evolution](evo), [additive rules](ladder), [hierarchical models](Pack/README.md), [rule ladder PDF](Yatzy-regeltrappan.pdf) |
| How frequent are record and disaster games? | [Upper tail](extreme), [lower tail](low), [leaderboard inference](ml), [tournament scenarios](wyt) |
| When should I restart? | [Record hunting](restart/Yatzy-rekordjakt.pdf), [WP13 Blitz](wp13/comparison.csv) |
| How much is hindsight worth? | [WP14 Genie](genie), [10-point example](genie/ten15.csv) |
| What if dice carry over? | [WP15](carry), [WP16 variants](wp16/resultat.csv) |
| What is a choice of rows worth? | [WP17 sliding window](wp17), [WP18 permutations](wp18/WP18.csv) |
| When should I play for victory? | [WP19 duels](wp19), [WP20 score differences](wp20/margin.csv) |
| Can I infer my opponent’s card? | [WP20 decoder](wp20/README.txt), [results](wp20/means.txt) |
| Can hiding a scorecard justify mixing moves? | [WP21 Bluff-Yatzy](wp21/README.md), [equilibrium proof](wp21/WP21-Bluff-Yatzy.pdf) |
| What are six reserve dice or a single score replacement worth? | [Bank and Recall](augmented/README.md), [64 starting banks](augmented/bank.csv) |
| Can we distinguish bonus urgency from bonus value? | [Primathjärne-Bellman](primate/README.md), [scratch decisions](primate/probe.cpp), [likelihood demo](primate/demo.py) |
| How small can a network get within one point of optimal play? | [Comparison](neural/README.md), [MiniBellman](neural/mini), [direct policy](neural/direct), [all direct results](neural/direct/results.tsv) |

## Scope and reproducibility

Five fair six-sided dice, up to three rolls per turn, 15 rows, 50 bonus at 63, no joker. See the report for the scoring details. Distinguish dynamic programming values from Monte Carlo estimates. WP18 extrema for windows 2–8 are search results. The duel tests concern specified endgames. A full two-player equilibrium from empty scorecards remains open.

The archive includes source, model weights, aggregate results, test cases and reproducible examples. It omits generated executables, bulky intermediate tables, raw simulations and private player data. The WP18 exhaustive tables can be rebuilt with enumerate4.py through enumerate6.py as described in its README. Run those three before analysis. The ML example accepts ten descending scores ending at 258 on the command line. Tournament profiles have been replaced with numeric labels.

Some specialist experiments require SciPy, NumPy, OpenMP, AVX-512 or several GiB of RAM. Report generation uses ReportLab and local font paths. Historical experiments have their own run instructions. The root checks cover a subset of the archive.
