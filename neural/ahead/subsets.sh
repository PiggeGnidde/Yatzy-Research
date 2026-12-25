set -eu
bash build subset
for pair in '1 2' '4 8' '16 32' '7 56' '48 3' '15 60';do
 read -r a b <<< "$pair";OMP_NUM_THREADS=1 ./subset jbase 11 "$a" "$b" >mask$a.log &
done
wait
