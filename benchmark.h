#ifndef LABA3_BENCHMARK_H
#define LABA3_BENCHMARK_H

#include "deque.h"

int loadDequeFromFile(const char *fileName, Deque *deque);

int copyDeque(Deque *source, Deque *destination);

int runBenchmark(void);

#endif