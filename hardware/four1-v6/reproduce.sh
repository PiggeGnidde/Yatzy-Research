set -eu
export D=${D:-../../neural/clock600}
PC=${PC:-../four1-pc}
P=$PWD
python extract.py "$PC/engine.out.js"
python pack.py "$D/V"
bash build release
(cd "$D"; OMP_NUM_THREADS=5 "$P/release" "$P" 50000) >holdout.txt
bash final.sh "$D"
bash target.sh "$D"
python web.py "$PC/Four1-v3.html" Four1-v6.html
python testweb.py Four1-v6.html
bash route.sh
