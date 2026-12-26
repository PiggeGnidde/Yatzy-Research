set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for x in game evaluate data evolve find;do bash build "$x";done
if [ "${1:-}" = train ]; then
 ./game
 cp old programs
 for s in 36 216 5; do
  ./data 6500 "$s" >obs$s 2>data$s.log
  ./evolve <obs$s >new$s 2>train$s.log
 done
 cat old new36 new216 new5 |sed '/^$/d' >programs
fi
./evaluate 1e-9 11 16 216 8 10 12 >a.ev
./evaluate 1e-9 11 16 36 8 5 >b.ev
./evaluate 1e-9 11 16 5 8 0 >p.ev
./evaluate 1e-9 11 16 5 8 15 18 >e.ev
for pair in 'A 10 216' 'B 5 36' 'C 12 216' 'D 13 216';do GEN=bounded bash map.sh $pair;done
for pair in 'P 0' 'E 15' 'F 18';do GEN=exact bash map.sh $pair;done
for pair in '15 5' '18 5' '10 216' '5 36';do ./find $pair >cases${pair%% *};done
python area.py >area.txt
python bound.py >bound.log
python report.py >results-new.csv
bash probe.sh
