# WP3h · Little Bengt and the price of one more observation

Can selection make an agent pay to investigate a source with learnable structure? This is a synthetic active-sensing task inspired by the dice. We supply the option to investigate, a summary of prior observations and an objective. We assign no bonus for novelty or information. Only the choice of whether and where to look evolves.

## Game

A scene has three shuffled panels. Each panel offers 12 free binary observations in context A. The agent sees the count of ones for each. It may pay to see **one** observation in context B on **one** panel. A later forecast for each panel in B scores one point per correct answer.

- Constant. A fair bit is fixed across all readings on this panel.
- Structured. Independently for A and B, choose one of two biases with equal probability. Keep the chosen B bias for both probe and forecast, drawing independent outcomes. The probabilities 0.36214 and 0.73419 come from the frequency of resting over three seconds after a one or six in the first 10,000 mixed WP1 games. The agent never sees which bias was chosen.
- Noise. Independent fair bits.

The default learner forecasts the A majority (random tie) and copies the extra B sample if purchased. The expected benefit can be positive because the two B outcomes share a bias. Only the count histogram helps identify which panel has learnable B structure. In the reset control, draw a new structured bias after the probe. Its population mean still exceeds 0.5. Removing persistence need not remove all gain against a weak default.

## Selection and tests

One shared 13-entry integer table assigns a bid to each possible count. Highest positive bid wins, with leftmost ties. No positive bid means no purchase. Every genome starts at zero. Over 80 generations keep the best of 20 and fill the remaining population by changing one entry of a random top-five genome. Each of 20 seeds uses its own fixed 100,000 training scenes. Grouping by count triples preserves total reward exactly. The same fresh 100,000 test scenes are used for every seed within each test. The unit of net gain is additional correct forecasts per three-panel scene minus price, relative to skipping. These are exploratory parameter choices.

At a cost of 0.03 points the standard lineages chose structure 40.95%, noise 27.93%, constant 0% and abstention 31.12%. The structured panel accounts for 59.46% of purchases. Test net gain averaged +0.02116. Buying the most variable panel gave −0.01121. Holding the genomes fixed but redrawing the hidden B bias between probe and forecast gave −0.00609. At training price 0.15 no lineage purchased. See [scores](scores.csv) and [summary](summary.txt).

In a second experiment an explicit bit says whether any forecasts will be scored. A genome has a separate table for each flag. Train on both versions of every scene. The mean buy rate is 70.39% when useful and zero on the known last day ([results](last_day.csv)). Skipping dominates on the last day and is the initial policy. This is a control for instrumental exploration, not a demonstration that intrinsic curiosity cannot evolve.

## Is the extra observation compensating for a poor prior?

The [Bayes check](bayes.py) sums over all six panel orders and 13³ count triples. For each panel it constructs joint masses for probe and future outcome. Without a probe, maximize the marginal correct prediction mass. With a probe, maximize separately for each observed bit then sum. The calculation restricts updates to the probed panel. In principle a probe could also inform the identities of the other panels. The reported optimum applies under this restriction. We also evaluate the supplied copying rule and re-evolve bids with exact expected Bayes payoffs for 20 seeds per price. Only the simulator and this benchmark know the distributions.

| Bias pair | Price | Optimal net gain | Evolved net gain | Probe rate |
|---|---:|---:|---:|---:|
| Original | .01 | .00819 | .00778 | 96.69% |
| Original | .03 | .000032 | 0 | 0% |
| Balanced | .01 | .03849 | .03792 | 99.88% |
| Balanced | .03 | .01849 | .01757 | 88.96% |
| Balanced | .05 | .00356 | .00269 | 51.60% |

The balanced pair centers the original gap on 0.5. This keeps the difference of the biases fixed while changing their entropy and the preview distribution too. The unbalanced prior often already gives the same hard prediction after either observation. Information can have positive mutual information but negligible value for this decision. A large fraction of the original benefit depends on how forecasting works. The last three lines of each output file use fresh optimization, while the first two evaluate the original standard lineages without retraining.

## Reproduce

Extract the WP1 events, then run in this directory with NumPy and Python 3.

```sh
python3 curiosity.py > summary.txt
python3 bayes.py > bayes.txt
python3 bayes.py --balanced > balanced.txt
```

[Original biases](bayes.txt) · [Balanced biases](balanced.txt)
