.PHONY: all run

all: laba3.exe

laba3.exe: main.o deque.o sort.o io.o benchmark.o
	gcc main.o deque.o sort.o io.o benchmark.o -o laba3.exe

main.o: main.c deque.h sort.h io.h benchmark.h
	gcc -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -c deque.c -o deque.o

sort.o: sort.c sort.h deque.h
	gcc -c sort.c -o sort.o

io.o: io.c io.h deque.h
	gcc -c io.c -o io.o

benchmark.o: benchmark.c benchmark.h deque.h sort.h io.h
	gcc -c benchmark.c -o benchmark.o

run: laba3.exe
	.\laba3.exe