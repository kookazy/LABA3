#ifndef LABA3_BENCHMARK_H
#define LABA3_BENCHMARK_H

#include <stdio.h>

#include "deque.h"

void clearBenchmarkDeque(Deque *deque);

int copyDequeForBenchmark(Deque *sourceDeque, Deque *destinationDeque);

void destroyBenchmarkDeques(Deque deques[], int count);

int measureSortDeques(Deque *sourceDeque, int batchCount, int sortType, double *averageTime);

int runBenchmarkForSize(int count, char *fileName, FILE *resultFile, int batchCount);

int runBenchmark(void);

#endif