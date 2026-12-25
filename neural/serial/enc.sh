set -eu
cd "$1"
${VERILATOR:-verilator-cli} --cc --exe --build -j 2 -Wno-fatal --top-module encoder --Mdir encobj -CFLAGS "-DENC -DSER -ffp-contract=off ${4:-}" chip.sv ../verify.cpp >encbuild 2>&1
cp ../b6.bin .
./encobj/Vencoder 101212 0 100000 0 ../"$2" ${5:-0} ${3:-0}
