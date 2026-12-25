set -eu
export OMP_NUM_THREADS=${OMP_NUM_THREADS:-6}
bash build game
./game
bash build newcheck
./newcheck 101212 2 4 1e-9 three
for name in plus1 plus3 plus0; do
  read -r -a spec < "$name/config"
  bash map.sh "$name" "${spec[@]}"
  grep -q 'Networks are equivalent' "$name/summary"
  bash validate.sh "$name" 2
done
bash enc.sh plus1 three 4 '-DDIGIT -DMULTI' 3
python cycles.py
bash build cycles
./cycles
