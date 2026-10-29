# Build the fault simulator tools using the existing circuit parser.
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude -I../p1/include

LIB_SRCS = src/fault_simulator.cpp ../p1/src/circuit.cpp
LIB_DEPS = $(LIB_SRCS) include/fault_simulator.hpp ../p1/include/circuit.hpp

.PHONY: all check
all: build/fault_simulator build/random_coverage

build:
	mkdir -p build

build/fault_simulator: src/main.cpp $(LIB_DEPS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp $(LIB_SRCS) -o $@

build/random_coverage: src/random_coverage.cpp $(LIB_DEPS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/random_coverage.cpp $(LIB_SRCS) -o $@

build/test_fault_simulator: tests/test_fault_simulator.cpp $(LIB_DEPS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_fault_simulator.cpp $(LIB_SRCS) -o $@

check: build/test_fault_simulator
	./build/test_fault_simulator
