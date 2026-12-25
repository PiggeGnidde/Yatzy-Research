# Augmented Yatzy

**Update.** [Exact Recall subgames and integer bounds](compression/README.md) narrow the empty-card interval to **[260.157764, 264.722618]**. The earlier experiments below are retained for comparison.

The full bank yields **318.934993** expected points, compared with **248.439989** without a bank. For Recall, the restricted and relaxed models yield **260.01709** and **266.723419**. The exact starting value remains open.

Two independent variants. The objective is expected final score for a single player. Dice are fair and independent. Up to three rolls per turn. Fifteen Scandinavian rows, 50 bonus at 63, two distinct pairs, house exactly 3+2, highest qualifying face for pair and kinds. A missed category scores zero.

## Bank

Start with any subset of the six faces. On each turn replace any subset of dice with distinct unused bank faces. A used face disappears and the discarded die cannot be reused. No extra rolls. All exchanges can be delayed until scoring. If a changed die would be rolled again, skip the change. If it would be kept, keep the original die as a placeholder, make all subsequent decisions as though it had changed, and change it just before scoring.

bank.cpp uses double precision dynamic programming. For an open set b, upper subtotal u capped at 63, bank m and final hand h, the initial scoring table is

    W(h,m) = max over open rows j of q_j(h) + V(b without j, u updated, m).

For each face f apply the following operation once whenever f belongs to m.

    W(h,m) = max(W(h,m), max over dice x in h of W(h-x+f,m without f)).

Using a newly inserted die as a later discard cannot improve on skipping its insertion. Subhands link each hand to all legal holds. For each of two rerolls average over added dice, then maximize over holds. Finally average over the first roll. The terminal table is just the bonus. Upper totals too low to reach 63 even with perfect remaining upper rows are merged.

bank.out holds mask and EV. Bit 0 is the one, bit 5 the six. bank.csv adds faces and gains. stats.py checks monotonicity and prints marginal gains alone, marginal gains when added last, and Shapley values.

## Recall

One optional extra turn can replace one previously scored category, at any time through turn 16. The original points are removed and upper bonus is recomputed. It is always legal to keep the original score and finish without improving it. No switching two old rows, no reopening a row for later use.

The exact recursion in endgame.py stores the entire card C, with None for open rows. F(C,r) includes past points, and r indicates remaining recall. At the end of a roll sequence compare all legal actions.

* For open j use F(C with j filled, r).
* For closed j with recall use F(C with j replaced, false).
* With recall the player may discard the extra turn for F(C,false).

For a full card without recall return the score including bonus. Before a roll use the same subhand recursion as for the bank. Replacing with a worse result is dominated. Run this solver on small endgames only. The initial board has far too many successor histories for this direct implementation.

recall.cpp bounds the starting value by solving two different Bellman problems. Both store incremental points plus the future bonus. V is the ordinary game. With a recall improving the previous score by d, the value is d + V(b,u+d) for upper rows or d + V(b,u) for lower rows. Zero gain is allowed. No negative gain is needed.

* Lower bound. Remember zeros for four of a kind, both straights and Yatzy. Additionally remember at most one eligible exact row and its value, keeping or replacing the memory after scoring. Eligible scores are defined in prep(). Allow recall only on these remembered targets. Every such policy is legal in the full game.
* Upper bound. Track both straights and Yatzy exactly, and split four of a kind below 12 versus at least 12. For the other rows keep two rounded-up maximum deficits from fixed reference scores, one for upper and one for lower rows. Each closed row is charged only its minimum inferred old score. For upper rows round that minimum up to a multiple of the face. The inferred old score never exceeds the real one. Consequently the simulated improvement and resulting bonus opportunity are at least as large as the real ones. V is monotone in u. This relaxes the problem even when the inferred scores cannot all occur on the same card.

The bounds are numerical, using float SIMD arithmetic without directed rounding. They are not a full exact initial-state solution. The endgame examples use double precision with explicit roll probabilities. No Monte Carlo sampling is involved.

## Reproduce

On Linux with GNU C++, OpenMP, AVX-512 for recall, Python 3.10+ and several GB of RAM, run the following in a fresh directory with these source files.

    g++ -O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp bank.cpp -o bank
    ./bank > bank.out
    python3 stats.py
    g++ -O3 -march=native -ffast-math -fno-strict-aliasing -fopenmp recall.cpp -o recall
    ./recall > recall.out
    python3 endgame.py
    python3 examples.py
    python3 check.py

In recall.out line 0 denotes the restricted policy and line 1 the relaxation. Small differences from floating point reassociation are expected.

examples.py uses synthetic scorecards. check.py independently enumerates ordered rolls to validate the extra-turn value of example A.
