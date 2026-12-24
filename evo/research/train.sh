set -eu
mkdir -p rerun/dist rerun/a3
cp -r a2 rerun/
cd rerun
for file in solve samples prune; do
 g++ -I.. -O3 -march=native -fopenmp -std=c++17 ../research/$file.cpp -o $file
 ./$file
done
