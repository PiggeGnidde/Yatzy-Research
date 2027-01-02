# WP3f,g · Can dice develop and transmit a shared code?

From this directory, with GCC and the extracted WP1 events, run

```sh
g++ -std=c++17 -O3 signal.cpp -o /tmp/cubus-signals
/tmp/cubus-signals > scores.csv
```

## WP3f · A coordination game

512 pairs train separately. A trial samples Alice's face with replacement from the 450,000 first throws of rounds in WP1. Bob must identify that face. Alice can send one of K distinct pulses over a synchronized channel. The meanings start undefined. Sender and receiver have separate tables and observe only a shared binary success signal after each practice trial. The sender indexes its table by face, the receiver by pulse. Each explores uniformly 10% of the time and otherwise maximizes its own estimated success rate with random tie-breaking. Each cell starts with one fictitious success and one failure. Only the chosen entries are updated.

Freeze greedy policies at each checkpoint, breaking ties once per entry. Test all six faces with equal weight and no feedback. With K pulses, at most min(K,6) faces can be correctly decoded by a deterministic pair. The upper bound on accuracy is min(K,6)/6.

| K | Accuracy after 2,048 trials | Bound | All six correct, fraction of pairs |
|---:|---:|---:|---:|
| 1 | 16.67% | 16.67% | 0% |
| 2 | 33.33% | 33.33% | 0% |
| 4 | 66.67% | 66.67% | 0% |
| 6 | 98.86% | 100% | 93.16% |
| 8 | 100% | 100% | 100% |

At K=6, swapping receivers across pairs reduces accuracy to 16.24%. Replacing every transmitted training pulse with an independent uniform pulse and then testing over a clean channel gives 16.44%. The convention is local to the pair. Extra symbols also ease learning in this task, but each symbol may cost more to transmit.

## WP3g · Generational turnover

The founders are the K=6 pairs trained for 2,048 trials. Replace **both** agents each generation. No weights or counters survive. In each demonstration both pupils see a ground-truth face and the frozen teacher's pulse. They record that association as a success in both directions. The pupils then practice together. Only the latest generation teaches the next one. This supplies joint attention and imitation externally. Demonstrations convey richer feedback than practice.

| Generation 20 arm | Demonstrations + practice | Own decoder | Original lineage's founder decoder |
|---|---:|---:|---:|
| teacher | 24 + 64 | 94.37% | 69.82% |
| isolated88 | 0 + 88 | 69.04% | 16.41% |
| isolated | 0 + 64 | 58.89% | 16.50% |
| unpaired | 24 + 64 | 57.94% | 17.25% |
| foreign_teacher | 24 + 64 | 95.25% | 16.89% |
| no_practice | 24 + 0 | 83.43% | 80.57% |

Unpaired uses the same teacher's response to an independently sampled face. Foreign teacher takes the previous generation's next lineage in cyclic order. This preserves tuition while breaking vertical descent in the indexed lineage. With tuition and practice, founder comprehension of descendant senders falls from 97.69% at generation 1 to 69.82% at generation 20. Practice improves local accuracy while compatibility with the founder declines faster than under imitation alone.

## Scope and measurements

The communication task, symbol alphabet, timing, face categories, rewards and teaching mechanism are hand supplied. This is a Yatzy-derived reference game, separate from gameplay. A uniform random face generator should behave similarly. No agent discovers the need to communicate, invents the physical channel or identifies Bellman here. There is no 63-bit memory constraint. The observed emergent features are arbitrary pulse conventions and their partial persistence across replacements.

In scores.csv, se is the sample standard error of own-pair accuracy across the 512 lineages conditional on the shared WP1 face pool. Checkpoints reuse lineages. perfect is the fraction with all six faces correct. signal_bits is entropy of the frozen sender's pulse under uniform faces, before decoding. High entropy alone does not demonstrate comprehension. crossplay uses the next pair's decoder cyclically. ancestor uses the original decoder at the same lineage index. Founder rows leave ancestor blank. The seeds are fixed in the C++ file.
