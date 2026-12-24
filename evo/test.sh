set -eu
g++ -std=c++17 -O3 -march=native -fopenmp sim.cpp -o sim
./sim "${1:-1000000}" 96103271 a3/3-5.w a1/5-10.w a3/0-15.w a2/6-20.w a3/0-30.w a3/1-50.w a3/2-55.w a3/4-100.w a3/1-40.w a3/2-45.w a3/6-48.w a3/0-52.w a3/2-49.w a3/2-51.w a3/2-53.w a3/2-54.w
