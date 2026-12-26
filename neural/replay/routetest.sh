set -eu
d=d$1;cp $d/weights.hex weights.hex
export FIXED=1 WEIGHTS=p0.txt DROP=3 MASK=$1 ROUTE=1
bash test.sh "$1" 20 1 16 5
for ix in 214 245 328 394;do "$d"/obj/Vchip 20 2 16 5 32767 $ix 0 8;done >$d/more.log
for j in 214 441 210 453;do "$d"/obj/Vchip 20 1 16 5 "$2" $j 1 8;done >>$d/more.log
"$d"/obj/Vchip 20 1 16 5 "$2" "${3:-215}" 2 8 >>$d/more.log
