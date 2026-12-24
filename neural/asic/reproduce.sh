set -eu
# Run in a writable copy.
bash build check
bash validate.sh
bash more.sh
python search.py >search.log
python narrow.py >narrow.log
cp chip.sv main50/chip.sv
python refine.py >winner.txt
./check 5 12 1e-11 b6.bin >tight
python whole.py opt >opt.log
bash enc.sh
bash sercheck.sh
bash full.sh
