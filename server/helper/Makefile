CPPFLAGS = -std=c++20 -O2
CXX = g++
CC = g++

all: marching benchmark fov
	rm -f *.o

marching: marching.o point.o test.o

benchmark: marching.o point.o benchmark.o

fov: marching.o point.o fov.o

clean:
	rm -f *.o
	rm -f marching benchmark fov
