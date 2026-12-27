set -eu
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module top "$1" end4.sv integration.cpp >fullbuild.log 2>&1
obj_dir/Vtop >integration.txt
cat integration.txt
