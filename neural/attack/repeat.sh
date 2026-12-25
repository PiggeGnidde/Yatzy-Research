set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for f in bonus.h model.h raw.h both.h game.cpp teach.h build cec.py area.py g64-16pfr jbase base.sv b4 gen.py dp.cpp test.sh;do cp "../swift/$f" .;done
for p in game collect evolve dp;do bash build "$p";done
./game
./collect 26000 > data
for x in first both bonus;do OMP_NUM_THREADS=2 ./evolve "$x" <data >"$x" 2>"$x.log" & done
wait
./dp 1e-9 11 0 36 0-0-12 >bonus.ev
./dp 1e-9 11 0 36 12-0-0 0-4-3 >first.ev
./dp 1e-9 11 0 36 0-6-0 0-6-3 >mixed.ev
./dp 1e-9 11 0 36 0-8-12 0-8-3 >eight.ev
./dp 1e-9 11 0 36 0-12-12 0-12-3 >final.ev
./dp 1e-9 11 0 36 12-12-12 12-8-3 >split.ev
while read -r id spec;do bash map.sh "$id" "$spec";done <variants
python area.py >area.txt
bash test.sh F 0-12-12 24 0
bash test.sh H 12-12-12 18 0
python results.py >front.csv
bash build example
./example >example.log
dH/obj/Vchip 12-12-12 1 0 16125 0 case >dH/example.log
