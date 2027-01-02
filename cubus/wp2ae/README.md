# WP1d, WP2a and WP2e · What can Alice sense?

Run `python3 study.py` with NumPy after extracting ../wp1/events. The first 15,000 games train the estimators, 5,000 select the sensors and the last 10,000 test them. After selection we refit counts on the first 20,000. These experiments use offline histograms with 0.5 pseudocounts per outcome and no memory constraint. They reuse WP1 rolls and draw a fresh set of pauses. The mixed world uses independent lognormal pauses (log SD 0.45) with means 2, 5 and 20 seconds for a reroll, new round and new game, respectively.

## WP1d · How much does rest tell us about the face?

[Estimates](information.csv) compare log losses for the landing face given the subsequent wait and for the marginal face distribution. Both models learn from counts. The gain estimates mutual information for a quantized clock, in bits per landing. It is neither the capacity of an optimized channel nor information about the identity of the player. A worse fitted model can give a slightly negative gain under the permutation control. True mutual information is nonnegative.

The 4 Hz clock rounded to the closest tick and capped at 63 gives 0.06168 bits with mixed pauses, 0.04466 with identically distributed noisy pauses and 0.07241 with equal pauses. In the last case the clock tells us exactly how many global rolls Alice missed. The 2/5/20 pattern can also reveal whether the round ended. The no-clock control reports the same symbol every time.

## WP2a · Sensor choice without protocol labels

Draw one candidate probe uniformly from 0 to 8 seconds in quarter-second steps after each landing. Query only if still resting then. This samples 153,365 test probes and never looks ahead when choosing the time. The target is a movement within the next second. Its label comes from Alice's next motion. Even the no-timer model is externally prompted. The question and the features are supplied, not evolved.

- F is the face, treated as a categorical label.
- T is elapsed quarter seconds.
- V counts earlier detected rolls of other dice during this rest, capped at two. Each intervening throw generates one pulse with probability 0.9. Independent false pulses arrive at 0.05 per second.
- R is an independent six-state nuisance sensor.

We evaluate all 16 subsets. [Validation](selection.csv) selects FTV without R. It saves 0.04587 bits per test probe over the constant forecast and 0.01626 over FT. [Paired comparisons](paired.csv) use the same test queries. These are log-loss differences per probe. WP2b instead scores all successive hazards per whole wait.

## WP2e · Counting unseen rolls

At the next movement, predict how many global throws Alice skipped (0, 1 or 2). Here an external evaluator trains a supervised decoder with simulator labels. This measures what can be recovered, not whether Alice invented the notion of a throw. V counts up to three pulses over the full wait, excluding her own motion. The repeated-pulse model assumes one possible signal per global cast regardless of the number of dice in motion. Noise-only counts may still weakly resolve clipped or quantized times.

[Results](vibration.csv) show 78.73% accuracy with time alone and 87.69% with 90% detection plus 0.05 false alarms/s. The latter saves 0.2620 bits per wait. A perfect sensor gives the skipped count exactly by construction.

All interval columns use a normal approximation with the game as cluster, conditional on the fitted models and sensor choice. They quantify test variation, not uncertainty in the timing model, training or choice of hypotheses.
