set -eu
export FIXED=1 WEIGHTS=q8.bin
for ix in 214 245 328 394 432 453; do dS/obj/Vchip 20 1 16 5 32767 $ix 0 8;done
for job in "64 214 1" "8 367 1" "2048 382 1" "64 213 2";do dS/obj/Vchip 20 1 16 5 $job 8;done
