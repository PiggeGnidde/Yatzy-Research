set -eu
bash compile
bash ce
python3 evolve.py | tee generations
python3 long.py
python3 bigger.py
python3 bridge.py
python3 pack.py population.csv refit.csv bigger.csv bridge.csv
python3 validate.py
