# WP4d–e · Funding research and accumulating knowledge

Two synthetic tests use the probabilities 0.36214 and 0.73419 from [WP3h](../wp3h/). They share those two numbers, not an evolving population or a simulated game. Run `python3 experiment.py` here with NumPy and SciPy.

## WP4d · Can research pay for its own food?

Each day a fair hidden bit selects one probability. Each of k researchers takes four independent Bernoulli observations of that bias, producing no food. Their combined count determines a common forecast by maximizing posterior probability of the **next observation**. Each remaining worker forecasts an independent draw from the same bias and earns one food unit if right. Feedback arrives after work. Pool all food equally. Without information the best forecast is 1. Its success probability is 0.548165.

We supply the roles, sharing, priors and inference algorithm. Only headcount evolves. In each of 256 independent lineages beginning at zero, compare the current k with a ±1 mutation clipped to 0…min(20,N) on independent 200-day samples per candidate. Keep the higher total, retaining incumbents at ties. Repeat 40 times. The sampler uses exact daily food distributions and preserves dependence through the common signal. Separately compute the exact optimum over all staffing levels, with no search cap, and evaluate selected allocations analytically. With a hypothetical consumption of 0.55 the reported fraction meeting this floor uses expected food, assuming storage across days. No extinction dynamics are modeled.

| Population | Optimal k | Expected food per capita | Fraction selecting k > 0 |
|---:|---:|---:|---:|
| 5 | 0 | .5482 | .012 |
| 10 | 0 | .5482 | .484 |
| 20 | 1 | .5783 | .965 |
| 50 | 3 | .6163 | 1 |
| 100 | 4 | .6391 | 1 |

A single researcher raises each worker's expected yield to 0.608727. The condition (N−1) × 0.608727 > N × 0.548165 first holds at N=11. At N=10 food differs by only 0.00031 per capita, so observing researchers is poor evidence of a benefit. At N=20 optimal k drops to zero with no sharing, a fresh hidden bit before production, or only one probe per researcher. Independent half-probability delivery to each worker cuts the gain to 0.00136. Under reset the learned rule still assumes persistence. A controller aware of reset could discard the forecast. **Equal-skill rotation gives exactly the same yield as permanent employment.** A research job can pay without creating a permanent specialist class. [Economy](economy.csv) · [Staffing distributions](staff.csv)

## WP4e · Does the rate of discovery grow?

Each of 4,000 worlds has 48 independent fair hidden bits, fixed for 200 generations. At every generation five uniformly selected laws with replacement produce one noisy reading each. The two biases above determine its likelihood. An archive adds log likelihood ratios. In paired controls the same observations arrive but each law's record has a 10% independent chance of erasure per generation, or the whole archive resets. No additional observations are awarded for progress.

Score the inferred **hidden bits**, not the noisy outcomes, with random ties. Also score predictions of parity (XOR) for every unordered pair or triple of distinct laws, without direct composite samples. The combination rule is supplied. For each law let a be +1 if right, −1 if wrong and zero if unknown. Expected correctness for a tuple is (1 + product of a)/2. The code sums these products using power sums. If the true composite is instead an independent fair bit, expected performance is exactly 50%. 

| Full archive | Gain 0–10 | Gain 10–20 | Gain 30–40 | Gain 190–200 |
|---|---:|---:|---:|---:|
| Single, percentage points | 13.27 | 6.99 | 3.44 | 0.45 |
| Pair | 3.46 | 4.72 | 3.64 | 0.83 |
| Triple | 0.89 | 2.40 | 2.88 | 1.14 |

Elementary gains shrink while composite gains initially rise. For pairs the 30–40 minus 0–10 contrast is only +0.17 percentage points (approximate paired Monte Carlo 95% interval −0.01 to +0.36). The exploratory adjacent windows show a larger early rise, +1.26 points. With 10% erasure the first two gains fall from 1.68 to 0.65 points. Triples and adjacent comparisons were added after seeing the pair comparison. These simulations illustrate temporary acceleration in a compositional performance metric. They establish neither that agents invent the rule nor that research productivity grows indefinitely. [Full trajectories](culture.csv) · [Exploratory windows and Monte Carlo errors in fractions](windows.csv)
