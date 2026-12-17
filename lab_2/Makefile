CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic -Isrc
STEPS ?= 200
DELAY ?= 0.3

.PHONY: all test clean autogame

all: life

life: $(wildcard src/*.cpp src/*.h)
	$(CXX) $(CXXFLAGS) src/*.cpp -o life

test: tests.cpp $(wildcard src/*.cpp src/*.h)
	$(CXX) $(CXXFLAGS) tests.cpp src/Console.cpp src/Field.cpp src/Game.cpp src/Rule.cpp src/LifeParser.cpp -lgtest -lgtest_main -pthread -o life_tests
	./life_tests

autogame: life
	@(for i in $$(seq 1 $(STEPS)); do echo tick; sleep $(DELAY); done; echo exit) | ./life $(FILE)

auto-%: life
	@(for i in $$(seq 1 $(STEPS)); do echo tick; sleep $(DELAY); done; echo exit) | ./life examples/$**.life

clean:
	rm -f life life_tests