# Optional reconstruction of all direct-policy trials, after generating train.dat and building eval, mutate.
set -eu
export OPENBLAS_NUM_THREADS=1
for n in 600 1200 2100 4200;do
 python learn.py $n h
 python learn.py $n r
 bash map.sh $n
done
bash more.sh
for spec in "4200 6400 461" "3000 8400 381" "2100 12000 291" "3000 6400 361";do bash mix.sh $spec;done
for spec in "5000 8400 581" "4200 12000 491" "5000 6400 561";do
 set -- $spec
 cp h$1 h$3
 for z in 0 1 2 3;do cp r$2_$z r$3_$z;done
done
for spec in "461 70 12000 1.4" "461 71 12000 0.6" "361 72 12000 1.1" "381 73 12000 1.1" "2100 74 22000 0.8" "4200 75 25000 0.8" "581 76 26000 0.65" "491 77 26000 0.65" "561 78 26000 0.65";do
 ./mutate $spec
done
for n in 703 713 723 733 763 773 783;do bash map.sh $n;done
python cascade.py 210 14,11,10,9,12,7,5,4,3,2,1,8,6,13,0 a
python cascade.py 210 14,11,10,12,9,7,8,6,13,5,4,3,2,1,0 b
python cascade.py 210 14,11,10,9,12,7,8,5,4,3,2,1,0,6,13 c
./eval 6000 1 4200a 4200b 4200c
./eval 12000 1 743 753 763 773 783
