#ifndef LABA3_IO_H
#define LABA3_IO_H

#include "deque.h"

int readDequeFromConsole(Deque *deque);
int writeDequeToFile(char *fileName, char *title, Deque *deque, char *mode);

#endif

