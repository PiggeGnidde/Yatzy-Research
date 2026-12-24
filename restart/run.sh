#!/bin/bash
set -eu
export OMP_NUM_THREADS=8
for file in solve open late;do
 g++ -std=c++17 -O3 -march=native -fopenmp "$file.cpp" -o "$file"
done
cp solve fixed
(./fixed 340 0 1;./fixed 340 1 8000 10000 12000; ./fixed 320 0 1;./fixed 320 1 600 800;./fixed 300 0 1;./fixed 300 1 180 230) >first
python3 roots.py >nodrop
python3 restart.py >drop
for g in 340 320 300;do
 for c in 0 2;do
 r=$(awk -v v=$g -v c=$c '$1=="root"&&$2==v&&$4==c{print $5}' drop)
 ./open "$g" "$r" "$c" >out${g}_$c
 ./late "$r" >late${g}_$c
 done
done
python3 simple.py
./fixed 340 1 7916.3 7916.7 >slopes
./fixed 320 1 561.78 561.83 >>slopes
./fixed 300 1 200.10 200.13 >>slopes
python3 report.py
