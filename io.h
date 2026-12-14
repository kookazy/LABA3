#ifndef LABA3_IO_H
#define LABA3_IO_H

#include "deque.h"

int readDequeFromConsole(Deque *deque);
int loadDequeFromFile(char *fileName, Deque *deque);
int writeTextToFile(char *fileName, char *title, char *text, char *mode);

#endif