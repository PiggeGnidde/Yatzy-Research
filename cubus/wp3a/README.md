# WP3a · Evolving delay detection on an imperfect clock

Alice receives her own landing reset and pulses at an average of 4 Hz. Her seven flip-flops update only on pulses. The observer reads two output bits every 250 ms and scores a forecast for the next 250 ms, without feeding these samples into the circuit. The target stays in wall time when the oscillator deteriorates.

| Pulse model | Fixed global 2 s cadence | WP1 variable pauses |
|---|---:|---:|
| Perfect | 3.617 | 0.1582 |
| Independent period jitter, CV 10% | 2.379 | 0.1537 |
| Independent period jitter, CV 25% | 1.653 | 0.1477 |
| Poisson pulses | 0.514 | 0.1028 |
| Constant rate within each rest, frequency CV 10% | 1.409 | 0.1522 |
| No pulses, recalibrated | 0 | 0 |

Numbers are median reductions in summed binary log loss, bits per personal wait, against the clockless constant training hazard. Even Poisson pulses carry duration information because their expected count increases with time. Precise timing matters most in the perfectly periodic world. A clean-trained timer transported without recalibration to 10% independent jitter loses 2.335 bits per wait against the clockless model there. Near-zero probabilities assigned to unexpected events are costly. This transfer test confounds the forecast calibration and circuit architecture.

## Method

Run `OPENBLAS_NUM_THREADS=1 python3 experiment.py` from this folder with NumPy, SciPy, g++ and the extracted WP1 event stream. See [WP2b](../wp2b/) for controller architecture, selection and train/test split. All populations start with zero genes, so the clean control can differ from WP2b's random starts. The 20 optimizer seeds share the same 20,000 training and 10,000 test games. Clock noise is integrated out before evolving and scoring. Alice never receives the pulse count or the true elapsed time. The scorer calibrates four labels from training only. This experiment evaluates a fixed task, not the invention of an oscillator.

In units of 250 ms let j be elapsed wall time and N the pulse count since reset. Each wait starts with random stationary clock phase. Gamma periods have unit mean and shape 1/CV². At CV 1 the process is Poisson. In the drift model the conditional clock is regular, with a lognormal rate of mean one resampled each wait. Its CV refers to rate, while the gamma CV refers to intervals. The two CVs are not identical measures of phase error.

For a stationary renewal process the tail P(N ≥ n) equals H(n−1) − H(n), for n ≥ 1. With independent periods H(n) is E[max(j−Sₙ,0)] where Sₙ is the sum of n periods. This follows by integrating the residual life density, the period survival function divided by mean period. For random rate R and uniform phase use H(n) = E[max(jR−n,0)]. Differencing the tails gives the pulse-count kernel. Numerical checks require each row's mean to agree with j to within 0.0001 pulses. The kernel projects training and test risk sets to pulse counts. Because the controller resets each wait and has no inputs except pulses, this marginalization suffices for expected additive loss.

The geometric negative control uses independent waits with the training mean. In summary.csv the count reference fits one hazard per noisy pulse count, pooling counts ≥80. The period column counts internal period-eight circuits, not correct timing. scores.csv gives seed-level results. The zero gain for no pulses follows exactly under recalibration since all samples then share one label.
