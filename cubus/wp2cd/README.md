# WP2c/d · Can a blind die find the calendar?

Run `OPENBLAS_NUM_THREADS=1 python infer.py` with NumPy and SciPy from this directory after extracting `events` in `../wp1`. See [the recorded run](results.txt). Only the simulator reads throw labels. Both analyses see a single stream of 891,291 waits between Alice's own landings, rounded to quarter seconds and capped at 63 ticks. Neither uses her face. These are offline inference experiments without the WP1 memory limit. They reuse WP1 data. The split is exploratory, not a fresh preregistered replication.

## What the timer alone reveals

With identical 2 s pauses, every observation was 8, 16 or 24 ticks. Dividing by the greatest common divisor suggests a longest observed wait of three basic intervals. Concluding a three-throw limit requires extra assumptions. For example, an unobserved faster basic clock or rarer longer waits could change the answer.

With the variable WP1 pauses, mark every saturated clock reading. Scan lags 1 through 80 in the first half, estimating the frequency of two marks a given lag apart divided by the squared overall mark frequency. The peak is at 30 personal landings. In the second half the peak is at 29. At the selected lag of 30, pairs occur 2.50 times as often as under independence, and at 60 the factor is 1.81. A permutation of the second half gives 1.09 and 1.05. Shuffling preserves every wait and removes their order. The broad recurrence suggests a cycle around 30 personal landings. It does not label rounds.

## What a calibrated observer can infer

Suppose an observer knows the three lognormal pause laws (means 2, 5 and 20 s, log standard deviation 0.45), their roles, independence, and that Alice participates at every round start. For a candidate limit K, a personal gap spans either

- 1 to K−1 short intervals ending in another personal throw within a round, or
- 0 to K−1 short intervals followed by one round or game transition.

Numerical convolution gives 3K−1 quantized templates. Fit their nonnegative mixture weights by multinomial maximum likelihood. Minimize deviance plus (3K−2) log N across K from 1 to 7. The penalty is a heuristic since the gaps are dependent and weights can hit zero. The effective count of rounds per game is the total fitted fraction of round and game transitions divided by the fraction of game transitions. This assumes one game transition per game and treats it as a round ending too.

Both halves select K=3. They estimate 14.24 and 15.23 rounds per game, with 14.94 in the pooled data. This estimates a mean. A constant 15 rounds does not follow from a mean near 15. Shuffling leaves the entire mixture calculation unchanged.

Misspecifying just the short mean as 1.9 or 2.1 s still selects K=3 but shifts the pooled ratio to 16.59 or 10.74. Both fits have much higher deviance. Even with correct calibration, forcing K=5 gives 13.04. A clock reveals structure, but the interpretation depends strongly on the model.
