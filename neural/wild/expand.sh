set -eu
sed -e '1a #include "raw.gp.inc"' -e 's/761819/629618/;s/p.value(ix\[i\])/circuit(bits(m,r,ix[i]))/;s/out.gap<2.5/out.gap<6.0/' pairs.cpp >refresh.cpp
sed -e 's/round<160/round<88/;s/-25.f,25.f/-4.f,4.f/g;s/shift<=16384/shift<=2048/;s/1+.075f/1+.25f/g' pure.cpp >second.cpp
bash build refresh
./refresh 5 150000 >second.dat
bash build second
./second second.dat 929 >second.gp 2>second.log
cat raw.gp second.gp >raw2.gp
python compilegp.py raw2.gp >raw2.inc
sed 's/raw.gp.inc/raw2.inc/' raw.gp.h >raw2.h
sed 's/raw.gp.h/raw2.h/' rawsim.cpp >rawsim2.cpp
bash synth.sh bare2 raw2.gp 5 0 &
bash build rawsim2
OMP_NUM_THREADS=3 ./rawsim2 5 12 15000 raw2.gp >raw2.ev
wait
