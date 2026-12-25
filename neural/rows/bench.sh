set -eu
OMP_NUM_THREADS=5 ./eval 0 1e-9 base f32 f64 f128 q128-4 q128-5 q128-6 q128-7 q128-8 @5,8,1 @5,8,2 @6,8,1 @1,3,2 >main.ev 2>main.err
