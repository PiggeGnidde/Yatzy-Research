set -eu
cp "$2" game.cpp
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module end4 end4.sv test.cpp >compile.log 2>&1
obj_dir/Vend4 "$1" |tee result.txt
grep -q PASS result.txt
