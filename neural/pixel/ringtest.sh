set -eu
d=dpack$1;cp $d/weights.hex weights.hex
export FIXED=1 WEIGHTS=r32_16_8.txt DROP=$1
bash test.sh pack$1 20 1 16 5
for ix in 214 245 328 394 432 453; do $d/obj/Vchip 20 1 16 5 32767 $ix 0 8;done >$d/more.log
for job in "64 214 1" "8 367 1" "16640 210 1" "96 441 1" "16640 215 2";do $d/obj/Vchip 20 1 16 5 $job 8;done >>$d/more.log
