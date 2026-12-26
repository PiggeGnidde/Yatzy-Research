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

policies: priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DSAVE_POLICY priority.cpp -lgmpxx -lgmp -o $@
policy.bin: policies
	./policies
mixture: mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) mixture.cpp -o $@
surface5: surface5.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) surface5.cpp -o $@
v5: policy.bin mixture surface5
.PHONY: v5
.DELETE_ON_ERROR:

lapse: lapse.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) lapse.cpp -o $@
sim6: sim6.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) sim6.cpp -o $@
v6: policy.bin lapse sim6
.PHONY: v6

policies7: priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 -DSAVE_POLICY priority.cpp -lgmpxx -lgmp -o $@
lapse7: lapse.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 lapse.cpp -o $@
sim7: sim6.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 sim6.cpp -o $@
v7: policy.bin policies7 lapse7 sim7
.PHONY: v7

policies8: priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 -DV8 -DSAVE_POLICY priority.cpp -lgmpxx -lgmp -o $@
opening8: priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 -DV8 -DOPEN8 priority.cpp -lgmpxx -lgmp -o $@
sim8: sim6.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 -DV8 sim6.cpp -o $@
switch8: switch8.cpp lapse.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 switch8.cpp -o $@
v8: switch8 policies8 opening8 lapse7 sim8
.PHONY: v8

tables9: tables9.cpp priority.cpp game.hpp
	$(CXX) $(CXXFLAGS) tables9.cpp -lgmpxx -lgmp -o $@
time9: time9.cpp row9.hpp lapse.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 time9.cpp -o $@
sim9: sim6.cpp row9.hpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 -DV8 -DV9 sim6.cpp -o $@
v9: tables9 time9 sim9
.PHONY: v9

time10: time10.cpp row9.hpp lapse.cpp mixture.cpp game.hpp
	$(CXX) $(CXXFLAGS) -DV7 time10.cpp -o $@
v10: v9 time10
.PHONY: v10
