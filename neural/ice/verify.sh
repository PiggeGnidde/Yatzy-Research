set -eu
cd d$1
python ../verify.py
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module pair --Mdir obj pair.sv ../check.cpp >build.log 2>&1
obj/Vpair "$2" >test.log
