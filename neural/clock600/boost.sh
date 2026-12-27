set -eu
python boost.py "$@"
for f in "$@";do bash mapnew.sh $f & done; wait
