CXX = g++
CXXFLAGS = -std=c++17 -Wall
LDFLAGS = -lcryptopp

all: cipher_prog

cipher_prog: main.o
	$(CXX) $(CXXFLAGS) -o cipher_prog main.o $(LDFLAGS)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp

clean:
	rm -f *.o cipher_prog
