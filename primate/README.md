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

## V5. Mixtures of deterministic policies

A optimizes points. B maximizes bonus probability, then points. B_lower replaces the second objective with lower-section points. C uses the threshold 3 rule above. Ties follow the enumeration order in priority.cpp. These policies are frozen before mixing. Within a game, sample a policy independently at each hold decision and at row selection. Holding all dice stops the turn and still triggers a separate row choice. The alternative model samples once per game.

For A, B and C the weights are (1-alpha, alpha*(1-beta), alpha*beta). Replacing B with B_lower gives the second family. The A/C edge sets beta=1. Beta is undefined when alpha=0. Policy weights do not measure error rates since different policies frequently recommend the same action.

[Reference surface](surface5.csv) gives expected points and bonus probability from full-state backward evaluation. The input [weights](weights5.txt) uses groups of eight rows with columns A, B, C, B_lower. Compare an equal A/C decision mix (231.56 points) with randomly choosing A or C once at the start (234.63 points). The difference reflects the states reached after switching. The cache uses 4.33 GB of disk and the evaluation expects a 64-bit Linux system with ample RAM, GCC, GMP, OpenMP, NumPy and SciPy. Rebuild the cache if the solver or rules change.

```sh
export OMP_NUM_THREADS=8 OMP_STACKSIZE=8M OPENBLAS_NUM_THREADS=1
make -j2 v5
./surface5 < weights5.txt
# Use local 15-column cards, one row per game. Keep outputs private.
python3 fit5.py /path/to/cards.txt /tmp/localfit
python3 report5.py /tmp/localfit
# Optional grouped holdout, one label per card
python3 report5.py /tmp/localfit /path/to/folds.txt
```

The cache stores two hold choices and one row choice per hand and state. For a fixed final card and remaining mask, the upper subtotal is known. The probability of recording a particular row and score in that state is a cubic in the weights. Its terms correspond to first hold, second hold and row selection. For an early stop the unused second choice sums to one. The mask recursion sums over all compatible row orders. Per-game mixtures instead combine the three pure card probabilities directly.

fit5.py writes two files with suffixes 0 (B) and 1 (B_lower). The first two columns are the B and C weights, followed by card probabilities. report5.py fits per-game weights continuously, then reports grid diagnostics, decision-level fits and the A/C restriction. Full-data decision estimates use local refinement. Cross-validation excludes the refinement and uses the fixed grid, with 0.025 spacing inside and 0.002 on A/B and A/C. Bootstrap summaries use 5000 independent-card resamples. They can understate uncertainty with repeated players. A likelihood drop of 1.92 is descriptive here. Boundaries, deterministic tie choices and small samples can invalidate asymptotic interpretations. Zero probability for a card rules out that pure policy for that observation under these assumptions.

## V6. Distinguishing bonus preference from lapses

At each hold or row choice, an independent lapse with probability epsilon selects uniformly from distinct legal holds (including stop) or uniformly from all open rows, respectively. A lapse may still pick the optimal move. Otherwise choose a policy from V5 with weights (1-alpha, alpha*(1-beta), alpha*beta) on A, B and C. Thus alpha is the conditional preference for bonus-first policies, beta selects the stricter three-matching-dice rule within them. Beta is meaningless when alpha is zero. This is a behavioral approximation. A high fitted epsilon can reflect missing systematic strategies, different rules or recording errors.

The forward turn kernel adds the uniform choice as a fourth policy and groups the 64 possible policy sequences into 20 cubic monomials. The mask recursion marginalizes unseen orders as in V5. For positive epsilon all individually legal cards have positive probability. The simulator samples the same model independently of the likelihood calculation.

Run from this directory on a machine capable of building V5. The training label file has two integer columns per card, player ID and sheet ID. Use positive player IDs for at least two training players. Assign zero to all external test cards. Cards on the same game sheet should share a sheet ID. Rows must be aligned with the 15-score input file. Keep private input files and intermediate likelihoods outside the repo.

```sh
make -j2 v6
bash run6.sh /path/to/cards.txt /path/to/folds.txt /tmp/new-private-directory
# Simulate 200000 games per parameter triple, columns alpha beta epsilon
printf '0 1 0\n0.3 0.1 0.02\n' | OMP_NUM_THREADS=8 ./sim6 200000
```

The first pass scores 1111 candidates. The last output columns pad the batch to a multiple of eight. Each training split proposes refinements separately with cubic splines. A second dynamic-programming pass scores these proposals, and each split selects only among its own proposals and the common grid. Results are approximate maxima. Full, light (A/C), noise (A only) and AB fits all allow lapses. The target-only fit is a retrospective comparator. The transferred policy uses only the pooled training fit. The script also leaves one training player out at a time and separately checks sensitivity to individual cards outside the noiseless model's support.

