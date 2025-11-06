CXX = g++
CXXFLAGS = -Wall -std=c++17

all: calc

calc: main.o validator.o arithmetic.o
	$(CXX) $(CXXFLAGS) -o calc main.o validator.o arithmetic.o

main.o: main.cpp validator.h arithmetic.h
	$(CXX) $(CXXFLAGS) -c main.cpp

validator.o: validator.cpp validator.h
	$(CXX) $(CXXFLAGS) -c validator.cpp

arithmetic.o: arithmetic.cpp arithmetic.h
	$(CXX) $(CXXFLAGS) -c arithmetic.cpp

clean:
	rm -f *.o calc
