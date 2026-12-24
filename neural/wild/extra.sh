set -eu
cd "$1"
for i in 0 1 2 3;do
 ./obj/Vchip "$3" "$(($3+7))" 14 $((900+i*20)) ../"$2" 0 >more$i 2>&1 &
done
wait
cat more[0-3]
test "$(grep -l 'chip PASS' more[0-3] |wc -l)" = 4
