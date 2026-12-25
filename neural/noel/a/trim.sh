set -eu
bash build prune
./prune 600083 3 6 10 15 20 30 40 60
./prune 410083 3 8 15 20
for n in 5600083{3,6,10,15,20,30,40,60} 5410083{3,8,15,20};do
 python compact.py $n
 wc -l h${n}9
done
OMP_NUM_THREADS=5 ./eval 5000 1 5600083{3,6,10,15,20,30,40,60}9 5410083{3,8,15,20}9 >pruned.log
