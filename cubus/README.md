# Cubus sapiens · Can a die invent a clock?

Alice sees her own landings in Bellman-optimal Nordic Yatzy. Each experiment changes what she senses and how she learns. There is no single agent with all of these capabilities. We used 30,000 simulated games for exploration and another 30,000 for two [replication tests](replication/).

**A seven-register circuit evolved an eight-tick timer.** Every landing resets the circuit. We supplied a 4 Hz oscillator. The circuit has no built-in increment instruction and no scorecard input. Its only objective is to predict the next movement. With perfectly regular two-second rolls, the first evolved network separates the eighth pulse from the other seven.

| Tick since landing | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | … | 16 | … | 24 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Output label | 3 | 3 | 3 | 3 | 3 | 3 | 3 | **2** | 3 | 3 | … | **2** | … | **2** |
| Movement possible | | | | | | | | **yes** | | | | **yes** | | **yes** |

This example uses random starting genes. In a separate test, 12/20 initially blank lineages learned the eight-tick alarm and kept it going for 30 periods with reset suppressed. With variable pauses, a short delay emerged instead. The circuitry evolved by mutation and selection over 350 generations. An external evaluator calibrates output labels and chooses the fittest circuits. The learned timing rule is not a self-generated oscillator.

## WP4 · The evolution of apparently useless knowledge

[Explore the last-day test](wp4/), research economies, cultural acceleration, transmitting a theory and the billion-second experiment.

## WP3 · From oscillators to curiosity

[Start with the WP3 results](wp3/). Alice now faces noisy clocks, ambiguous vibrations, changes of controller, local signalling conventions and a price for asking one more question.

## WP1–2 results and sources

| Work | Main observation | Where to inspect |
|---|---|---|
| WP1 | 891,291 personal landings. Position in the waiting-time ranking depends on the face. | [Source and original archive](wp1/) |
| WP1b | 32 and 63-bit adaptive designs pick the top face in 51.2% and 84.0% of 512-landing blocks. | [Memory sweep](wp1bc/memory.csv) |
| WP1c | Fixed clock gain varies much more benignly than independent errors of the same size per wait. | [Clock controls](wp1bc/) |
| WP1d | The face and subsequent quantized wait share about 0.062 bits per landing under mixed pauses. | [Log-loss estimator](wp2ae/information.csv) |
| WP2a | Selection on validation games keeps face, elapsed time and vibration, discarding independent noise. | [All 16 sensor sets](wp2ae/selection.csv) |
| WP2b | Periodic timing appears in a periodic world. No benefit for memoryless geometric waits. | [Circuits, controls and tests](wp2b/) |
| WP2c | The inferred maximum is three throws within a calibrated family of pause models. | [Candidate limits 1–7](wp2cd/results.txt) |
| WP2d | Blind analysis finds a cycle near 30 landings. Known pause laws give 14.94 rounds per game, sensitive to calibration. | [Identifiability](wp2cd/) |
| WP2e | Decoding 0–2 missed throws improves from 78.73% to 87.69% with noisy vibrations and supervised calibration. | [Sensor model](wp2ae/) |
| Replication | Rescaling recovers strict order in 188/217 blocks versus 81/217. Frozen timers retain their forecasting gains. | [New seed](replication/validation.txt) |

The gains in WP1d, WP2a, WP2b and WP2e refer to different prediction targets and units. Do not add them. Timing and vibrations are synthetic. Recovering a rhythm does not uniquely identify the game or its player.

## Reproduce

From this directory on Linux with GCC, OpenMP, Python 3, NumPy, SciPy and unzip

```sh
set -eu
(cd wp1 && unzip -o Cubus-WP1.zip events)
python3 wp1bc/sweep.py
python3 wp2ae/study.py
(cd wp2b && python3 run.py && python3 periods.py)
(cd wp2cd && OPENBLAS_NUM_THREADS=1 python3 infer.py)
bash replication/run.sh
```

The commands regenerate the CSV files, circuits and validation record. Console snapshots are in wp2b/summary.txt and wp2cd/results.txt. The original seed and event format are documented in [WP1](wp1/README.txt).
