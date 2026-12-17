CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -O2

flood_app: src/main.cpp src/RBTree.cpp src/RBTree.h
	$(CXX) $(CXXFLAGS) -o flood_app src/main.cpp src/RBTree.cpp

run: flood_app
	cd data && ../flood_app

clean:
	rm -f flood_app