The bootstrap resamples sheets 3000 times on the original grid. It cannot resolve sub-grid uncertainty or correct model misspecification. Printed support limits are sampled extrema within 1.92 log units, not calibrated intervals. The fixed V5 comparator uses alpha=0.318 on the A/C edge. Always compare predicted scores and row frequencies with actual observations as well as overall log likelihood.

## V7 — subjective Yatzy utility

Does a systematic preference for Yatzy explain part of the lapse rate? Recompute the three deterministic policies for each utility Y in {50,60,70,80,100,120,150,200,300,500}. A made Yatzy changes the lower-section objective by Y instead of 50. The primary bonus objective in B and C is unchanged. The cache builder reports utility. Card likelihoods and simulations always use the actual 50-point rule. V7 reuses the ordinary cache at 50. Other caches leave the unused first policy slot empty.

Use the V6 input layout, one unique positive player label per seat on each training sheet. Install zstd in addition to the V6 dependencies. Use local disk with at least 12 GB free for caches and outputs. Run in this directory.

```sh
make -j2 v7
bash run7.sh /path/to/cards.txt /path/to/folds.txt /path/to/new-private-directory
```

The discrete search scores 583 mixtures per utility. Each candidate uses the V6 dynamic program including all hidden turn orders. Compare V7 against the identical grid restricted to Y=50 (V6 here). The earlier refined V6 continuous approximation may differ slightly. At alpha=0 the stored beta=1 is a placeholder. A boundary fit or flat profile cannot establish a precise subjective value.

* fits.csv and profile.csv report grid maxima and per-Y log likelihood gaps. Sensitivity drops training cards impossible for all noiseless Y=50 candidates. A restricted model without a feasible fit is omitted.
* validation.csv sums log probabilities for training, leave-one-training-player-out prediction and frozen pooled prediction on target cards. Target-only fits are descriptive. No transfer labels enter training.
* bootstrap.csv resamples complete sheets 2000 times with replacement. Percentiles summarize grid instability. The correlation row stores the bootstrap correlation in the median field. Small samples and boundary parameters call for caution.
* Compare observed.csv to predict.csv (300000 independent games per parameter vector, true scoring). Pool predictions are also the frozen target predictions.
* pairs7.py counts pairs of Yatzy hits on each training sheet. It permutes each player's hits across their own sheets, holding participation fixed. The upper tail measures clustering under exchangeability. Timing and causal responses to opponents cannot be identified from final scores.

Keep inputs, caches, intermediate probabilities and fitted results private.

## V8 — aversion to scoring a zero

A score of zero on any row, including the upper section, incurs a subjective cost c. Planned aversion subtracts c from utility throughout the Bellman recursion, influencing holds, stopping and row selection. Immediate aversion changes only the scoring choice. Holds and continuation values still use zero cost. The bonus-first objective retains strict priority. Actual points always follow ordinary scoring. A positive entry remains legal even if it is worth less than c.

The conditional experiment fixes Y=200 (pooled V7 choice) and beta=0. Only alpha and epsilon are refit at each point. At alpha=0 the beta placeholder has no effect. This isolates the scratch-cost comparison within the A/B family. Player CV refits the free parameters in each split, conditional on the preselected Y and model family. This is exploratory since those choices use the source data. The two variants use different cost grids.

Use a completed private V7 output directory with grid, raw200, cards, folds and 200.zst. Allow 12 GB extra local disk space. Use fresh output directories to avoid mixing experiments.

```sh
make -j2 v8
base=/path/to/v7-output
d=/path/to/new-v8-output
bash run8.sh "$base" "$d" 200_2_0 200_5_0 200_10_0 200_20_0 200_2_1 200_5_1
OPENBLAS_NUM_THREADS=1 python3 report8.py "$base" "$d" 200
OMP_NUM_THREADS=4 python3 sim8.py "$base" "$d" 200
./opening8 50 unused 0 0 2>"$d/open50.csv"
./opening8 200 unused 5 0 2>"$d/open200_5_0.csv"
```

Tags encode integer Y, positive integer cost and immediate flag (0 planned, 1 immediate). Opening CSV on stderr enumerates all 252 final hands and 15 row choices in the first turn under the score-based policy A, with zero-based row IDs. The last column is decision utility. At Y=50 and cost=0 this is expected final score. Do not treat the hands as equiprobable. The cache builder's utility diagnostics for the immediate model use the original planning policy.

In fits200.csv, fixed holds cost and type constant. Planned and instant select a cost separately, including zero. Free selects both. In each case held200.csv records the choices made without each player. Transfer200.csv evaluates each pooled choice on external sheets. Simulations sample the pooled fits at each fixed setting with common random numbers. openingZero is the probability of a zero on the first turn. Final cards alone cannot verify timing or mental motives.

