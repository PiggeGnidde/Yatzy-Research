# WP4i–j · Knowledge for descendants

Run `python3 experiment.py` with NumPy to regenerate the five CSVs. These synthetic models test assumptions. No human learning data or WP1 observations enter the simulations.

## WP4i · Billion Second Hypothesis

One generation can represent a billion seconds, about 31.7 years. The model uses generations as units. An agent acquires k out of 100 interchangeable facts with no immediate payoff. The cost in reward units is 0.001k + 0.00002k². With probability q one topic is queried uniformly later. Learning that topic earns one unit if available. The recipient is the learner with probability 1−m, otherwise a descendant after D transmissions, uniform on 1 to H. Each transmission succeeds independently with probability s. Descendant reward is weighted by w. No one sees the realized query, beneficiary or delay before paying.

Expected net utility is q k/100 × (1−m + m w E[s^D]) minus cost. We enumerate all k. The distribution is assumed known for this benchmark. [Portfolio](portfolio.csv) checks each optimum against 200,000 simulated futures. In the baseline q=.5, m=.8, H=20, s=.96, w=1. The optimum is 67. Extending H to 100 lowers it to 24. Raising s to .999 at H=100 gives 95.

If even the distribution is unknown, the answer depends on the decision criterion. For the eight deliberately chosen scenarios, [robust](robust.csv) gives k=0 for maximum worst-case net utility, 44 for maximum mean utility under equal weights and 66 for minimum worst-case regret relative to each scenario's optimum. The absolute numbers depend on price, scenario set and payoffs.

## WP4j · Grandfather Learning Protocol

Each lineage has 24 fixed context-to-face conventions. In each context the common answer (coded zero) is right with probability .75. Otherwise one of the five other faces is correct. The founders know everything. Every generation receives the previous generation's reconstruction. Eight slots store exact associations. Unavailable answers are reconstructed as the common face. Once lost, exceptions cannot be rediscovered. Default facts therefore survive behaviorally even without storage.

A fact bids uniform noise on [0,1) plus a heritable coefficient times a mismatch flag. The eight highest bids win. The flag is supplied. Only its priority evolves. For each of 20 seeds, 12 coefficients start at zero. Each generation's top four by mean accuracy after three transfers on 96 new lineages reproduce with elitism, Gaussian mutation SD .15 and clipping to ±1. After 15 rounds all winners favored mismatches ([genes](genes.csv)). Freeze these coefficients and test on 500 new lineages per winner with paired randomness across arms.

First-generation slots capture 96.50% of exceptions and 12.38% of default facts. After ten generations, 71.39% of exceptions remain with one copy per slot, compared with zero observed under random slot allocation. Selection rewards accuracy and default answers are recoverable for free. This makes exceptions valuable. We cannot conclude that surprise itself is rewarding.

| Protocol | Exception recall after 100 transfers | Stress case |
|---|---:|---:|
| Passive, compare lesson to default | 4.57% | 4.57% |
| Explicitly guess the default then see answer | 4.57% | 3.84% |
| Guess, wait, see answer | 4.57% | 1.35% |
| Same plus teaching rehearsal | 87.79% | 23.61% |
| Matched private rehearsal | 87.79% | 23.61% |

In [retention](retention.csv), the first three protocols have identical information and update equations. A delay on its own has no cognitive effect by construction. A slot fails with probability .03. Teaching is modeled solely as a second independent reinforcement, reducing loss to .03². This gives it an extra resource. Identical private practice has precisely the same benefit. No social advantage is inferred. Correlated errors would weaken redundancy.

In [stress](stress.csv), guesses use a wrong alternative 1% of the time. Each of three delay ticks independently detaches the mismatch tag with probability .005. Passive comparison uses a clean reference except in passive_noisy, which matches active guessing. These are imposed mechanisms, not evidence that waiting hurts people.

accuracy includes defaults. exception_recall pools originally exceptional facts. slot columns measure storage before loss by original fact type. descriptive_se summarizes variation in lineage accuracy conditional on the fitted coefficients and does not include uncertainty from evolutionary search.
