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

# Check that the CLI accepts valid arguments and rejects incomplete runs.
check: build/fault_simulator
	./build/fault_simulator --help
	! ./build/fault_simulator --all --output build/example.txt tests/small.net 11
