# Four1 on iCE40 HX8K CT256

Two FPGA variants derived from [the original bit-serial RTL](../dbit/chip.sv) at 8a80a1a7abb99c4d6b8cac9797c9cc842a3a4e4d. Prefer [ice5](chip.sv) for tabletop play. The ASIC gate counts for dbit do not apply to either FPGA variant.

| Core | Clocks per weight | Logic cells | Post-route MHz | Assumed MHz | Max decision (s) | Game bound (s) |
|---|---:|---:|---:|---:|---:|---:|
| dbit (earlier run) | 147 | 3910 | 12.84 | 12 | 17.7035 | 496.468 |
| [ice](../ice/chip.sv) | 10 | 4086 | 21.39 | 20 | 0.72292 | 20.27322 |
| ice5 | 5 | 4563 | 33.03 / 33.80 / 33.88 | 25 | 0.28931 | 8.11325 |

Each action takes C = 153 + 31416 × clocks per weight. Each of 21 outputs processes 23 × (64 + 1) weights then one more weight. At most 46C clocks per decision and 1290C + 630 per game after the start pulses. This conservatively counts 31 holds twice per round and three scans of every remaining row. Skipped rows take two clocks. Counts exclude display, dice generation, communication and human input.

The intermediate design registers derived hand statistics and accumulates seven shifted terms, preserving 21-bit wraparound. It missed its 22 MHz target. The five-cycle core also registers the histogram and feature bank. Phase zero uses the bonus margin before the histogram is needed. The first neural tick lets the feature bank settle. Subsequent ticks capture signed source and coefficient, accumulate the signed product, activate and retire. The original weights, action order, tie-breaking and scoring are retained.

The three ice5 routes used a 25 MHz target, default seed and seeds 2 and 3. See [timing excerpts](timing.txt). Statistics apply to the core only with automatic pin positions. No PCF, clock generator, serial interface or board test. Do not load an unconstrained build onto a board. Check timing again with the wrapper and board constraints. Hold inputs stable through done.

## Reproduce

Run bash reproduce.sh in this directory on Linux with Python, pyosys 0.72, yowasp-nextpnr-ice40 0.11.1.0.post826, verilator 5.54, GNU make and g++. The scripts regenerate both chip.sv files and write local build directories and logs. The original bit-serial simulation can take several minutes.

The first 18 vectors compare the original, ice and ice5 directly, including three full masks and fifteen single rows. A further 24 mixed positions compare ice5 with an accelerated reference using the original combinational encoder and direct signed arithmetic (more.sh). Columns in the space-separated logs are case, dice, open mask, upper score, rerolls left, chosen action, signed winner, cycle discrepancy. A zero discrepancy is required. These regression tests do not establish exhaustive equivalence or provide a new Bellman loss estimate.
