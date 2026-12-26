set -eu
export FIXED=1 WEIGHTS=q6.bin
for ix in 214 245 328 394 432 453; do dL/obj/Vchip 20 1 16 5 32767 $ix 0 8;done
for job in "64 214 1" "8 367 1" "2048 382 1" "64 213 2";do dL/obj/Vchip 20 1 16 5 $job 8;done
