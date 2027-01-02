# WP3d–e · Detecting selection, not identifying a creator

Run `bash run.sh` here with GCC, OpenMP, NumPy and SciPy. It uses the WP1 optimizer, writing intermediate game histories in a temporary directory. We simulate 12,000 fresh games for each of five controllers. Every scoring choice follows Bellman. At each available hold decision we replace its choice with an independent uniform 5-bit mask with probability 0, 1, 5, 20 or 100%. A random mask can agree with the optimal action. [Counts](counts.txt) lists the optimal value and replacements changing the kept multiset out of eligible decisions. These synthetic lapses are not fitted to any human.

Alice observes her own landing face and a quarter-second timer (rounded, clipped at 63) with mixed pauses from WP1. She receives no scorecard or game boundaries. An external evaluator supplies labels for training. From the first 3,000 optimal games it learns a sign per face from above/below average rest. On this run the low three faces are negative and high three positive. Within each N-landing block the score is minus the empirical covariance of sign and elapsed ticks. High scores indicate weakened selection. This is one simple classifier, not an optimal test.

## WP3d · Which models differ?

Use the next 3,000 games per controller to place a threshold halfway between mean scores for a named alternative and Bellman. Test disjoint blocks in the last 6,000 games (boundary games can span blocks). [Balanced accuracy](classification.csv) gives equal weight to the two controllers. At 512 landings the random hold controller is distinguishable with 98.99% balanced accuracy. The face-permuted null has similar results. A 5% replacement rate is much harder at 54.37%. The additional nominal 5% test uses only null calibration. Its empirical false positive rate can exceed 5%.

A mechanistic rule that maps state to the exact same actions generates exactly the same observations as an external agent following those rules. The same_law control explicitly copies the stream and must score 50% in balanced classification. This is an identifiability argument, not independent evidence about consciousness. Rejecting random selection cannot establish external agency.

## WP3e · Did the behaviour change?

Each synthetic test history resamples 16 blocks of 256 landings with replacement, eight before and eight after a possible switch. Search candidate splits 4 through 12 for the maximum increase in the mean block score. Threshold at the empirical 95th percentile of 5,000 null calibration histories. For each alternative draw 5,000 histories from held-out block banks. These are bootstrap simulations with overlapping content, not independent new games. This is offline scanning for a known direction. See [raw](switch.csv) and [midrank](rank_scan.csv) results.

Random holds give 100% detection, with 95.48% of raw scans localizing within one block. The 20% controller gives 22.94% detection versus 5.72% under no change. Slowing the reported clock by multiplying already quantized readings by 0.8 and rounding again gives 26.18% alarms with unchanged behaviour. Replacing elapsed ticks with within-block normalized midranks reduces that to 6.64% versus a rank null of 7.38%. Rounding can introduce ties. The rank test was added after observing this failure mode. Its benefit needs replication for other timing changes.
