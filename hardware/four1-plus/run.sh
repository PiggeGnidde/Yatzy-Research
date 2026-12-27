set -eu
d=$PWD
g++ -I"$1" -march=native -O3 -fopenmp eval.cpp -o eval
(cd "$1"; "$d/eval" "$d" 0 </dev/null)
g++ -I"$1" -march=native -O3 -fopenmp train.cpp -o train
(cd "$1"; OMP_NUM_THREADS=5 "$d/train" 24000 >"$d/train.bin")
bash learn.sh "$1"
(cd "$1"; OMP_NUM_THREADS=6 "$d/eval" "$d" 20000 >"$d/result.txt")
