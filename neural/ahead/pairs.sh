set -eu
for pair in '5 6' '9 10' '12 17' '18 20' '24 33' '34 36' '40 63';do
 read -r a b <<< "$pair";OMP_NUM_THREADS=1 ./subset jbase 11 "$a" "$b" >mask$a.log &
done
wait
