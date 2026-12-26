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

lik3: lik.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math -DPAR_POLICY $< -o $@
prim3: prim.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math -DPAR_POLICY $< -o $@
recover3: lik.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math -DPAR_POLICY -DNCARDS=136 $< -o $@
recovery: prim3 recover3
	python3 recovery.py
.PHONY: recovery
visits3: lik.cpp model.hpp game.hpp
	$(CXX) $(CXXFLAGS) -ffast-math -DPAR_POLICY -DVISITS $< -o $@

priority: priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) $< -lgmpxx -lgmp -o $@
