cmake_minimum_required(VERSION 4.3)
project(LABA3 C)

set(CMAKE_C_STANDARD 99)

add_executable(LABA3 main.c
        deque.c
        deque.h
        sort.h
        sort.c
        io.c
        io.h
        benchmark.h
        benchmark.c)
