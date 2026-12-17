test:
	g++ -std=c++17 $(COVERAGE) BitArr.cpp tests/test_bitarray.cpp -lgtest_main -lgtest -pthread -o test_bitarray
	./test_bitarray

coverage: COVERAGE = --coverage
coverage: test
	gcov -r test_bitarray-BitArr.gcno

clean:
	$(RM) test_bitarray test_cov *.o *.gcno *.gcda *.gcov

.PHONY: test coverage clean
