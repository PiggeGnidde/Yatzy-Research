set -eu
printf 'id\tEV\n' > verified.tsv
awk '{print "r28\t"$2}' ex28 >>verified.tsv
awk '{print "b3\t"$2}' ex3 >>verified.tsv
awk '{print "b4\t"$2}' ex4 >>verified.tsv
awk '{print "b6\t"$2}' ex6 >>verified.tsv
python3 chart.py
