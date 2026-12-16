#ifndef LABA3_IO_H
#define LABA3_IO_H

#include <stdio.h>

#include "deque.h"

void clearDequeForIO(Deque *deque);

int readDequeFromStream(FILE *input, Deque *deque, int stopAtNewline);
int readDequeFromConsole(Deque *deque);
int loadDequeFromFile(char *fileName, Deque *deque);

int writeDequeContents(FILE *output, Deque *deque);
int printDeque(Deque *deque);
int writeDequeToFile(char *fileName, char *title, Deque *deque, char *mode);

#endif