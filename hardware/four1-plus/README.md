# Four1 v5 – two independent switches

Mode bits are sampled on start. Keep dice, open mask, upper score and rolls stable through done. Bit 0 selects End4 on final throws, bit 1 End4-Hold on throws with rerolls, bit 2 the learned Residual on all decisions outside an enabled specialist. Mode zero passes through Four1. Omit the wrapper and use the original ice5 RTL to remove everything. HOLD and RES can also be disabled at elaboration. Turning an option off at runtime does not free fabric. The integrated version is intended for simulation and synthesis until a board pinout and interface are added.

End4-Hold reuses End4 on all 252 final hands and propagates expected values through 210 partial hands. Sweep down to average six successors, sweep up taking maxima for a further decision, then average again if needed. Scan feasible subsets of the original dice and compare with writing immediately. The helper is active with one to four open rows and bonus secured or unreachable. Three fractional bits per row preserve ordering for terminal decisions and approximate continuation magnitudes. Arithmetic rounds averages at 1/512 point. Reroll decisions can differ from exact Bellman. The helper finishes well before the main engine. End4's mask ranking is unchanged.

Residual uses 48 binary decision trees of depth five in 3072 bytes. Each is a small table of splits and signed leaf corrections. Sequential traversal overlaps the neural computation for each action. Training uses 24000 synthetic games from seed 3019920 and weighted errors in differences between close candidate scores versus Bellman. This is a boosted residual model, not another dense neural layer. No Bellman oracle is needed at runtime in RTL. The PC judge still uses one. The browser corrects the older JS tie rank to match the RTL 10-bit suffix. Frozen weights in res.hex define the release. Retraining can differ slightly due to ordering of concurrent training games and ties.

## Results

result.txt has game count, mode, mean Bellman loss, standard error, reduction relative to mode 1, paired standard error. The same 20000 dice tapes starting at seed 8201000 are used for each mode, with separate trajectories. The C++ harness checks 42 original and mixed reference cases before benchmarking. No timeouts or abandoned games are censored.

holdout.txt uses 50000 new paired tapes from seed 39711100. Each row has sample size, index, mean and standard error. Indices 0 through 2 sum mode 7 losses by throw for rounds 1–11, 3 through 5 for rounds 12–15, 6 is mode 7 total, 7 is mode 1 total and 8 is the paired improvement. Loss is computed against Bellman at the visited states, not by subtracting realized game scores. Reported uncertainties cover Monte Carlo sampling only.

The replay 23231, 63536, 63236 with mask 4360 and upper score 64 is a set of three independent decisions. Mode 7 takes actions 0, 17 and 44. Taking the first action changes the subsequent path.

timing.txt reports a single default seed post-route on iCE40 HX8K CT256 with automatic pin positions. No oscillator, host interface, display, pin assignment or board measurements. The clocks and upper bounds from ice5 still apply. The model tests are regression checks, not formal equivalence. quick.txt covers the standalone helper. all.txt covers 20 integrated simulations. extra.txt covers six further cases selected where Residual changes the base decision. web.txt covers the browser vectors and one completed game for each switch combination.

## Reproduce from this directory

Use Linux with g++/OpenMP, Python 3, Pyosys, yowasp-nextpnr-ice40, Verilator (verilator-cli) and Playwright Chromium. Keep V in the clock600 directory for the C++ tools. If needed compile and run game.cpp there to generate V. The repository paths below assume this directory is hardware/four1-plus.

    D=../../neural/clock600
    (cd ../four1-pc && python build.py "$D/ice5" "$D/V")
    python extract.py ../four1-pc/engine.out.js
    python tables.py "$D/V"
    python augment.py "$D/ice5/chip.sv" ../end4/end4.sv
    bash benchmark.sh "$D"
    python holdout.py
    g++ -I"$D" -O3 -march=native -fopenmp holdout.cpp -o holdout
    P=$PWD
    (cd "$D"; OMP_NUM_THREADS=7 "$P/holdout" "$P") >holdout.txt
    bash final.sh "$D"
    bash route.sh
    python web.py ../four1-pc/Four1-v3.html Four1-v5.html
    python testweb.py Four1-v5.html
    python changed.py | (cd "$D"; "$P/eval" "$P" 0) | awk 'NR%2==1{x=$6;next} $6!=x&&count[$4]++<2' >changed.txt
    allobj/Vtop <changed.txt

Optional retraining via bash run.sh "$D" overwrites res.hex, so run in a separate copy. The frozen model used a development trainer with a different tie key on exactly equal neural values. All reported evaluations and the browser use the corrected RTL tie order. The auxiliary look.py experiment applied the lookahead beyond the bonus-decided region using approximate neural terminal scores. It performed worse on the exploratory sample and was excluded.