To audit where avoided zeros go, decompress a baseline cache and an immediate-cost cache with identical Y to two separate files. Run `./switch8 baseline.bin immediate.bin 0.15 0 0.006 >switch.csv`. The last three arguments are alpha, beta and epsilon. The program checks identical holding rules on the opening turn and integrates over all dice rolls with matched policy draws. Each output row gives the unconditional probability of an opening switch from a zero to a positive score, for one hand and policy component. Group by the after column and normalize by total switched probability for destination shares.

## V9 — does a zero sting more on turn one?

Immediate V8 aversion varies with turn t as c ((15-t)/14)^gamma. The reverse control mirrors the schedule. The grid includes both directions, a constant family and zero. Only scoring decisions change. Y=200, alpha=.15, beta=0 and epsilon=.006 are fixed from earlier work. The estimand is a conditional grid maximum. No timing data enter the fit.

```sh
make -j2 v9
bash run9.sh /path/to/v7-output /path/to/v8-output /path/to/fresh-output
```

Use a machine with about 10 GB available RAM and 6 GB free local disk. The script reuses the V7 cache, cards and folds, and checks all card probabilities against the existing V7 and V8 runs at constant costs 0, 2 and 5. The V8 directory must contain grid and both immediate raw files. Keep this output private.

tables9 exports utilities for policies A and B. time9 reuses the hand distribution at each reachable state. For a selected zero only the best positive alternative can displace it as cost increases. Sort costs by turn and sum probability increments at switching points. The mask recursion sums over unobserved orders, storing only adjacent layers. Each batch supports up to 168 schedules. No reoptimization of holds occurs.

scores.csv reports train, leave-one-player-out and pooled-to-external log probabilities. folds.csv and transfer.csv show detail. sheetcv.csv refits after excluding a whole sheet. The v8 row is a fixed two-point reference. All validation is exploratory because previous analyses informed parameter and grid choices. bootstrap.csv resamples complete sheets within sample 3000 times. fractionSelected reports how often the unrestricted grid winner fell in a class. A selection frequency is not a posterior probability. In pred, rows follow simulationKeys.csv and first3 / first5 mean any zero by that turn. Each row uses 300000 games with true scoring and shared seeds.

## V10 — hierarchical player profiles

Use the same anonymized 15-column cards and two-column fold labels as V7, with training IDs 1–4 and target ID 0. Keep inputs and outputs outside the repository. Allow at least 14 GB of disk, 10 GB of memory for a few hundred cards, GCC with vector extensions, numpy, scipy and pandas.

```sh
make -j2 v10
bash run10.sh /path/to/cards /path/to/folds /path/to/new-output
```

The grid combines three Yatzy utilities (100, 200, 300), four bonus-first weights (0, .15, .30, .45), four lapse rates (.001, .003, .006, .02) and 41 immediate scratch schedules. Beta is fixed at zero. Time10 shares roll kernels across eight weight combinations, accumulates transition probabilities in double precision and uses float32 in the mask recursion. The run script checks one lane against the double-precision V9 calculation. At 41 schedules each live layer uses about 8 KiB per mask per card at peak across both layers together (roughly 4.6 GB for 267 cards).

Four independent blocks (Y, schedule, alpha, epsilon) each have a latent population centre drawn from a discrete base distribution. With probability rho for a block a player copies that component. Otherwise the player redraws from its base distribution. Conditional on the centres and sharing probabilities, the player draws are independent. Each player keeps a single profile across cards. Each rho has a uniform prior on [0,1]. Three-point Gauss–Legendre quadrature per block integrates the polynomial likelihood exactly for four players and one prospective new player, up to numerical precision. The kernel is reversible with respect to the base distribution. The pooled and independent references fix every rho at 1 and 0 respectively. A separate empirical Bayes check maximizes marginal likelihood on a grid for one common rho.

* joint uses uniform mass per candidate within each block. locked fixes the V9 nuisance values. constant allows only time-invariant costs. skeptical gives equal mass to zero, constant positive, and declining families. All scenarios use the same cards.
* ml.csv reports point estimates. posterior.csv and summary.csv distinguish the shared centre, a new player, P1–P4 hierarchical fits and I1–I4 independent fits. Quantiles concern opening cost. A posterior mean trajectory averages curves pointwise. It need not equal a curve evaluated at mean parameters.
* cv.csv scores entire held-out sheets and entire held-out players using log evidence differences. EB reselects its common rho on each training fold. transfer.csv sums one-card predictive log probabilities without learning from target cards. Repeated external players are not treated as identifiable in that diagnostic.
* predictions.csv averages 4000 simulations per grid point with posterior weights and common seeds. first3 and first5 count games with any zero by that turn. Only final cards inform the fit. Prior and grid choices were informed by earlier exploration, so validation is exploratory. Small numbers of players limit population inference.
