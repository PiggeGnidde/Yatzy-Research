# Four1 on a PC

Use a recent Chrome browser. Build with Python 3 from hardware/four1-pc using `python3 build.py`, then open Four1.html. This standalone functional model extracts weight tokens, tables, correction logic and hold features from ice5/chip.sv. Recheck the port if the RTL changes. The model tests decisions and integer scores against the 18 original and 24 mixed regression cases. It is not a cycle simulator. A single scorecard is shared between human and machine. Reloading clears it.

## Cycle simulation

Use Ubuntu under WSL2 or Linux with Verilator 5, make, g++ and GTKWave. From this directory run:

    bash rtl.sh
    gtkwave start.vcd

The bench runs ice5/chip.sv on reference vector 3 at a simulated 25 MHz. Expected choice 32, winner -710, 157261 rising edges after start. For a small waveform only the first 1000 cycles are recorded. Inspect clk, start, slot, nn.step and nn.mac. See build.log for Verilator diagnostics. This is a functional RTL simulation, with no board I/O or routed delays.
