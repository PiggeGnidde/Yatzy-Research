set -eu
python prepare.py
for a in tfirst tpolish teval texact;do bash build $a & done
wait
b=g64-16pfr
echo "$b $b" >base
for cost in 0 1 4 16 64;do
(
 ./tfirst $b gA$cost $cost 1 $b 2>logA$cost
 echo "$b gA$cost" >a$cost
 ./tpolish gA$cost gB$cost $((cost*6)) 1 $b 2>logB$cost
 echo "$b gB$cost" >b$cost
) &
done
./tfirst $b gR 4 0 $b 2>logR &
wait
./tpolish gR gK 24 0 $b 2>logK
for cost in 0 1 4 16 64;do echo "gK gB$cost" >c$cost;done
OMP_NUM_THREADS=6 ./teval 3500 590000 base [abc][0-9] [abc][16][64] >screen
