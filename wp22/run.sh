#!/bin/bash
set -eu
for team in red blue; do
 g++ -std=c++17 -O3 judge.cpp "$team/bot.cpp" -o "$team/judge"
 "./$team/judge" > "$team/scores.txt" 2> "$team/check.txt"
done
python3 stats.py
