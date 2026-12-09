#include "io.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>

#define INITIAL_INPUT_CAPACITY 16

int writeDequeToFile(char *fileName, char *title, Deque *deque, char *mode) {
    FILE *file;
    Node *current;

    if (fileName == NULL || title == NULL || deque == NULL || mode == NULL) {
        return 0;
    }

    file = fopen(fileName, mode);

    if (file == NULL) {
        return 0;
    }

    fprintf(file, "%s\n", title);
    current = deque->front;

    while (current != NULL) {
        fprintf(file, "%d ", current->value);
        current = current->next;
    }
    fprintf(file, "\n");

    if (fclose(file) != 0) {
        return 0;
    }

    return 1;
}

int readDequeFromConsole(Deque *deque) {
    char *input;
    char *temp;

    char *current;
    char *end;
    long number;

    size_t capacity = INITIAL_INPUT_CAPACITY;
    size_t length = 0;

    int ch;

    if (deque == NULL || deque->front != NULL) {
        return 0;
    }

    input = malloc(capacity);

    if (input == NULL) {
        return 0;
    }

    printf("¬ведите числа через пробел:\n");

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (length >= capacity - 1) {
            if (capacity > SIZE_MAX / 2) {
                free(input);
                return 0;
            }

            capacity *= 2;

            temp = realloc(input, capacity);

            if (temp == NULL) {
                free(input);
                return 0;
            }

            input = temp;
        }

        input[length] = (char)ch;
        length++;
    }

    if (ch == EOF && ferror(stdin)) {
        free(input);
        return 0;
    }

    input[length] = '\0';
    current = input;

    while (*current != '\0') {
        while (isspace((unsigned char)*current)) {
            current++;
        }

        if (*current == '\0') {
            break;
        }

        errno = 0;
        number = strtol(current, &end, 10);

        if (end == current) {
            free(input);
            clearDeque(deque);
            return 0;
        }

        if (errno == ERANGE || number > INT_MAX || number < INT_MIN) {
            free(input);
            clearDeque(deque);
            return 0;
        }

        if (*end != '\0' && !isspace((unsigned char)*end)) {
            free(input);
            clearDeque(deque);
            return 0;
        }

        if (!pushBack(deque, (int)number)) {
            free(input);
            clearDeque(deque);
            return 0;
        }

        current = end;
    }

    free(input);

    if (deque->front == NULL) {
        return 0;
    }

    return 1;
}