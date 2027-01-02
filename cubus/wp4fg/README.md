# WP4f/g · What can Alice teach about her creator?

Run `OPENBLAS_NUM_THREADS=1 python3 experiment.py` with NumPy here after extracting `events` under `../wp1`. See [results](results.txt). We use WP1's 30,000 simulated Bellman games with fresh mixed-pause noise, splitting by game at 20,000. The teacher gets 594,293 observations and the test stream contains 296,998. There is no 63-bit limit on search. The observer sees an anonymous face and learns whether the next wait exceeds 12 ticks on the 4 Hz quantized clock. This is a fixed prediction problem. No observer gets protocol labels.

## Discovery

We select the shortest code for the long/short sequence given the faces. The score adds the binary model packet length to the sum of ideal negative log2 probabilities of actual outcomes. It omits common framing, software and arithmetic coder overhead. Each packet starts with two bits for the family. Probabilities use six-bit indices i for (i+0.5)/64.

| Family | Encoding | Bits |
|---|---|---:|
| Constant | One probability | 8 |
| Partition | Five-bit split index among 31 unordered nontrivial bipartitions and two probabilities | 19 |
| Gradient | Ten-bit face permutation among 720 and two endpoints interpolated at six equally spaced ranks including endpoints | 24 |
| Table | Six probabilities | 38 |

The partition search is exhaustive. The gradient search first ranks the faces by smoothed frequencies and then optimizes the endpoints. Hence this is approximate two-part MDL within a human-designed language.

In separate short windows, a single probability wins 119 of 128 times after 64 waits. Two classes win 66 of 128 at 256. A graded hierarchy wins 127 of 128 at 4,096. On the full training set a table beats the hierarchy by 384 bits. Held-out losses are 0.99803, 0.95985, 0.94885 and 0.94816 bits per wait in table order. Shuffling outcomes separately within training and test removes the advantage. Window sizes reuse observations.

## Transmission

A teacher sends the winning packet with one additional interpretation bit over a perfect link. The novice decodes it and freezes the probabilities. The shared codebook and face convention are assumed. A control rotates the receiver's face labels by one. Another novice learns unaided with a separate Krichevsky–Trofimov predictor per face, starting each count at 0.5 and updating after each outcome. Test blocks are consecutive and disjoint within each length. Standard errors summarize block variation and ignore dependencies across boundaries and model-selection uncertainty.

At 1,024 waits, the received law saves 20.11 prediction bits per novice over learning unaided. A 39-bit tuition cost makes individual transmission lose 18.89 bits. Broadcasting once to three recipients costs 13 bits each and saves 7.11 bits per recipient in expectation. Broadcast is cost accounting on the sample means, without simulating a physical network. The cyclic mismatch raises mean total cost from 1,009.92 to 1,201.62 bits. At the same horizon the correctly taught pupil saves 21.06 bits relative to transmitting a constant model with its own nine-bit cost.

## What about religion?

A hypothetical selector favouring some faces and an impersonal physical waiting law use the same packet payload. One bit names the interpretation. For every possible observation sequence their likelihood ratio is exactly one by construction. Dropping the optional bit would save one bit. This control separates the compression benefit of learned regularities from a story about their origin. No experiment here demonstrates intentional agency, religious experience, spontaneous language or the discovery of Bellman's objective. A creator hypothesis needs distinct predictions to earn evidence.
