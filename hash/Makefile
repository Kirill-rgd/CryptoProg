CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS = -lcryptopp

all: hasher

hasher: main.o
	$(CXX) $(CXXFLAGS) -o hasher main.o $(LDFLAGS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o hasher
