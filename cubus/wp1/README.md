# Cubus sapiens · WP1

Can a blind die learn which of its six faces predicts a long rest? Alice observes only her own landings and a local clock. The simulator plays Nordic Yatzy with an expected-score Bellman policy. The learner has 63 bits of persistent state. Its learning rule was designed by hand.

Across 30,000 simulated games Alice landed 891,291 times. With variable pauses, the mean rest rose from 3.53 seconds for a one to 6.44 for a six. After 128 landings the learner ranked six above one in 99.23% of blocks, but recovered the full strict ordering in only 4.31%. Shuffling the face labels across observations reduced the pairwise score to 50.14%.

At 4,096 landings the counters saturated. Halving all counters whenever one reaches magnitude 127 raised full-order recovery from 28.57% to 86.18%. This follow-up used the same data and needs independent replication.

## Reproduce from this directory

The original archive contains the event stream and the original scripts. Use Python 3, NumPy and unzip. To regenerate the stream, use GCC with OpenMP and libstdc++.

```sh
set -eu
unzip -o Cubus-WP1.zip events
echo "c9846128dc3a651529ebd1891d149c06d2319b54eb0992b3ca32c088e3de4a59  events" | sha256sum -c -
python3 experiment.py > baseline.local
diff -u results.txt baseline.local
python3 rescale.py > rescale.local
diff -u rescale.txt rescale.local
```

Optional independent regeneration with the same seed

```sh
g++ -O3 -march=native -fopenmp cubus.cpp -o sim
OMP_NUM_THREADS=4 ./sim > events.local
cmp events events.local
```

Standard-library random distributions and shuffling can vary across toolchains. Use the archived stream for exact replay. See [README.txt](README.txt) for the Swedish protocol, timing assumptions and column definitions.
