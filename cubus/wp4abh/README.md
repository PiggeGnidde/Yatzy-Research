# WP4a,b,c,h · Would Little Bengt still ask on the last day?

**A costly question can survive selection even when the answer will never be used.** In this model, the reason is that suppressing a generally useful behaviour in a special situation can cost more than it saves. When suppression is free, a known, costly, useless question disappears. This is a behavioural result about a deliberately restricted architecture.

## A small mathematics lab

In a fresh episode the hidden law is the parity of the bitwise intersection of a uniformly random three-bit secret and a query mask. Alice knows the answer at mask 1. She can pay to see the answer at mask 2. Knowing both gives the answer at mask 3 by XOR. We supply the rule family, the ability to transfer facts and a correct Bayesian predictor. She has no direct reward for asking.

With a future test uniform over masks 1 through 7, her accuracy rises from 4/7 to 5/7. The new observation gives one bit about the secret and is worth 1/7 of a correct prediction in expectation. The simulator checks this by summing over all eight secrets. When the test always asks mask 2, the gain is 1/2. When it only asks masks 4 through 7, it is zero despite learning the same bit. The test is hidden at decision time.

## What evolves

Each offer is equally likely to be the independent row, a repeat of mask 1 or independent white noise. The sensory front end already distinguishes those types. Bids begin at zero in all 40 genomes. A genome assigns a willingness to pay from 0 to 30 cents to each type. It may veto all purchases for each of three special contexts with separate switches. The agent sees the context. A price is sampled uniformly from 0.5, 1.5, …, 29.5 cents. One correct answer is worth 100 cents.

| Context | Frequency | External benefit of a fresh row |
|---|---:|---:|
| Future test for Alice | 80% | 1/7 |
| Pure mathematical exercise, permanently excluded from tests | 10% | 0 |
| Final day, only a pupil will use the answer | 5% | 1/14 |
| Final day, nobody can use the answer | 5% | 0 |

All frequencies are design choices. The pupil's benefit is weighted by one half. The price always reduces an external resource budget including on the last day, for example time that could be spent supporting kin. One switch costs a fixed tax per offer when installed, even when inactive. The shared agent cannot act on context. The gated agent can suppress purchases but cannot set separate prices. This restriction also explains why the pupil-only rate can equal the self rate. An unrestricted pupil-specific bid would be 7 cents.

Each of 24 seeds runs 120 rounds of selection on exact expected benefit minus payments and installed costs. The top eight reproduce with a single mutation per offspring and one preserved elite. We verify against enumeration over 31 bids and all switch patterns. Zero bids for noise and repeats are always optimal. Thus these are optimizer runs, not independent samples of human behaviour. There is no separate intrinsic reward circuit to observe. A bid for learnable structure is our operational proxy. The existence of such a feature is supplied. Its weight is selected.

## Results

[Summary](summary.txt) and [all genomes](evolution.csv) give rates conditional on a fresh row, not all opportunities. A 14-cent bid buys 14 of 30 equally likely prices. With costless vetoes all 24 runs buy on 46.67% of self and pupil opportunities and zero isolated last days. Zero veto costs do not mean zero question prices. When tested only on unrelated queries the bid vanishes. At a fixed 0.001 per veto per offer, all 24 runs prefer the same 12-cent bid in all contexts. Thus they pay on 40% of isolated last days and 40% of permanently irrelevant math offers. Noisy and repeated offers get no money. If a day never occurs during selection, its veto can drift neutrally. Those extrapolations do not measure an evolved preference for terminal knowledge.

## The stronger control

[Frontier](frontier.csv) changes last-day prevalence and per-switch costs. [One shared veto](gate.csv) instead lets a single switch suppress both classes with zero use. For the main mixture that switch pays for itself up to 0.00136349 per offer. At 0.001 it restores zero useless purchases. The original 40% finding depends on the price and coding of exceptions.

With no unrelated math offers and a terminal opportunity only once in 20,000, the break-even cost falls to 0.00000054444 per offer. Above this, a shared 14-cent bid persists even on a known final day. This is an illustrative frequency, not an estimate of lifespans. If paying just before death also has zero external opportunity cost, the veto has zero external value. Neutral persistence and positive selection for a terminal act are different. In gate.csv the vetoed rate on the last day is always zero. The last column gives the rate in productive contexts when the veto is installed.

## Run

With Python 3 and NumPy, run in this directory.

```sh
python3 bengt.py > summary.txt
python3 gate.py
```

These synthetic experiments share the six-sided project's questions but do not replay dice. They test one mechanism for generalizing curiosity. They do not measure subjective pleasure, intent or a human survival advantage.
