# Build the fault simulator command-line tool using the existing circuit parser.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude -I../p1/include

.PHONY: all check
all: build/fault_simulator

build:
	mkdir -p build

build/fault_simulator: src/main.cpp src/fault_simulator.cpp include/fault_simulator.hpp ../p1/src/circuit.cpp ../p1/include/circuit.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp src/fault_simulator.cpp ../p1/src/circuit.cpp -o $@

# Exercise gate propagation, reconvergent paths, and fault selection.
build/test_fault_simulator: tests/test_fault_simulator.cpp src/fault_simulator.cpp include/fault_simulator.hpp ../p1/src/circuit.cpp ../p1/include/circuit.hpp | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_fault_simulator.cpp src/fault_simulator.cpp ../p1/src/circuit.cpp -o $@

check: build/fault_simulator build/test_fault_simulator
	./build/fault_simulator --help
	./build/test_fault_simulator
