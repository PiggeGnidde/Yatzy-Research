#!/bin/bash
set -eu
for t in red blue; do
 g++ -O3 -std=c++17 -Dact=${t}1 -c $t/v1.cpp -o $t/one.o
done
g++ -O3 -std=c++17 match.cpp red/one.o blue/one.o -o train
./train > train.csv
if [ "${1:-}" = train ]; then exit; fi
for t in red blue; do
 g++ -O3 -std=c++17 -Dact=${t}2 -c $t/v2.cpp -o $t/two.o
done
g++ -O3 -std=c++17 -DFINAL match.cpp {red,blue}/{one,two}.o -o test
./test > test.csv 2> paired.txt
g++ -O3 -std=c++17 probe.cpp {red,blue}/{one,two}.o -o probe
./probe > probes.csv
g++ -O3 -std=c++17 posterior.cpp {red,blue}/{one,two}.o -o posterior
./posterior > posterior.csv
