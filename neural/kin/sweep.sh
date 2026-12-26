set -eu
for scheme in x xf z;do
 for n in 0 1 2 10;do bash map.sh ${scheme}${n} $scheme $n & done
 wait
done
python area.py
