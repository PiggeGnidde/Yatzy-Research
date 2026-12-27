set -eu
mkdir -p $1
verilator-cli --cc --exe --build -j 3 -Wno-fatal --top-module chip --Mdir $1 $2 check.cpp >$1/build.log 2>&1
seq 0 17 | xargs -P 3 -I@ $1/Vchip @ $3 >$1/unsorted
sort -n $1/unsorted >$1/test
cat $1/test
