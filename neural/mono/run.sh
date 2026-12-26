set -eu
export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=5
bash build game
./game
bash build eval
if [ "${1:-}" = train ]; then
 bash build samples
 ./samples >pairs
 python fit.py evo >evo.log
 for job in 'plain 8 1 0 0' 'full 8 4 8 0' 'tiny 4 4 4 0' 'mid 6 4 6 0' e0 e1 e2 'deep 8 12 8 0' 'w12 12 3 6 0' 'w16 16 3 6 0' 'r16 16 3 12 5824' 'wide 16 4 16 0' 'nop 16 1 0 0';do
  python fit.py $job >${job%% *}.log
 done
fi
./eval 2400 442000 plain tiny mid full e0 e1 e2 >screen
./eval 2400 442000 deep e2:1 e2:2 e2:4 e2:8 e2:16 >loops
./eval 2400 442000 w12 w16 r16 wide nop >wide.ev
for n in plain tiny mid full e0 e1 e2 deep w12 w16 r16 wide nop;do bash map.sh $n;done
python area.py >area.txt
python ranknets.py >parents
if [ "${1:-}" = train ];then
 while read -r n h t f k;do python fit.py "$n" "$h" "$t" "$f" "$k" >$n.log;done < <(tail -n+2 parents)
fi
sed '1s/^8 3 /8 1000 /' e2.net >long.net
for n in child{0..4} long;do bash map.sh $n;done
python area.py >area.txt
./eval 2400 442000 child{0..4} >child.ev
python ranknets.py child.ev
./eval 6000 4823000 plain e2 e2:1 full r16 r16:1 nop >final.ev
./eval 6000 4823000 child1 child1:1 child1:2 child1:4 >more.ev
./eval 200 845000 e2 long >long.ev
for n in tiny e2 plain;do bash check.sh "$n" "$n" 40;done
bash check.sh r16 r16 24
for n in child1 nop;do bash check.sh "$n" "$n" 32;done
bash check.sh long long 2
