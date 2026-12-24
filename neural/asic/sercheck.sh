set -eu
python serial.py 2 >serial.sv
${VERILATOR:-verilator} --cc --exe --build -j 2 -Wno-fatal --top-module encoder --Mdir encobj -CFLAGS '-DENC -DSER -ffp-contract=off' serial.sv verify.cpp >sbuild 2>&1
./encobj/Vencoder 10 18 100000
