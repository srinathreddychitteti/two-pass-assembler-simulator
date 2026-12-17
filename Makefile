CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2

.PHONY: all run test clean

all: assembler simulator

assembler: assembler.cpp common.h
	$(CXX) $(CXXFLAGS) -o $@ assembler.cpp

simulator: simulator.cpp common.h
	$(CXX) $(CXXFLAGS) -o $@ simulator.cpp

# Assemble and run a program: make run PROGRAM=examples/sum.asm
PROGRAM ?= examples/countdown.asm
run: all
	./assembler $(PROGRAM) output.obj
	./simulator output.obj

test: all
	sh tests/run_tests.sh

clean:
	rm -f assembler simulator output.obj
