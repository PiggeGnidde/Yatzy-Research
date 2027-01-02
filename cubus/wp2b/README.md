# WP2b · Can Alice evolve a timer?

Alice receives a reset at each personal landing and a pulse every 250 ms. She gets no face, elapsed time, other dice, move schedule or roll labels. Her task is to indicate whether movement will resume during the next tick. **We supplied a frequency reference and reset. The circuit evolved how to use them.**

With a global roll every two seconds, the first evolved circuit outputs `33333332` three times over the 24 possible ticks. A two means a high chance of moving. The first, second and third possible rolls fall at ticks 8, 16 and 24. Across seeds, 18 circuits developed state cycles of length eight and two of length sixteen. All 20 assigned more than 1% probability exactly at these three opportunities within the observed horizon. This is a synchronized timer. The number of opportunities and the two-second rhythm were absent from the genome specification.

With variable pauses, a short delay wins. For seed 1 the alarm labels are 2, 0, 1, 3, 3, … with respective fitted probabilities 0.012%, 0.42%, 2.14% and 5.83%. Twelve of 20 initially blank lineages reached a fixed state after three pulses, seven after four and one after seven. Such a timer detects a refractory interval. It does not report elapsed seconds.

## Held-out log loss reduction in bits per personal wait

Each number is relative to the constant per-tick hazard estimated on training data. Medians use 20 optimizer seeds on the same histories. They measure search variability, not 20 independent worlds.

| World and starting genes | Best of 32 before selection | Generation 350 | Elapsed-time reference |
|---|---:|---:|---:|
| WP1 mixed, random | 0.13582 | 0.15821 | 0.19653 |
| WP1 mixed, all zero | 0 | 0.15821 | 0.19653 |
| Two-second cadence, random | 1.36984 | 3.61672 | 3.76653 |
| Memoryless geometric waits, random | −0.000012 | −0.000026 | −0.000115 |

The random starting populations already contain useful delays. Blank initialization controls for this. A separate retraining on independent geometric waits with matching training mean gives no positive gains after selection. The reference fits each elapsed tick separately, pooling ages from 80 ticks onward. It is an empirical comparator. The clockless, recalibrated circuit is equivalent to the constant baseline. The frozen score instead stops pulses while retaining the original calibration, so large penalties are expected.

## Experiment

Use Python 3, NumPy and g++ with C++17. Extract the event stream per the WP1 README, then run from this directory.

```sh
python3 run.py
```

Games 1–20,000 train the controller and calibrate its output on 594,293 intervals. Games 20,001–30,000 test it on 296,998. This is a new split of the original WP1 stream, whose aggregate properties were already known. Waits are rounded to the closest tick with a one-tick floor. The geometric control uses the same interval counts. 

Seven binary registers feed 24 feed-forward two-input truth tables. The last nine taps give the seven next-state bits and two output bits. Every tick starts from the current state and emits a label before the update. The evaluator maps each label to a hazard using (moves + 0.5)/(ticks + 1) from training alone. This calibration, the oscillator, reset and the evolutionary search are outside the seven registers. There is no built-in increment instruction. Each generation keeps the best of 32 circuits and mutates one to five genes in each of 31 offspring sampled from the top eight. Fitness minimizes the sum of binary log losses across training ticks. Since every wait starts at state zero, computing fitness via per-age counts is exact.

Outputs include scores.csv, the first evolved circuit's forecast traces in alarms.csv and text genotype files (*.net). Each network row stores seed, generation, transient length, cycle length, four fitted probabilities, 24 triples (input a, input b, truth table), then nine taps. The truth-table bit index is a+2b. run.py independently replays the C++ genotypes and checks the timing on all final equal-cadence runs. summary.txt records console output.

## Does it keep ticking past the last throw?

Run `python3 periods.py` for a separate, exploratory stress test, starting from all-zero genes. We retrain each population with the same throw sequence at a new spacing L from 2 to 16 ticks. Fitness sees at most three intervals between landings. Count a hit only if the calibrated probability exceeds 1% at every multiple of L and nowhere else. We then deliberately withhold the reset for 30 intervals, well beyond training support. This tests sustained periodic output without claiming such waits occur in the game. A longer internal state cycle may produce a shorter output period.

[Results](periods.csv) show that for L=8, 12 of 20 blank starts succeeded over both horizons, compared with 20 of 20 random starts over the first three intervals in the original experiment. At L=7, 20 of 20 blank starts succeeded over both horizons. At L=16 only 3 of 20 did. For L=2 all 20 passed on the first three intervals but only 14 kept the rhythm over 30. A good short-horizon prediction need not imply a persistent clock. The same seeds recur across spacings. Search budget and representation can affect the outcome.
