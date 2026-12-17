CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2
COMMON = csv_reader.cpp csv_reader.h csv_parser.h tuple_print.h

.PHONY: all test check clean
all: csv_parser

csv_parser: main.cpp $(COMMON)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) main.cpp csv_reader.cpp $(LDFLAGS) -o $@

csv_tests-san: CXXFLAGS += -g -fsanitize=address,undefined -fno-sanitize-recover=undefined -no-pie
csv_tests csv_tests-san: tests.cpp $(COMMON)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) tests.cpp csv_reader.cpp $(LDFLAGS) -o $@

test: csv_tests
	./csv_tests

check: csv_tests-san
	./csv_tests-san

clean:
	$(RM) csv_parser csv_tests csv_tests-san
