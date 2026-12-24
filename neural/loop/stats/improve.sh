set -eu
bash build train
bash build refresh
./refresh 5 90000 s42.loop >s42.dat
for j in 38 14;do
(./train s42.dat 2 $j 25 s42.loop >a$j.fix 2>a$j.log
cat s42.loop a$j.fix >a$j.full
for n in 47 49 51 53 55 60;do head -$n a$j.full >a$j.$n;done
OMP_NUM_THREADS=2 ./sim 1 4 0 0 4500 a$j.{47,49,51,53,55,60} >a$j.scan)&done
wait
