#!/bin/bash
set -eu
bash build game
./game
bash build samples
OMP_NUM_THREADS=9 ./samples
for n in 16 24 25 28 32 64; do
  bash compile $n
  threads=3; steps=16000
  case $n in
    25) steps=20000;;
    28) threads=4; steps=20000;;
    32) threads=4;;
    64) threads=9; steps=24000;;
  esac
  OMP_NUM_THREADS=$threads ./d$n $steps W$n 42
done
# base64 is the saved checkpoint at step 12000 of W64.
export OMP_NUM_THREADS=3 OMP_WAIT_POLICY=PASSIVE
bash pbuild 64
bash pbuild 32
./p64 10000 P64 17 base64 6500
./p64 10000 P8 17 base64 8000
./p64 6000 P6 13 P64 6300
./p64 10000 Micro 7 P6 5300
./p64 9000 Tiny 19 Micro 4600
./p32 10000 S32 17 W32 8500
./p32 9000 Slim 13 S32 6000
./p32 10000 Small 23 Slim 5300
./d24 11000 R24 12 W24
bash checkbuild 32
bash checkbuild 64
bash qrun 32 Small 5000
bash qrun 64 Tiny 4200
bash qref 32 Small 5300
bash qref 64 Tiny 4600
bash qfinal 64 Tiny 4450
bash qfinal 32 Slim 6000
bash qmid 64 TinyF 4300
bash qlow 64 TinyF 4000
