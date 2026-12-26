set -eu
bash test.sh E 15 1 16 5 64 214 1 8
for job in "64 213 2" "8 367 1" "2048 382 1" "8 369 2";do dE/obj/Vchip 15 1 16 5 $job 8 >>dE/test.log;done
