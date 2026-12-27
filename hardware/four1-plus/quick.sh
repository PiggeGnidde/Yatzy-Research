set -eu
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module helper --Mdir quickobj terminal.sv plus.sv quick.cpp >quick.log 2>&1
quickobj/Vhelper <vectors.txt >quick.txt
