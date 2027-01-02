# WP3b/c · How many neighbours are there?

Run `sh simulate.sh` here after extracting `events` under `../wp1`. Requires the same Linux GCC/libstdc++ randomization as WP1, OpenMP, NumPy and SciPy. A one-line instrumentation counts actual released dice before each throw. The script checks all 1,295,327 global throws against WP1 before analysis. These are exploratory offline tests on the original games. [Output](results.txt) includes the complete block breakdown.

## Observation channel

Every quarter second a sensor records an additive impact proxy with independent zero-mean Gaussian noise of known standard deviation σ. Each moving neighbour contributes one unit in its throw bin. Other bins contain just noise. Exclude every bin with Alice's own motion. The simulator rounds each global pause to at least one bin using WP1's 2/5/20 s lognormal model with fresh noise. Alice never receives the times of global throws, their labels, or the number of dice in motion. There are 16,674,387 observed bins, including 25,779 throws with four neighbours moving. Equal impulse strengths, perfect masking, simultaneous impacts and white noise are assumptions, not measured properties of a table.

## WP3b · Is there excess vibration?

For fixed blocks of personal waits, sum the sensor output and divide by σ times the square root of the number of observed bins. Compare against the one-sided standard Gaussian 99th percentile. We simulate the sum directly and pair each block with the identical noise alone. The 1% nominal false-positive rate is per block, without repeated-look correction.

At σ = 1, detection increases from 17.37% at 32 waits to 99.31% at 512, with 0.92% noise-only positives in the latter 1,740 blocks. At σ = 3, 512 waits give 27.24%. This rejects a particular quiet background. A drifting baseline, a vibrating motor or an echo could also produce excess.

## WP3c · Count simultaneous unit impacts

A separate noise draw generates a histogram with bins of width 0.25 and overflow tails. Simulation samples independent multinomials conditional on the impact counts, exactly reproducing the histogram law without a full waveform. Only the aggregate histogram enters the fit. Compare Gaussian mixtures with means 0, g, …, Kg, for K from 0 to 7, known noise and assumed gain g. Fit nonnegative mixture weights by minimizing cross entropy plus a sum-of-weights penalty, then normalize. The optimum before normalization sums to one by scale optimization. Select the smallest penalized negative twice log likelihood with penalty K log(number of bins sampled). This BIC-style score is heuristic for correlated counts and boundary weights.

At calibrated gain and σ = 0.5 or 1, the selected K was four in all ten contiguous segments of roughly 89,129 waits. At σ = 2 every segment selected three. At σ = 1 an assumed gain of 0.9 gave five on pooled data, even though each segment gave four. Noise-only pooled controls selected zero. Segments indicate stability, not independent replications.

Even exact recovery would estimate a maximum simultaneous load under a particular sensor law. Four moving unit sources could equally be eight synchronized half-strength sources in pairs, or a single variable-strength actuator. Extra silent bodies are undetectable. Counting four distinct neighbours requires physical assumptions beyond the waveform.
