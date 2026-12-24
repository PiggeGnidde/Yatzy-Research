set -eu
python encode.py >encoder.sv
${VERILATOR:-verilator} --cc --exe --build -j 3 -Wno-fatal --top-module encoder -CFLAGS '-DENC -ffp-contract=off' encoder.sv verify.cpp >ebuild 2>&1
./obj_dir/Vencoder 10 18 50000
