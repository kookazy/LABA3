CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = laba3.exe
OBJECTS = main.o deque.o sort.o io.o benchmark.o

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

main.o: main.c deque.h sort.h
	$(CC) $(CFLAGS) -c main.c -o main.o

deque.o: deque.c deque.h
	$(CC) $(CFLAGS) -c deque.c -o deque.o

sort.o: sort.c sort.h deque.h
	$(CC) $(CFLAGS) -c sort.c -o sort.o

io.o: io.c io.h deque.h
	$(CC) $(CFLAGS) -c io.c -o io.o

benchmark.o: benchmark.c benchmark.h deque.c deque.h
	$(CC) $(CFLAGS) -c benchmark.c -o benchmark.o