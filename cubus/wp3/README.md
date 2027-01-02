# Cubus sapiens · WP3

These are separate, controlled simulations. We gave the learners different sensors, budgets and tasks. No single agent learns all the skills, and the 63-bit limit from WP1 does not apply across WP3.

| Test | Result | Boundary of interpretation |
|---|---|---|
| [3a · Timing](../wp3a/) | Poisson pulses retain 65% of the clean timer's gain with variable pauses, 14% with regular rolls. | Clock source and reset supplied. |
| [3b · Detection](../wp3bc/) | 99.31% detection at 512 waits with 0.92% noise-only positives, σ=1. | Excess vibration has multiple possible causes. |
| [3c · Counting](../wp3bc/) | Four simultaneous unit impacts in 10/10 segments at σ=1. | Gain error and synchronized sources confound population size. |
| [3d · Agency](../wp3de/) | At 512 landings Bellman vs random holds scores 98.99% balanced accuracy. | A physical rule and a player with identical behaviour are indistinguishable. |
| [3e · Switching](../wp3de/) | A slower timer causes 26.18% alarms. Within-block ranks reduce this to 6.64%. | Offline bootstrap with an assumed direction and a post hoc robustness check. |
| [3f · Signals](../wp3fg/) | Own partner 98.86% vs swapped partner 16.24%. | Six available symbols, no initial meanings. |
| [3g · Culture](../wp3fg/) | At generation 20, 94.37% accuracy with tuition vs 69.04% with equal-length practice alone. | Teaching supplied. Pair-specific conventions persist and drift. |
| [3h · Curiosity](../wp3h/) | Selection produces costly exploration. With a known final day the purchase rate falls to zero. | Instrumental information seeking depends on the forecast rule, priors and price. |

## Data and execution

Start in cubus/wp1 with `unzip -o Cubus-WP1.zip events`. Each linked directory documents its own commands and output. Use Python 3, NumPy, SciPy, GCC with OpenMP and Linux shell utilities. WP3a also uses the existing WP2b circuit engine. WP3b/c instrument and verify the original replay. WP3d/e simulate 60,000 additional games split among five controllers. WP3f/g use the empirical first-throw face pool. WP3h uses two WP1-derived probabilities to define a new decision task. Counts of seeds and bootstrap histories should not be read as independent physical games.
