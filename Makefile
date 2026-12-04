# build the dst library, the four command-line tools and the tests
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2 -g
CPPFLAGS = -Iinclude

LIB_SRCS = src/circuit.cpp src/fault_simulator.cpp src/logic5.cpp src/podem.cpp
LIB_OBJS = $(LIB_SRCS:src/%.cpp=build/obj/%.o)
HEADERS = $(wildcard include/dst/*.hpp)

TOOLS = logicsim faultsim coverage atpg
TESTS = test_circuit test_fault_simulator test_podem

.PHONY: all check clean
all: $(addprefix build/,$(TOOLS))

# library objects, shared by every tool and test
build/obj/%.o: src/%.cpp $(HEADERS)
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -c $< -o $@

# tools: build/<name> from src/tools/<name>.cpp
build/%: src/tools/%.cpp $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LIB_OBJS) -o $@

build/tests/%: tests/%.cpp $(LIB_OBJS)
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(LIB_OBJS) -o $@

# tests run from the repo root (benchmark checks read circuits/)
check: $(addprefix build/tests/,$(TESTS))
	./build/tests/test_circuit tests/data/nand.net
	./build/tests/test_fault_simulator
	./build/tests/test_podem

clean:
	rm -rf build
