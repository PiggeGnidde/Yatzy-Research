set -eu
d=d$1;shift
(cd $d;verilator-cli --cc --exe --build -j 2 -Wno-fatal --top-module chip --Mdir obj chip.sv ../check.cpp -CFLAGS '-std=c++17 -fopenmp' -LDFLAGS '-fopenmp' >build.log 2>&1)
"$d"/obj/Vchip "$@" >$d/test.log

