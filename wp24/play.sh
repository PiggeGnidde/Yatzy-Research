#!/bin/bash
set -eu
name=$1
mkdir -p tmp
g++ -std=c++17 -O3 -Dact=firstbot -c "$2" -o tmp/$name.1.o
g++ -std=c++17 -O3 -Dact=secondbot -c "$3" -o tmp/$name.2.o
g++ -std=c++17 -O3 arena.cpp tmp/$name.{1,2}.o -o tmp/$name
tmp/$name "$4" "$5" "$6" > tmp/$name.csv 2> tmp/$name.log
