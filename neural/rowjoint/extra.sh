set -eu
export FIXED=1
for d in S L;do
 cp d$d/weights.hex weights.hex
 if [ "$d" = S ];then export WEIGHTS=q8.bin;else export WEIGHTS=q6.bin;fi
 for job in "16640 210 1" "96 441 1" "16640 215 2";do d$d/obj/Vchip 20 1 16 5 $job 8;done >d$d/extra.log
done
