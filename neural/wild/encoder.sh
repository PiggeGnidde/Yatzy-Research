set -eu
cd "$1"
${VERILATOR:-verilator} --cc --exe --build -j 2 -Wno-fatal --top-module encoder --Mdir encobj -CFLAGS '-DENC -DSER -ffp-contract=off' chip.sv ../verify.cpp >encbuild 2>&1
cp ../b6.bin .
./encobj/Vencoder 10 18 100000 0 ../"$2" 0
