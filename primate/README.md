# Primathjärne-Bellman

How can we tell a player who values the bonus highly from one who wants to secure it early? Two experiments share Swedish Yatzy scoring. All examples are synthetic.

## Timing and scratch decisions

Run from this directory with GCC, C++17 and OpenMP. The scalar solver builds a policy in memory, then plays one million games per invocation (MT19937 seed 4288).

```sh
make probe
export OMP_NUM_THREADS=8
./probe
./probe 0 0 16 70
./probe 2 0 16
./probe 0 60 1
```

Arguments are early premium per remaining turn, extra Yatzy value, first turn with that premium (16 disables it), and optional terminal bonus (default 50). The early premium is paid once on first reaching at least 63 upper points. The extra Yatzy value represents a visible rival cue with a fixed, anticipated schedule. Turn 1 models a cue active throughout. A live opponent with an unknown future roll requires a separate transition model. These are deterministic expected-utility policies without choice noise or discounting. Actual scores use 50 for both bonus and Yatzy.

| Scenario | Mean score | Bonus probability | Mean turn reaching 63 given success | Yatzy probability |
| --- | ---: | ---: | ---: | ---: |
| Standard | 248.46 | .8983 | 11.31 | .3888 |
| Terminal bonus 70 | 248.19 | .9182 | 11.17 | .3830 |
| Early premium 2 | 247.27 | .9173 | 9.96 | .3794 |
| Yatzy premium 60 throughout | 247.07 | .8932 | 11.33 | .4485 |

These are simulations. The standard Bellman value from the recursion is 248.4399894. Ties use the first maximizing action in enumeration order. Small frequency changes can occur across builds.

Count only decisions with both large straight and Yatzy open, both scoring zero on the hand, and one of the two actually scratched. Rows open includes the current turn. Standard policy counts follow.

| Rows open | Scratch large straight | Scratch Yatzy |
| --- | ---: | ---: |
| 2–3 | 0 | 145026 |
| 4 | 34464 | 30100 |
| 5–15 | 147808 | 14948 |

With just these two rows open and a forced scratch, keeping large straight yields 3.936581594 expected points next turn. Keeping Yatzy yields 2.301432126. A subjective Yatzy value above 85.5246 reverses the choice. A win-probability objective can also reverse it if the required score exceeds 20. To test a cue effect, randomize rival Yatzy visibility at matched decisions and record which row is scratched. Log the turn of reaching 63 separately from the turn the player feels safe.

## Five-parameter likelihood

The vector programs require AVX-512F, GCC and OpenMP. The demo also uses Python 3 and NumPy.

```sh
make -j3
make demo
# Optional larger finite-difference experiment
make fish
OMP_NUM_THREADS=8 python3 demo.py --fish
```

Each grid row gives B Y C D T in that order. Submit complete batches of 16 rows. B is terminal bonus utility, Y replaces the 50 on a successful Yatzy, C penalizes using Chance by C*(15-turn)/14, D discounts the next turn by 1-D, and T is positive softmax temperature in points. Planning assumes optimal future decisions. Execution samples holds and row choices with noise. Keeping all stops play, valued at the current Bellman envelope for holds. The terminal bonus is valued on turn 15 regardless of when 63 was reached. The two extra probe premiums above are separate hypotheses outside the fitted grid.

* model.hpp computes continuation values in 16 parallel lanes. game.hpp enumerates hands and possible upper scores.
* ./prim 136 sim.bin 123 < grid.txt simulates 136 games per candidate with seed offset 123. Each record contains 16 unsigned bytes, the 15 scores followed by the turn of Chance. The simulator uses quantized Gumbel noise.
* ./lik cards.txt < grid.txt takes 17 cards, one line per game. Use ./fish for 136 or compile lik.cpp with -DNCARDS=N for another count. Supply integer scores for ones through sixes, pair, two pairs, trips, quads, small straight, large straight, house, Chance, Yatzy. Enter zero for scratches and omit totals and bonus. Output per grid row is total log likelihood followed by each card probability. The recursion sums over unobserved orders, rolls and holds using the observed upper scores on already filled rows. Single precision and approximate exponentials limit extreme likelihood ratios. Check for zero probabilities.
* ./track < grid.txt simulates 10000 complete action histories under the first candidate in each block and scores their choices under all 16 candidates. Dice probabilities cancel in likelihood ratios.
* demo.py checks likelihood consistency and reports the grid maximum. For local sample planning it uses symmetric perturbations in rows 2–11 of grid.txt and an empirical Fisher matrix. Targets are marginal 95% normal-interval half-widths of 50, 20, 3, .02 and .15 respectively, estimating all five jointly. These are asymptotic planning figures for independent games under the specified model. Small estimates need simulation-based coverage checks. A small grid is a smoke test, not a continuous fit.

