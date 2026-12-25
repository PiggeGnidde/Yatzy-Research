CXXFLAGS = -O3 -march=native -std=c++17 -fopenmp
export OMP_NUM_THREADS ?= 8
all: prim lik track probe
prim lik track: %: %.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math $< -o $@
probe: probe.cpp game.hpp
	$(CXX) $(CXXFLAGS) $< -o $@
fish: lik.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math -DNCARDS=136 $< -o $@
demo: all
	python3 demo.py
.PHONY: all demo
