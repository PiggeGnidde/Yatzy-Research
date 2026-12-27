set -eu
bash build later
export OMP_NUM_THREADS=1
for set in 'm001fff m004fff m010fff m040fff m008fff m080fff' 'm015fff m055fff m155fff m0fffff m0f5fff m045fff';do
 for f in $set;do ./later 5500 $f 2 >$f.late & done;wait
done
