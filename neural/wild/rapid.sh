set -eu
name=$1
python compilegp.py "$name" >"$name.inc"
sed -e '1a #include "'$name'.inc"' -e 's/+wild(bits/+circuit(bits/' gp.h >"$name.h"
if [[ $name == raw* ]];then sed -i 's/int value(int ix){int16_t/int value(int ix){return circuit(bits(pk.ctx.m,pk.ctx.r,ix));int16_t/' "$name.h";fi
sed "s/gp.h/$name.h/" check.cpp >"$name.cpp"
g++ -std=c++17 -O3 -march=native -ffp-contract=off -fno-math-errno -fopenmp "$name.cpp" -o "$name.run"
OMP_NUM_THREADS=${4:-3} ./"$name.run" "$2" "$(($2+7))" "$3" "$name" >"$name.ev" 2>"$name.prog"
