# WP1b,c · Memory and clock errors

Run `python3 sweep.py` with NumPy and the decompressed `../wp1/events` stream. Both CSVs are regenerated. The simulator uses WP1 mixed pauses (2/5/20 seconds in expectation, lognormal noise with log standard deviation 0.45, seed 42). We evaluated the final 20,000 games, 594,487 personal landings. This is a subset of WP1, not a fresh independent replication.

At 512 personal landings per life (1,161 blocks) the hand-designed champion tracker identifies the side with the longest average rest in 56.4% of lives. The six small saturating counters with 16 digital bits hit 39.4%. More bits alone need not help if a different algorithm uses them poorly. Random guessing scores 16.7%.

| Design | Digital bits | Highest face correctly identified | Shuffled control |
|---|---:|---:|---:|
| Last | 4 | 23.4% | 15.4% |
| Champion | 8 | 56.4% | 16.8% |
| Six 2-bit scores | 16 | 39.4% | 16.6% |
| Six 4-bit scores | 28 | 58.7% | 16.2% |
| Small adaptive | 32 | 51.2% | 16.2% |
| Six 5-bit scores | 34 | 66.4% | 17.4% |
| Adaptive WP1 v1.1 | 63 | 84.0% | 18.0% |
| Six 10-bit scores | 64 | 86.1% | 17.6% |

## What counts as a bit?

We count persistent digital state only. The actuator-free models ignore combinational logic, clock source and wiring. There are two sensor contracts. Comparisons across contracts do not establish minimal memory.

* The fixed-threshold designs receive an externally timed expiry at 3.5 s, a choice informed by WP1. We count its latch as one bit. This hides analog timing complexity. A resettable 4 Hz oscillator with a saturating 4-bit counter to 14 could replace that latch for three additional bits. Last and Champion sample the face directly just before motion onset. If it is unavailable then, add another three bits. Last remembers the latest face with a long wait in three bits (including an unknown code). Champion adds a four-bit confidence counter. If confidence is zero, the next long wait installs its face. On each observation of the incumbent we add one for a long wait or subtract one otherwise, clipping to [0,15]. The incumbent remains the guess at zero confidence until replaced.
* The other fixed-threshold models store the face in three bits and count ±1 per observed face according to expiry, with six signed saturating registers of width shown under architecture. No rescaling. Two-bit scores cannot represent a strict six-way ordering.
* The adaptive designs count elapsed time themselves given an oscillator. Both round and saturate the tick count and store the face in three bits. Each updates the observed score and the shared threshold by the sign of ticks minus threshold. WP1 uses 4 Hz, six timer bits, six threshold bits and six 8-bit signed scores. Small uses 1 Hz, three timer bits, two threshold bits capped at 3, six 4-bit signed scores. At magnitude 127 or 7 respectively, halve all scores toward zero. We supply the algorithms, including this compression rule.

## Clock quality

Only the 63-bit adaptive design is used in clock.csv. Multiply each rest time by a lognormal frequency gain with mean one and coefficient of variation cv before quantization. The column drift denotes a fixed individual calibration error, constant over a life. Jitter draws a fresh gain per wait. We reuse the same standard normal draws across CVs within each block size and error model.

| CV | Fixed gain per life | New gain per wait |
|---|---:|---:|
| 0 | 84.0% | 84.0% |
| 0.5 | 84.2% | 78.3% |
| 1 | 83.5% | 69.8% |
| 2 | 81.3% | 59.4% |
| 3 | 80.0% | 55.8% |

These are top-face scores at N=512. A stable but inaccurate clock preserves ordering before quantization. Random timing errors can reverse the order. The larger CVs are stress tests.

## Scoring and controls

We reset digital state on disjoint blocks of N landings, discarding the remainder. Different N reuse the same observations. Arms share the same timelines. No game boundary signal reaches the learners. The shuffled control permutes all face labels across observations, breaking their connection to timing. The no-clock control reports zero duration for every wait. The simulator has no learner feedback and the evaluator alone knows which side is six.

top6 awards equal fractional credit for ties at the maximum (1/6 for an unknown incumbent). pair6over1 gives half credit for ties. strict_order requires all six strictly ordered. Blank columns are undefined for a single champion. rough_se_top6 is the standard deviation of block credits divided by the square root of block count. Adjacent blocks can share games, so this is a descriptive scale rather than a calibrated confidence interval.
