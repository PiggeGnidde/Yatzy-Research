# Recall with one optional replacement

The exact initial value is open. The new **empty-card enclosure is [260.157764, 264.722618]**. It maximizes expected score with one optional extra turn. Ordinary Nordic Yatzy has value 248.439989… . The replacement is allowed on any earlier row, with the old points removed. Bonus depends on the final upper total. A player can forgo the extra turn. These are the rules of the [parent study](../README.md).

## Results

The following are distinct synthetic starting cards. Each result includes already scored points. State counts exclude the ordinary continuation table used after recall. The raw count is the product of the number of possible scores plus one open marker for each initially open row. It includes histories that poor play could produce.

| Open rows | Raw cards | Dynamic compression | Rectangular table | Expected final score |
|---:|---:|---:|---:|---:|
| 0 | 1 | 1 | 1 | 238.844223 |
| 6 | 117,649 | 112,163 | 117,649 | 250.710340 |
| 9 | 3,176,523 | — | 3,176,523 | 237.541649 |
| 10 | 163,924,992 | 108,756 | 229,635 | 264.653118 |
| 11 | 1,147,474,944 | 413,856 | 918,540 | 272.108798 |
| 12 | 8,032,324,608 | — | 15,752,961 | 242.592163 |

The first three lines are in cases.txt. The other three use special.txt, wide.txt and twelve.txt. All three of the latter cases are deliberately favorable to compression, with five on Chance. In the 12-row case the only other scores are 15 on fives and 18 on sixes. The bonus is still undecided. The 10- and 11-row cases already have the bonus. Full fractions are recorded in the corresponding output files. Both exact solvers agree digit for digit on the four shared cases.

## Lossless compression

Let b be the open mask and u the upper subtotal. Deduct already earned points from the value function. For each of 252 unordered hands h define U and L as the best nonnegative improvement over any single closed upper or lower category respectively. For instance U(h) = max(0, max_j(score_j(h) - old_j)). A negative improvement cannot help. Let V(b,u) include all ordinary future scores and the final bonus, excluding points already earned.

With recall available the best replacement on h is

    max( U(h) + V(b, u+U(h)), L(h) + V(b,u) ).

V is nondecreasing in u by coupling identical plays. On filling a new row j with q points, the appropriate vector is updated by taking its componentwise maximum with score_j minus q. Closed rows are never removed before the single recall is consumed. Thus equal signatures lead to equal continuation values by induction on the number of open rows, up to points already booked. Tied row names may differ, so use the actual card to recover an action.

exact.cpp stores max(L,U) as the floor. If a particular U can never swing the bonus, its only effect is already in this floor. If bonus is guaranteed or impossible, the two vectors collapse to one. With all upper rows closed the gain incorporates the 50 points exactly when a replacement first crosses 63. Hash collisions are checked by full key equality.

dense.cpp uses a separate, rectangular quotient. For each hand, fixed closed rows guarantee a floor G(h) on the immediate recall gain. For an open lower row j, every eventual score at least max_h(score_j(h) - G(h)) is interchangeable for future recall. Keep paying the actual score when the row is first filled. This also applies to upper rows once bonus is locked. With five on Chance, G(h) is at least the sum of the hand minus five. For example even four sixes plus one yield 20 improvement on Chance, so a four-of-a-kind row already worth 4 cannot beat the guarantee on that hand. The code checks every hand.

## Exact arithmetic and validation

A turn can be padded to use exactly fifteen independent base-six digits. Values with k future turns are integers over 6^(15k). Average down the multiset graph by adding the six children. Before maximizing over holds, a hold of n dice is rescaled by 6^n to put every choice over a common denominator. Three roll stages produce one turn. No floating-point number is used to compare moves. exact.cpp uses GMP. dense.cpp uses whole 64-bit limbs with enough room for 374 times the common denominator, and GMP for standard continuation values. Printed decimals are for convenience.

