#!/bin/bash
set -eu
if [ "${1:-}" = train ]; then
 bash play.sh train red/v1.cpp blue/v1.cpp 5000 240101 1
 python3 stats.py train >training.csv
 python3 learn.py > learning.csv
 python3 same.py > same.csv
 exit
fi
runpair(){
 bash play.sh "$1" "$2" "$3" 20000 240102 0
}
python3 control.py
runpair control red/control.cpp blue/v1.cpp & e=$!
runpair old red/v1.cpp blue/v1.cpp & a=$!
runpair new red/v2.cpp blue/v2.cpp & b=$!
runpair redBase red/v2.cpp base.cpp & c=$!
runpair blueBase blue/v2.cpp base.cpp & d=$!
wait "$a";wait "$b";wait "$c";wait "$d";wait "$e"
if cmp -s red/v1.cpp red/v2.cpp; then cp tmp/old.csv tmp/redChange.csv; else runpair redChange red/v2.cpp blue/v1.cpp; fi
if cmp -s blue/v1.cpp blue/v2.cpp; then cp tmp/old.csv tmp/blueChange.csv; else runpair blueChange red/v1.cpp blue/v2.cpp; fi
python3 stats.py old new redChange blueChange redBase blueBase control > results.csv
for n in old new; do
 echo 'team,round,tested,historyChangedAction,randomChangedAction' > $n-probes.csv
 cat tmp/$n.log >> $n-probes.csv
done
