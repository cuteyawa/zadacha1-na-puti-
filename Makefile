CXX = g++
CXXFLAGS = -std=c++98 -O2 -Wall -Wextra -pedantic

route: main.cpp roads.cpp roads.h
	$(CXX) $(CXXFLAGS) main.cpp roads.cpp -o route

test: tests.cpp roads.cpp roads.h
	$(CXX) $(CXXFLAGS) tests.cpp roads.cpp -o tests
	./tests

bench: bench.cpp roads.cpp roads.h
	$(CXX) $(CXXFLAGS) bench.cpp roads.cpp -o bench
	./bench

clean:
	rm -f route tests bench

.PHONY: test bench clean
