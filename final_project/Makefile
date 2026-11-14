# Build the PODEM test generator. Reuses the Part 1 circuit parser and the
# Part 2 deductive fault simulator (used to verify every generated vector).
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -g
CPPFLAGS = -Iinclude -I../p1/include -I../p2/include

LIB_SRCS = src/logic5.cpp src/podem.cpp ../p2/src/fault_simulator.cpp ../p1/src/circuit.cpp
LIB_DEPS = $(LIB_SRCS) include/logic5.hpp include/podem.hpp \
           ../p2/include/fault_simulator.hpp ../p1/include/circuit.hpp

.PHONY: all check required
all: build/podem

build:
	mkdir -p build

build/podem: src/main.cpp $(LIB_DEPS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp $(LIB_SRCS) -o $@

build/test_podem: tests/test_podem.cpp $(LIB_DEPS) | build
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests/test_podem.cpp $(LIB_SRCS) -o $@

check: build/test_podem
	./build/test_podem

# Generate and verify tests for all 32 faults listed in the project brief.
required: build/podem
	./scripts/run_required.sh
