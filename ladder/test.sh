set -eu
n=${1:-1000000}
flags="-std=c++17 -O3 -march=native -fopenmp"
g++ $flags sim.cpp -o simA
g++ $flags -DHUMAN sim.cpp -o simB
g++ $flags churn.cpp -o churn
./simA "$n" 7342026 A/6-{5,10,15,20,30,50,60,100}.w > rerunA
./simB "$n" 7342026 B/4-*.w > rerunB
./churn > rerun_churn.csv
