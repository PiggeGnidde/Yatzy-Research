set -eu
d=$PWD
python target.py | (cd "$1"; "$d/release" "$d" 0) |awk 'NR%2==1{prev=$0;x=$6;next} $6!=x&&count++<6{print prev;print $0}' >changed.txt
test "$(wc -l <changed.txt)" = 12
allobj/Vtop <changed.txt >changed-check.txt
