set -eu
./polish g64-0 g64-0p 0.4 2>logg64-0p
./first g64-0p g64-0pf 0.15 2>logg64-0pf
./polish g64-0pf g64-0pfr 2 2>logg64-0pfr
bash map.sh g64-0pfr &
OMP_NUM_THREADS=3 ./exact 1e-9 g64-0pfr >control.ev
wait
