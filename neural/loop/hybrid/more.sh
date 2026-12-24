set -eu
bash build check
for fb in 1 0;do OMP_NUM_THREADS=3 ./check $fb 4 5 12 1e-10 five3.loop >h3/$fb.ev 2>h3/$fb.prog &done
wait
