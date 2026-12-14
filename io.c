#include "io.h"

#include <limits.h>
#include <stdio.h>

int readDequeFromConsole(Deque *deque) {
    int character;
    int sign;
    int hasNumber;
    int hasDigit;
    int digit;
    int value;
    long long number;
    long long limit;

    if (deque == NULL || isDequeEmpty(deque) != 1) {
        return 0;
    }

    printf("¬ведите целые числа через пробел и нажмите Enter:\n");

    sign = 1;
    hasNumber = 0;
    hasDigit = 0;
    number = 0;
    limit = INT_MAX;

    while (1) {
        character = getchar();

        if (character == '\n') {
            break;
        }

        if (character == ' ' || character == '\t' || character == '\r') {
            if (hasNumber == 1) {
                if (hasDigit == 0) {
                    clearDeque(deque);
                    return 0;
                }

                if (sign < 0) {
                    value = (int)(-number);
                } else {
                    value = (int)number;
                }

                if (!pushBack(deque, value)) {
                    clearDeque(deque);
                    return 0;
                }

                sign = 1;
                hasNumber = 0;
                hasDigit = 0;
                number = 0;
                limit = INT_MAX;
            }

            continue;
        }

        if ((character == '-' || character == '+') && hasNumber == 0) {
            hasNumber = 1;

            if (character == '-') {
                sign = -1;
                limit = -(long long)INT_MIN;
            } else {
                sign = 1;
                limit = INT_MAX;
            }

            continue;
        }

        if (character >= '0' && character <= '9') {
            if (hasNumber == 0) {
                hasNumber = 1;
                sign = 1;
                limit = INT_MAX;
            }

            digit = character - '0';

            if (number > (limit - digit) / 10) {
                clearDeque(deque);
                return 0;
            }

            number = number * 10 + digit;
            hasDigit = 1;
            continue;
        }

        clearDeque(deque);
        return 0;
    }

    if (hasNumber == 1) {
        if (hasDigit == 0) {
            clearDeque(deque);
            return 0;
        }

        if (sign < 0) {
            value = (int)(-number);
        } else {
            value = (int)number;
        }

        if (!pushBack(deque, value)) {
            clearDeque(deque);
            return 0;
        }
    }

    if (isDequeEmpty(deque) != 0) {
        clearDeque(deque);
        return 0;
    }

    return 1;
}

int loadDequeFromFile(char *fileName, Deque *deque) {
    FILE *file;
    long long number;

    if (fileName == NULL || deque == NULL || isDequeEmpty(deque) != 1) {
        return 0;
    }

    file = fopen(fileName, "r");

    if (file == NULL) {
        return 0;
    }

    while (fscanf(file, "%lld", &number) == 1) {
        if (number > INT_MAX || number < INT_MIN) {
            fclose(file);
            clearDeque(deque);
            return 0;
        }

        if (!pushBack(deque, (int)number)) {
            fclose(file);
            clearDeque(deque);
            return 0;
        }
    }

    if (fclose(file) != 0) {
        clearDeque(deque);
        return 0;
    }

    if (isDequeEmpty(deque) != 0) {
        clearDeque(deque);
        return 0;
    }

    return 1;
}

int writeTextToFile(char *fileName, char *title, char *text, char *mode) {
    FILE *file;

    if (fileName == NULL || title == NULL || text == NULL || mode == NULL) {
        return 0;
    }

    file = fopen(fileName, mode);

    if (file == NULL) {
        return 0;
    }

    if (fprintf(file, "%s\n%s\n", title, text) < 0) {
        fclose(file);
        return 0;
    }

    if (fclose(file) != 0) {
        return 0;
    }

    return 1;
}