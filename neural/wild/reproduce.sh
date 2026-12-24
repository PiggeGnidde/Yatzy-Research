set -eu
# In a fresh working copy, train or use the supplied models.
if [ "${1:-}" = train ]; then
 for t in game samples pairs learn naked pure sim;do bash build "$t";done
 ./game
 ./samples
 for j in 4 5;do
 ./pairs "$j" 200000 >"$j.dat"
 for seed in 77 209;do ./learn "$j.dat" "$seed" >"t$j-$seed";done
 done
 bash screen.sh
 for n in 0 8 10 12;do head -"$n" t5-209 >v$n;done
 ./naked >raw.dat
 ./pure raw.dat 15 >raw.gp
 bash pure.sh
 bash expand.sh
fi
for spec in 'run8 v8 5 0 7' 'run0 v0 5 0 7' 'small q5-209-6 5 0 6' 'odd q4-77-24 4 0 6' 'bare2 raw2.gp 5 1 256';do
 set -- $spec
 python make.py "$2" "$3" 2 >"$1/chip.sv"
 (cd "$1";python ../cec.py >proof 2>&1;grep 'Networks are equivalent' proof)
 bash test.sh "$@"
 if [ "$1" != run0 ] && [ "$1" != bare2 ];then bash extra.sh "$1" "$2" "$3";fi
 if [ "$1" = run8 ] || [ "$1" = odd ];then (cd "$1";./obj/Vchip "$3" "$(($3+7))" 3 504 ../"$2" 0);fi
 bash rapid.sh "$2" "$3" "$(if [ "$4" = 1 ];then echo 1e-9;else echo 1e-10;fi)"
done
bash rapid.sh blank4 4 1e-10
bash encoder.sh small q5-209-6
