set -eu
d=$PWD
g++ -I"$1" -O3 -march=native learn.cpp -o learn
cd "$1"
"$d/learn" <"$d/train.bin" >"$d/res.hex"