validate.py uses full cards, Python integers and explicit hold sets. It compares fractions on 43 reproducible endings including all 15 choices for the last open row. crosscheck.py compares the exact solvers on another 15 two-open cases. The count of distinct signatures in count.txt is a separate structural calculation.

## Why the empty card is still hard

distinguish.cpp constructs at least **40,800,054,888** distinct dynamic keys among 10,626,765,456,384 raw cards. This concerns this representation under arbitrary legal play. It is not a complexity lower bound on every algorithm or a count of optimal paths.

Only upper histories with u below 63 that can still reach it by ordinary play are counted. The upper key is then readable at the six five-equal hands. For each group with minimum recorded face count n, the code uses the pessimistic ceiling max_j (count_j(h)-n) times the corresponding face, with zero also available. This dominates the real upper gain. Work through lower categories in the order Chance, pair, two pairs, three alike, four alike, full house, small straight, large straight, Yatzy. Each category gets probe hands for which it is the last category in that order scoring positively. Always count an open row and a row filled at its maximum as distinct masks. Also count any old score low enough that some probe strictly improves the running envelope. On a first differing row this probe distinguishes the two values regardless of all later scores. The last four rows have disjoint support, so their counts multiply.

## Empty-card arithmetic bounds

cert.cpp computes two smaller Bellman models using signed integers at scale 500,000. Each mean of six nonnegative values rounds down for the lower model and up for the upper model. Sums stay within 32-bit signed range even allowing the ordinary 374-point maximum plus a relaxed 50-point replacement and rounding slack. The code does not rely on float tolerance. The text files lower.txt and upper.txt give the direction, ordinary numerator, Recall numerator and denominator. The ordinary bracket [248.439868, 248.440112] encloses the independent reference.

The lower player remembers zeros on four of a kind, the straights and Yatzy. It may keep one additional exact target from all remaining nonmaximal scores, replacing that target as new rows are filled. All actions are legal. Forgetting options can only lower the optimum.

The upper model keeps the straights and Yatzy exactly, and remembers whether four of a kind is below 16. It stores two rounded-up maximum deficits in the other upper and lower rows using the reference levels in par. A candidate replacement is charged only the smallest possible old score consistent with that row's deficit bound. This can only improve the player's prospects. After each possible new fill the upper solver takes the minimum bound over all equal or higher hypothetical scores on that same row. This is safe because a better original entry can only improve a final score under the same future decisions, even if it is later replaced. The bound is applied to total action values including the initial entry. These relaxations affect the enclosure only.

## Reproduce

Use 64-bit Linux, GCC, OpenMP, GMP development headers and Python 3.10+. cert.cpp additionally requires AVX-512. Run from this directory. The programs read scores in the order 1 through 6, pair, two pairs, three alike, four alike, small straight, large straight, full house, Chance and Yatzy. Use -1 for an open row and 0 for a strike.

    make exact dense distinguish
    make check
    make large
    make bounds
    ./exact < special.txt
    ./exact < wide.txt

The large test uses about 1.3 GB and bounds needs several GB. The sparse solver accepts a node budget as its first argument, default 1,500,000. A limit hit returns an error, never a partial value. The rectangular solver accepts one card, at most 12 open rows and 30 million rectangular entries. Sparse result columns are open rows, raw count, memoized Recall states, ordinary states, decimal and fraction. Dense result columns are open rows, table entries, decimal and fraction.

## Why the upper total is insufficient

The two cards in contrast.txt both have 279 points and an upper subtotal of 60. Each lower row is at its maximum. The upper entries are (3,6,6,12,15,18) and (0,6,9,12,15,18). If the last roll of the extra turn is 2,2,3,3,3 then the first player adds 53 by replacing the threes. The second gains nothing. Before rolling, the exact expected scores are 301.807469 and 303.059201 respectively. Even the ranking reverses.

The sparse run for the nine-open case hit its explicit 2,500,000-state budget. The rectangular solver finished that case. No approximation was substituted for a failed exact run.
