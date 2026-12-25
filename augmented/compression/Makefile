CXXFLAGS = -O3 -std=c++17 -march=native -fopenmp
LDLIBS = -lgmpxx -lgmp

all: exact dense distinguish cert

cert: CXXFLAGS += -flax-vector-conversions
exact dense distinguish cert: %: %.cpp game.hpp
	$(CXX) $(CXXFLAGS) $< $(LDLIBS) -o $@
dense: exact.cpp

check: exact dense distinguish
	python3 validate.py ./exact
	python3 crosscheck.py
	./exact < contrast.txt | diff -u contrast.out -
	./distinguish | diff -u count.txt -
	head -2 cases.txt | ./exact | diff -u exact.txt -
	for n in 1 2 3; do sed -n "$${n}p" cases.txt | ./dense; done | diff -u dense.txt -
	./dense < special.txt | diff -u special.dense -
	./dense < wide.txt | diff -u wide.dense -

bounds: cert
	./cert lower | diff -u lower.txt -
	./cert upper | diff -u upper.txt -

.PHONY: all check bounds large

large: dense
	./dense < twelve.txt | diff -u twelve.dense -
