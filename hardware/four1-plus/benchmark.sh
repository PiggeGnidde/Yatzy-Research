set -eu
d=$PWD
g++ -I"$1" -march=native -O3 -fopenmp eval.cpp -o eval
(cd "$1"; OMP_NUM_THREADS=5 "$d/eval" "$d" 20000 >"$d/result.txt")
