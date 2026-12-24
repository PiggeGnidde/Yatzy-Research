set -eu
bash build game && ./game
bash build samples && ./samples
bash build start
OMP_NUM_THREADS=7 ./start 64000 seedA 912
export OMP_WAIT_POLICY=PASSIVE
for n in warmB warmC warmE;do bash build "$n";done
OMP_NUM_THREADS=5 ./warmB 72000 seedB 140
OMP_NUM_THREADS=4 ./warmC 64000 seedC 548
OMP_NUM_THREADS=3 ./warmE 44000 seedE 661
# seedD is checkpoint m2 from the preceding int4 study.
