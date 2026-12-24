set -eu
for h in 24 26; do
 g++ -std=c++17 -O3 -fdata-sections -ffunction-sections -Wl,--gc-sections -march=native -mprefer-vector-width=512 -DHSIZE=$h predict.cpp -o "predict$h"
 if [ -f dense$h.bin ];then
 for i in 1 2 3;do
 ./predict$h dense$h.bin 65331 "$i" 0 111111111111111 | head -1
 done
 fi
done
