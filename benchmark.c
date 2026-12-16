#include "benchmark.h"

#include "deque.h"
#include "io.h"
#include "sort.h"

#include <stdio.h>
#include <time.h>

#define TEST_REPETITIONS 3
#define MAX_DEQUES_COUNT 500


void destroyBenchmarkDeques(Deque *deques[], int count) {
    int i;

    for (i = 0; i < count; i++) {
        if (deques[i] != NULL) {
            destroyDeque(&deques[i]);
        }
    }
}

int measureSortDeques(Deque *sourceDeque, int batchCount,
                     int sortType, double *averageTime) {
    Deque *testDeques[MAX_DEQUES_COUNT];

    int i;

    clock_t startTime;
    clock_t endTime;

    double totalTime;


    if (sourceDeque == NULL ||
        averageTime == NULL ||
        batchCount < 1 ||
        batchCount > MAX_DEQUES_COUNT ||
        (sortType != 1 && sortType != 2)) {
        return 0;
    }


    for (i = 0; i < MAX_DEQUES_COUNT; i++) {
        testDeques[i] = NULL;
    }


    for (i = 0; i < batchCount; i++) {
        if (!initializeDeque(&testDeques[i])) {
            destroyBenchmarkDeques(testDeques, batchCount);
            return 0;
        }

        if (!copyDeque(sourceDeque, testDeques[i])) {
            destroyBenchmarkDeques(testDeques, batchCount);
            return 0;
        }
    }


    startTime = clock();

    if (startTime == (clock_t) -1) {
        destroyBenchmarkDeques(testDeques, batchCount);
        return 0;
    }


    for (i = 0; i < batchCount; i++) {
        if (sortType == 1) {
            if (!bubbleSort(testDeques[i])) {
                destroyBenchmarkDeques(testDeques, batchCount);
                return 0;
            }
        } else {
            if (!heapSort(testDeques[i])) {
                destroyBenchmarkDeques(testDeques, batchCount);
                return 0;
            }
        }
    }


    endTime = clock();

    if (endTime == (clock_t) -1 || endTime < startTime) {
        destroyBenchmarkDeques(testDeques, batchCount);
        return 0;
    }


    totalTime = (double) (endTime - startTime) / CLOCKS_PER_SEC;

    *averageTime = totalTime / batchCount;


    destroyBenchmarkDeques(testDeques, batchCount);

    return 1;
}


int runBenchmarkForSize(int count, char *fileName, FILE *resultFile, int batchCount) {
    Deque *sourceDeque;

    int repetition;

    double bubbleTotal;
    double heapTotal;

    double bubbleTime;
    double heapTime;


    sourceDeque = NULL;

    if (!initializeDeque(&sourceDeque)) {
        return 0;
    }


    if (!loadDequeFromFile(fileName, sourceDeque)) {
        printf("Не удалось прочитать файл %s.\n", fileName);
        destroyDeque(&sourceDeque);
        return 0;
    }


    bubbleTotal = 0.0;
    heapTotal = 0.0;

    repetition = 0;


    while (repetition < TEST_REPETITIONS) {
        if (!measureSortDeques(sourceDeque, batchCount,1, &bubbleTime)) {
            destroyDeque(&sourceDeque);
            return 0;
        }

        if (!measureSortDeques(sourceDeque, batchCount,2, &heapTime)) {
            destroyDeque(&sourceDeque);
            return 0;
        }

        bubbleTotal += bubbleTime;
        heapTotal += heapTime;

        repetition++;
    }


    bubbleTotal = bubbleTotal / TEST_REPETITIONS;
    heapTotal = heapTotal / TEST_REPETITIONS;


    if (fprintf(resultFile, "%d;%.9f;%.9f\n", count, bubbleTotal, heapTotal) < 0) {
        destroyDeque(&sourceDeque);
        return 0;
    }


    printf("%6d | %12.9f | %12.9f\n", count, bubbleTotal, heapTotal);

    destroyDeque(&sourceDeque);

    return 1;
}


