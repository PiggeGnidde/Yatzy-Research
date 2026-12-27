# Four1 v6 NAND mapping

From hardware/four1-v6, use Pyosys 0.72. Generate v5 core.sv and terminal.sv first using the v5 README. All four runs use the same ABC script.

    (cd ../four1-plus && python ../four1-v6/mapfull.py) >v5.log 2>&1
    python mapfull.py >mapfull.log 2>&1
    python macro.py >ram.log 2>&1
    python macro.py rom >ramrom.log 2>&1
    python nand.py

The project convention counts inverter and NAND2 as one each, positive-edge DFF as nine. The wrapper includes the decision path and option switches. Board I/O and UI are excluded. The macro scenarios are logic subtotals. Black boxes stand in for the synchronous 512 by 16 working memory and optionally the four added read-only tables (8192 by 8, 3072 by 8, 512 by 15, 2048 by 9). The neural core retains its gate-mapped coefficients. ROM dimensions include unused addresses. Use actual compiler macro areas for a physical estimate. Differences include remapping effects and should not be treated as isolated cell counts.
