set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
for p in game fit samples screen dp deep worst; do bash build "$p"; done
./game
./fit 32000
./samples >samples.sv
./screen 3200 base b2 b4 b8 >screen.log
./dp 1e-9 11 0 36 b4 b8 base >direct.ev
./dp 1e-9 11 32 0 b4 >full.ev
./dp 1e-9 11 3 36 b4 >swift.ev
./deep 1e-9 3 5 b4 b8 >deep.ev
bash map.sh direct direct bonus
bash map.sh eight direct bonus eight
bash map.sh full full bonus
bash map.sh plain select
bash map.sh swift select bonus
python area.py >area.txt
bash test.sh direct b4 40 0
bash test.sh eight b8 24 0
bash test.sh swift b4 1 3 32767
dswift/obj/Vchip b4 5 3 3 >dswift/small.log
dswift/obj/Vchip b4 1 3 32767 "$(./worst)" >dswift/worst.log
