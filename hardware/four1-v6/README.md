# Four1 v6 for HX8K

The End4 and End4-Hold path now covers bonus-sensitive states with at most four open rows and at most two open upper rows. As before it handles any upper-row count if the bonus is either secured or impossible. The remaining cases fall back to the learned core. The 40-tree Residual and 8-tree row selector share one sequential engine. The latter is enabled for final throws with at least five open rows. Disabling Residual also disables the row selector. Enable bits 0 through 3 are End4, End4-Hold, Residual and the row selector respectively. Mode 0 passes through ice5. Sample on start and keep state inputs stable to done. Runtime switches do not release hardware.

## Measurements

holdout.txt gives sample size, index, mean, standard error and count with absolute value below 0.00001. The first three rows compare v5 (all options), v6 without the row specialist, and v6 with all options on the same 50000 fresh dice tapes starting at seed 75413800. Rows 3 and 4 measure paired reductions from the first two to the third. The C++ harness checks original ice5 reference vectors and verifies the packed continuations against rounded Bellman values before playing. It scores decisions in their own visited states and does not simulate gate delays. The judge uses floating-point action values. Near-zero counts should not be taken as exact tie proofs.

Timing and utilization in timing.txt come from one nextpnr run on HX8K CT256 at 25 MHz without pin constraints. No board test, I/O wrapper, display or oscillator is included. The new helper scans the candidate remaining masks serially, evaluating all 252 final hands for rerolls. Its work fits inside the original core latency. A conservative bound is under 150000 ticks for the helper versus at least 32 action evaluations with rerolls. The neural engine still sets the latency.

quick.txt covers 272 helper checks. all.txt covers 32 full RTL cases. changed-check.txt adds six paired final decisions that change with the row selector. web.txt covers the 272 vectors in Chromium and a complete game for each of the 12 distinct switch configurations. These are regression tests and do not establish exhaustive equivalence.

## Architecture and training

The old ROM held one word per current mask. bonus.hex instead indexes the mask left after writing. For one upper face the address depends only on the number of copies still needed. With two upper faces the deficit saturates beyond reach. The generator subtracts an integer baseline using the lower-only value and the upper face sum, allowing quarter-point resolution in 7632 bytes. The table for three remaining upper faces is only used for an already determined bonus. The controller adds any newly earned 50 points exactly once. Averaging uses 1/64-point fixed arithmetic with rounding. This is an approximate decision policy.

The original 48-tree forest is pruned to the first 40 trees. Joint fitting optimizes their signed leaf values and the integer readout weights of Four1 using differences between competing actions, with fixed hidden layers and fixed splits. Readout indices 5, 15 and 18 change by +1, +1 and -1. The freed 512 bytes hold eight new trees trained only on final row decisions before round 12. The larger gain comes from the bonus-sensitive endgame. This package includes the frozen weights and the generated RTL. In the training code a premature return in the earlier v5 learner has also been corrected. The archived v5 inference weights remain unchanged.

## Reproduction

Run from hardware/four1-v6. Build V in ../../neural/clock600 with game.cpp and generate engine.out.js and Four1-v3.html in ../four1-pc as documented there. Run bash reproduce.sh. Dependencies match v5 plus NumPy for optional training. Use Linux with g++/OpenMP, Python, Pyosys, yowasp-nextpnr-ice40, Verilator (verilator-cli) and Playwright Chromium. The standalone HTML is built from the PC source with web.py. No training data is needed to reproduce the measurements.

To regenerate RTL, first run python augment.py ../../neural/clock600/ice5/chip.sv ../end4/end4.sv in ../four1-plus to create the two base files. Then run python create.py ../four1-plus here after pack.py. To experiment with training, use a scratch copy. Link V in this directory, compile train, joint and mid with bash build NAME and run the following. Concurrent game order and exact-tie handling can affect retraining. The release used the original v5 training trajectories, independent of validation and holdout seeds.

    ./train 24000 >train.bin
    ./joint . <train.bin >pairs.bin
    OPENBLAS_NUM_THREADS=1 python fit.py 40
    ./mid <train.bin >mid.hex

Check d40.txt before changing the readout in the RTL, JS and C++ models. The release is pinned to the three readout changes above. audit.py and stats.py reproduce the exploratory error breakdown from a v5 sample (compile the generated audit.cpp and run ./audit . >audit.txt). cmp.txt records exploratory modes 15, 31, 95 and 47 in compare.cpp with the bonus-aware endgame and respectively the old forest, jointly fitted 40 trees, those 40 plus the row selector and jointly fitted 48 trees. That preliminary test used finer precision on lower-only masks and averaging. Use holdout.txt for the released implementation.
