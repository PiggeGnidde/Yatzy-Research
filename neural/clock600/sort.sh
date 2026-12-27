set -eu
sed 's/shuffle(hand.begin(),hand.end(),gen);/if(getenv("DESC"))reverse(hand.begin(),hand.end());/' later.h >sorted.h
sed 's/later.h/sorted.h/' fresh.cpp >sorted.cpp
bash build sorted
OMP_NUM_THREADS=3 ./sorted 22000 m015fff 2 >ascending.mc &
OMP_NUM_THREADS=3 DESC=1 ./sorted 22000 m015fff 2 >descending.mc &
wait
