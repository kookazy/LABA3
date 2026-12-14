#include "benchmark.h"

#include "deque.h"
#include "io.h"
#include "sort.h"

#include <stdio.h>
#include <time.h>

#define TEST_REPETITIONS 3

int runBenchmark(void) {
    FILE *resultFile;
    char fileName[64];
    int count;
    int repetition;
    double bubbleTotal;
    double heapTotal;
    double bubbleTime;
    double heapTime;
    clock_t startTime;
    clock_t endTime;
    Deque *bubbleDeque;
    Deque *heapDeque;

    resultFile = fopen("benchmark.csv", "w");

    if (resultFile == NULL) {
        printf("Не удалось создать benchmark.csv.\n");
        return 0;
    }

    if (fprintf(resultFile, "Elements;BubbleSort;HeapSort\n") < 0) {
        fclose(resultFile);
        return 0;
    }

    printf("\nТестирование по подготовленным файлам:\n");
    printf("Элементы | Bubble Sort | Heap Sort\n");

    count = 1000;

    while (count <= 6000) {
        snprintf(fileName, 64, "tests/data_%d.txt", count);

        bubbleTotal = 0.0;
        heapTotal = 0.0;
        repetition = 0;

        while (repetition < TEST_REPETITIONS) {
            bubbleDeque = NULL;
            heapDeque = NULL;

            if (!initializeDeque(&bubbleDeque) || !initializeDeque(&heapDeque)) {
                if (bubbleDeque != NULL) {
                    destroyDeque(&bubbleDeque);
                }

                if (heapDeque != NULL) {
                    destroyDeque(&heapDeque);
                }

                fclose(resultFile);
                return 0;
            }

            if (!loadDequeFromFile(fileName, bubbleDeque) ||
                !loadDequeFromFile(fileName, heapDeque)) {
                printf("Не удалось прочитать файл %s.\n", fileName);
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            startTime = clock();

            if (startTime == (clock_t)-1) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            if (!bubbleSort(bubbleDeque)) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            endTime = clock();

            if (endTime == (clock_t)-1) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            bubbleTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
            bubbleTotal += bubbleTime;

            startTime = clock();

            if (startTime == (clock_t)-1) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            if (!heapSort(heapDeque)) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            endTime = clock();

            if (endTime == (clock_t)-1) {
                destroyDeque(&bubbleDeque);
                destroyDeque(&heapDeque);
                fclose(resultFile);
                return 0;
            }

            heapTime = (double)(endTime - startTime) / CLOCKS_PER_SEC;
            heapTotal += heapTime;

            destroyDeque(&bubbleDeque);
            destroyDeque(&heapDeque);

            repetition++;
        }

        bubbleTotal = bubbleTotal / TEST_REPETITIONS;
        heapTotal = heapTotal / TEST_REPETITIONS;

        if (fprintf(resultFile, "%d;%.6f;%.6f\n", count,
                    bubbleTotal, heapTotal) < 0) {
            fclose(resultFile);
            return 0;
        }

        printf("%8d | %11.6f | %9.6f\n", count, bubbleTotal, heapTotal);

        count += 1000;
    }

    if (fclose(resultFile) != 0) {
        return 0;
    }

    printf("\nРезультаты сохранены в benchmark.csv\n");

    return 1;
}