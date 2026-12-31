CXX := g++
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Iinclude/ps

.PHONY: run clean

build/test_main: examples/main.cpp
	mkdir -p build
	$(CXX) $(CXXFLAGS) examples/main.cpp -o build/test_main

run: build/test_main
	./build/test_main

clean:
	rm -rf build