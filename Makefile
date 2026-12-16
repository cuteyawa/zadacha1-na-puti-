CXX = g++
CXXFLAGS = -std=c++98 -O2 -Wall -Wextra -pedantic

all: route route_tree

route: main.cpp roads.cpp roads.h Makefile
	$(CXX) $(CXXFLAGS) main.cpp roads.cpp -o route

route_tree: main.cpp roads_tree.cpp roads.h Makefile
	$(CXX) $(CXXFLAGS) main.cpp roads_tree.cpp -o route_tree

test: tests.cpp roads.cpp roads_tree.cpp roads.h
	$(CXX) $(CXXFLAGS) tests.cpp roads.cpp -o tests
	$(CXX) $(CXXFLAGS) tests.cpp roads_tree.cpp -o tests_tree
	./tests
	./tests_tree

bench: bench.cpp roads.cpp roads_tree.cpp roads.h
	$(CXX) $(CXXFLAGS) bench.cpp roads.cpp -o bench
	$(CXX) $(CXXFLAGS) bench.cpp roads_tree.cpp -o bench_tree
	./bench
	./bench_tree

clean:
	rm -f route route_tree tests tests_tree bench bench_tree

.PHONY: all test bench clean
