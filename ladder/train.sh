set -eu
mkdir -p training-run/{dist,A,B}
cd training-run
cp -r ../seeds .
for f in solve samples backwards integer; do
 g++ -std=c++17 -O3 -march=native -fopenmp ../$f.cpp -o $f
 ./$f > $f.log
done