Final scorecards omit the order of bonus completion and rival signals. Estimating time or opponent effects from them alone would require assumptions about the hidden histories. Keep personal input files outside the public repository.

## Par after eight turns

Run `./probe par > par.csv` after building probe. Par is the sum of written upper scores minus three times the sum of their face values. A +6 with 1–3 open means 51 upper points and 12 still needed. Mask 7 leaves 1–3 open, 3 leaves 1–2 and 56 leaves 4–6. The seven remaining rows include every compatible lower subset with equal weight. These are controlled scenarios. Historical frequency and playing order are unknown.

For each subjective bonus utility, propagate the probability of reaching 63 under the same maximizing actions as the value recursion. Remaining score includes the real 50-point bonus and excludes earlier row scores. The chosen utility stays fixed through the rest of play. A zero weight is an extreme sensitivity check. The probability depends on tie breaking for equal expected points. For mask 7 and +6, cutting the weight from 50 to 25 costs about 0.18 points while ignoring the bonus costs about 12.06.

## V3. Replanning at par thresholds

At the start of each turn compute par as the written upper subtotal minus three times the sum of the filled faces. Below zero, from zero through four, and from five onward use different bonus utilities. Plan as if that utility will stay fixed, then replan next turn. This behavioral assumption allows a change of mind. It is not a commitment strategy that anticipates future preferences. The utility of a successful bonus is discounted from turn 15. The thresholds are fixed hypotheses. The observed end card and each hypothetical mask determine par, so the likelihood integrates over unobserved timing. Once 63 is reached, truncating the upper subtotal at 63 is harmless for actions.

The original five-column commands still work. V3 reads seven columns per candidate in this order.

```text
B_below B_0_to_4 B_5_plus Y C D T
```

With a local file of 17 cards, use the following commands. Redirect any personal results outside this repository.

```sh
export OMP_NUM_THREADS=8
make lik3 prim3 visits3
./lik3 /path/to/cards.txt < grid3.txt | python3 compare3.py
head -2 grid3.txt | python3 visits3.py /path/to/cards.txt
make recovery
```

The example grid is an exploratory, nonuniform search with repeated controls and sensitivity checks, including inverted regimes. Grid maxima and leave-one-card-out scores depend on the menu. The ordered model includes equality. The free model also permits reversals. Search density, parameter boundaries and small samples preclude treating these contrasts as calibrated tests. A proper prospective check would freeze the search before collecting new games.

The visits diagnostic needs exactly two candidate rows. It estimates conditional expected numbers of turns in each regime while 63 is still possible and has not been reached. It applies opposite exponential tilts to the likelihood at each visit and differentiates the log likelihood by a central difference of step 0.01. A separate lane excludes all histories visiting a live below-par state. The resulting probabilities describe latent paths under the chosen policy, not observed moves.

The synthetic recovery test simulates 136 cards under (200,100,50,110,0,.05,.5). The 16-way grid varies the three utilities and discount rate, fixing all other parameters at truth. It reports eight disjoint samples of 17 and a bootstrap of this one synthetic pool. Bootstrap frequencies are conditional diagnostics, not independent estimates of power or confidence levels. All examples exclude personal scorecards.

## Bonus first, then lower scores

Run `make priority && OMP_NUM_THREADS=8 ./priority` with GCC and GMP development headers. See [priority.csv](priority.csv) for the numerical results.

1. Maximize the probability of reaching 63. Keep every action that attains the maximum. All lower rows are equivalent for this objective, so the state needs only their count, the open upper mask and the capped subtotal. With n turns left the common denominator is 6^(15n), padding unused dice with dummy outcomes. GMP integer comparisons preserve exact ties through rerolls and row choices.
2. On the full scorecard maximize expected lower points among those actions, breaking remaining ties by upper points (lower). Alternatively maximize expected total points under the same primary restriction (points). The standard control optimizes expected points directly. These expectations use doubles and the lower objective uses a 1e-10 tie tolerance.

Threshold 0 allows free placement. For thresholds 1 and 3, while the bonus is still attainable and undecided, a final hand must go to an open upper row with at least that many matching dice if one exists. Otherwise use a lower row if available. Rerolls remain optional and are optimized under this rule. Once the bonus is secured or impossible, placement is free. The lower column excludes the bonus. The program checks that the full recursion reproduces the primary probability and the standard control reproduces the reference mean.
