# WP4 · The evolution of apparently useless knowledge

**Can Alice pay for a mathematical answer on her last day when nobody will ever use it?** Yes, if special-case decision rules cost more than they save. When the rule is free, she abstains. The simulated preference can persist as a side effect of a generally useful strategy. We did not show that the useless act itself improves survival.

## The Little Bengt test

A novel parity observation reveals exactly one bit. With a future query drawn uniformly from seven possible masks, it improves predicted accuracy by 1/7. The agent learns how much to bid from zero. Each row below conditions on being offered a novel observation. Prices are equally spaced and uniform. Repeats and noise are separate offers.

| Architecture | Self | Only a pupil benefits | Nobody benefits on last day | Permanently irrelevant mathematics |
|---|---:|---:|---:|---:|
| Separate vetoes, free | 46.7% | 46.7% | 0% | 0% |
| Separate vetoes, 0.001 each | 40% | 40% | 40% | 40% |
| One shared veto, 0.001 | 46.7% | 46.7% | 0% | 0% |

The first two rows use evolutionary search checked by enumeration. The last row is an analytic control. The graph varies rarity with no unrelated math offers, 5% pupil opportunities and one optional veto. Its vertical axis is in units of one correct prediction. [Source](chart.py) uses NumPy and Matplotlib.

![Break-even cost of suppressing isolated last-day purchases](veto.svg)

## Ten questions

| WP | What was tested | Finding |
|---|---|---|
| [4a](../wp4abh/) | Can external selection make knowledge valuable internally? | Positive bids for informative offers emerge. A bid is a proxy for motivation. |
| [4b](../wp4abh/) | Does an unknown future use suffice? | Yes for a uniform future query. Never for a query known to be unrelated. |
| [4c](../wp4abh/) | Does interest transfer to useless mathematics? | Yes with shared policies, sensitive to the cost of exceptions. |
| [4d](../wp4de/) | Can the community sustain researchers? | The first pays at population 11 under the assumed productivity and sharing. |
| [4e](../wp4de/windows.csv) | Can accumulated knowledge accelerate progress? | Temporarily for compound forecasts when the combination rule is supplied. |
| [4f](../wp4fg/) | Can Alice transmit a predictive law? | A 38-bit probability table plus one optional interpretation bit. |
| [4g](../wp4fg/results.txt) | Does calling it a creator improve compression? | No. Both interpretations give identical predictions by design. |
| [4h](../wp4abh/gate.csv) | Is knowledge still bought on the last day? | It depends on the price of changing behaviour and how often the exception occurs. |
| [4i](../wp4ij/portfolio.csv) | How many facts should we learn for an unknown future? | 67/100 at baseline, 0–100 across chosen scenarios. |
| [4j](../wp4ij/) | Does guessing, waiting or teaching help memory? | Unexpected answers win scarce slots. Extra reinforcement helps equally under teaching and private rehearsal. |

## Reproduction and scope

These are separate experiments. WP4f/g directly replay WP1. WP4d/e use probabilities calibrated in WP3h. The other models use synthetic data. None measure human cognition. Each folder includes method, assumptions, controls and reproducible outputs. From this directory use Python 3, NumPy and SciPy, plus Matplotlib for the graph.

```sh
set -eu
(cd ../wp1 && unzip -o Cubus-WP1.zip events)
(cd ../wp4abh && python3 bengt.py > summary.txt && python3 gate.py)
(cd ../wp4de && python3 experiment.py)
(cd ../wp4fg && OPENBLAS_NUM_THREADS=1 python3 experiment.py > results.txt)
(cd ../wp4ij && python3 experiment.py)
python3 chart.py
```