int runBenchmark(void) {
    FILE *smallFile;
    FILE *mediumFile;
    FILE *largeFile;

    char fileName[64];

    int count;
    int batchCount;
    int closeStatus;


    smallFile = NULL;
    mediumFile = NULL;
    largeFile = NULL;


    smallFile = fopen("benchmark_small.csv", "w");

    if (smallFile == NULL) {
        printf("Не удалось создать benchmark_small.csv.\n");
        return 0;
    }


    mediumFile = fopen("benchmark_medium.csv", "w");

    if (mediumFile == NULL) {
        fclose(smallFile);
        return 0;
    }


    largeFile = fopen("benchmark_large.csv", "w");

    if (largeFile == NULL) {
        fclose(smallFile);
        fclose(mediumFile);
        return 0;
    }

    if (fprintf(smallFile, "Elements;BubbleSort;HeapSort\n") < 0 ||
        fprintf(mediumFile, "Elements;BubbleSort;HeapSort\n") < 0 ||
        fprintf(largeFile, "Elements;BubbleSort;HeapSort\n") < 0) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);

        return 0;
    }


    printf("\nТестирование малых объёмов:\n");
    printf("Elements | Bubble Sort  | Heap Sort\n");

    count = 1;

    while (count <= 100) {
        snprintf(fileName, sizeof(fileName),"tests/data_%d.txt", count);


        if (count <= 20) {
            batchCount = 500;
        } else if (count <= 50) {
            batchCount = 100;
        } else {
            batchCount = 20;
        }


        if (!runBenchmarkForSize(count, fileName, smallFile, batchCount)) {
            fclose(smallFile);
            fclose(mediumFile);
            fclose(largeFile);
            return 0;
        }

        count++;
    }


    printf("\nТестирование средних объёмов:\n");
    printf("Elements | Bubble Sort  | Heap Sort\n");


    snprintf(fileName, sizeof(fileName), "tests/data_100.txt");

    if (!runBenchmarkForSize(100, fileName, mediumFile, 50)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    snprintf(fileName, sizeof(fileName), "tests/data_200.txt");

    if (!runBenchmarkForSize(200, fileName, mediumFile, 20)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    snprintf(fileName, sizeof(fileName), "tests/data_400.txt");

    if (!runBenchmarkForSize(400, fileName, mediumFile, 10)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    snprintf(fileName, sizeof(fileName), "tests/data_500.txt");

    if (!runBenchmarkForSize(500, fileName, mediumFile, 10)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    snprintf(fileName, sizeof(fileName), "tests/data_800.txt");

    if (!runBenchmarkForSize(800, fileName, mediumFile, 5)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    snprintf(fileName, sizeof(fileName), "tests/data_1000.txt");

    if (!runBenchmarkForSize(1000, fileName, mediumFile, 5)) {
        fclose(smallFile);
        fclose(mediumFile);
        fclose(largeFile);
        return 0;
    }


    printf("\nТестирование больших объёмов:\n");
    printf("Elements | Bubble Sort  | Heap Sort\n");


    count = 1000;

    while (count <= 6000) {
        snprintf(fileName, sizeof(fileName),
                 "tests/data_%d.txt", count);

        if (!runBenchmarkForSize(count, fileName,
                                 largeFile, 1)) {
            fclose(smallFile);
            fclose(mediumFile);
            fclose(largeFile);
            return 0;
        }

        count += 1000;
    }


    closeStatus = 1;

    if (fclose(smallFile) != 0) {
        closeStatus = 0;
    }

    if (fclose(mediumFile) != 0) {
        closeStatus = 0;
    }

    if (fclose(largeFile) != 0) {
        closeStatus = 0;
    }

    if (closeStatus == 0) {
        return 0;
    }


    printf("\nРезультаты сохранены в файлы:\n");
    printf("benchmark_small.csv\n");
    printf("benchmark_medium.csv\n");
    printf("benchmark_large.csv\n");

    return 1;
}
