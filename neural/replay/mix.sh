set -eu
bash build screen
bash build play
export FIXED=1 DROP=3 OMP_NUM_THREADS=2
for f in p0 p2;do
for m in 63 32704 24512 8192;do
MASK=$m WEIGHTS=$f.txt ./screen 6000 >$f.$m.ev &
done
wait
done
