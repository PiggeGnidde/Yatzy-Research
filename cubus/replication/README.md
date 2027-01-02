# Fresh-roll validation

Run `bash run.sh` with GCC, OpenMP, Python 3 and NumPy after extracting ../wp1/events. The script regenerates 30,000 games from the original C++ simulator with seed 20270102 instead of 428, then draws mixed pauses with seed 8731. It replays the saved WP2b generation-350 circuits with their original probability tables and baseline rates. No retraining. The equal world uses eight ticks per global roll. The second sample contains 891,580 personal waits. [Recorded run](validation.txt).

The WP1 test repeats the original 4,096-landing experiment in 217 complete blocks with and without rescaling. Strict order rises from 81/217 to 188/217. The 63-bit architecture is fixed, each block learns from scratch. This checks two specific findings under new random draws from the same simulator. No human timing data were collected.
