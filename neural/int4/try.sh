set -eu
g++ -std=c++17 -O3 -fdata-sections -ffunction-sections -Wl,--gc-sections -march=native -mprefer-vector-width=512 predict.cpp -o predict
g++ -std=c++17 -O3 -fdata-sections -ffunction-sections -Wl,--gc-sections -march=native -mprefer-vector-width=512 -DPOW2 -DHEADER='"net.h"' predict.cpp -o predict496
for i in 1 2 3;do
 ./predict frozen.bin 65331 "$i" 0 111111111111111 | head -1
 ./predict496 locked.bin 65331 "$i" 0 111111111111111 | head -1
done
