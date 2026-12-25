set -eu
echo "bits,op,NAND2,INV,DFF,GE"
for t in 8.mul 12.mul 16.mul 16.mac 32.add 12.iq 13.iq 16.iq 12.fir 32.mul;do
 python bench.py ${t%.*} ${t#*.} >$t
 awk -v t="${t/./,}" '/=== bench ===/{n=i=d=0} /\$_NAND_$/ {n=$1} /\$_NOT_$/ {i=$1} /\$_DFF_P_$/ {d=$1} END{print t","n","i","d","n+i+9*d}' $t
done
