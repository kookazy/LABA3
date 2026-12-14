#include "sort.h"

#include <limits.h>
#include <stdlib.h>

int bubbleSort(Deque *deque) {
    Deque *temporaryDeque;
    int count;
    int swapped;
    int passes;
    int leftValue;
    int rightValue;

    if (deque == NULL) {
        return 0;
    }

    count = getDequeCount(deque);

    if (count < 0) {
        return 0;
    }

    if (count < 2) {
        return 1;
    }

    temporaryDeque = NULL;

    if (!initializeDeque(&temporaryDeque)) {
        return 0;
    }

    swapped = 1;
    passes = 0;

    while (swapped == 1 && passes < count - 1) {
        swapped = 0;

        if (!popFront(deque, &leftValue)) {
            destroyDeque(&temporaryDeque);
            return 0;
        }

        while (isDequeEmpty(deque) == 0) {
            if (!popFront(deque, &rightValue)) {
                destroyDeque(&temporaryDeque);
                return 0;
            }

            if (leftValue > rightValue) {
                if (!pushBack(temporaryDeque, rightValue)) {
                    destroyDeque(&temporaryDeque);
                    return 0;
                }

                swapped = 1;
            } else {
                if (!pushBack(temporaryDeque, leftValue)) {
                    destroyDeque(&temporaryDeque);
                    return 0;
                }

                leftValue = rightValue;
            }
        }

        if (!pushBack(temporaryDeque, leftValue)) {
            destroyDeque(&temporaryDeque);
            return 0;
        }

        if (!swapDequeContents(deque, temporaryDeque)) {
            destroyDeque(&temporaryDeque);
            return 0;
        }

        passes++;
    }

    if (!destroyDeque(&temporaryDeque)) {
        return 0;
    }

    return 1;
}

HeapNode *getHeapNodeByIndex(HeapNode *root, int index) {
    int bit;

    if (root == NULL || index < 1) {
        return NULL;
    }

    bit = 1;

    while (bit <= index / 2) {
        bit = bit * 2;
    }

    bit = bit / 2;

    while (bit > 0 && root != NULL) {
        if ((index & bit) == 0) {
            root = root->left;
        } else {
            root = root->right;
        }

        bit = bit / 2;
    }

    return root;
}

int insertHeapValue(HeapNode **root, int *count, int value) {
    HeapNode *newNode;
    HeapNode *parent;
    int newIndex;

    if (root == NULL || count == NULL || *count == INT_MAX) {
        return 0;
    }

    newIndex = *count + 1;

    newNode = (HeapNode *)malloc(sizeof(HeapNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;
    newNode->left = NULL;
    newNode->right = NULL;

    if (newIndex == 1) {
        *root = newNode;
        *count = 1;
        return 1;
    }

    parent = getHeapNodeByIndex(*root, newIndex / 2);

    if (parent == NULL) {
        free(newNode);
        return 0;
    }

    if (newIndex % 2 == 0) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }

    *count = newIndex;

    return 1;
}

void heapifyDown(HeapNode *current) {
    HeapNode *largest;
    int temporaryValue;

    while (current != NULL) {
        largest = current;

        if (current->left != NULL && current->left->value > largest->value) {
            largest = current->left;
        }

        if (current->right != NULL && current->right->value > largest->value) {
            largest = current->right;
        }

        if (largest == current) {
            break;
        }

        temporaryValue = current->value;
        current->value = largest->value;
        largest->value = temporaryValue;

        current = largest;
    }
}

int extractMax(HeapNode **root, int *count, int *value) {
    HeapNode *lastNode;
    HeapNode *parent;

    if (root == NULL || *root == NULL || count == NULL ||
        *count < 1 || value == NULL) {
        return 0;
    }

    *value = (*root)->value;

    if (*count == 1) {
        free(*root);
        *root = NULL;
        *count = 0;
        return 1;
    }

    lastNode = getHeapNodeByIndex(*root, *count);
    parent = getHeapNodeByIndex(*root, *count / 2);

    if (lastNode == NULL || parent == NULL) {
        return 0;
    }

    (*root)->value = lastNode->value;

    if (*count % 2 == 0) {
        parent->left = NULL;
    } else {
        parent->right = NULL;
    }

    free(lastNode);
    (*count)--;

    heapifyDown(*root);

    return 1;
}

void destroyHeap(HeapNode **root) {
    if (root == NULL || *root == NULL) {
        return;
    }

    destroyHeap(&(*root)->left);
    destroyHeap(&(*root)->right);

    free(*root);
    *root = NULL;
}

int heapSort(Deque *deque) {
    HeapNode *root;
    HeapNode *current;
    int heapCount;
    int value;
    int emptyStatus;
    int index;

    if (deque == NULL) {
        return 0;
    }

    root = NULL;
    heapCount = 0;
    emptyStatus = isDequeEmpty(deque);

    if (emptyStatus < 0) {
        return 0;
    }

    while (emptyStatus == 0) {
        if (!popFront(deque, &value)) {
            destroyHeap(&root);
            return 0;
        }

        if (!insertHeapValue(&root, &heapCount, value)) {
            if (!pushBack(deque, value)) {
                destroyHeap(&root);
                return 0;
            }

            destroyHeap(&root);
            return 0;
        }

        emptyStatus = isDequeEmpty(deque);

        if (emptyStatus < 0) {
            destroyHeap(&root);
            return 0;
        }
    }

    index = heapCount / 2;

    while (index >= 1) {
        current = getHeapNodeByIndex(root, index);

        if (current == NULL) {
            destroyHeap(&root);
            return 0;
        }

        heapifyDown(current);
        index--;
    }

    while (heapCount > 0) {
        if (!extractMax(&root, &heapCount, &value)) {
            destroyHeap(&root);
            return 0;
        }

        if (!pushFront(deque, value)) {
            destroyHeap(&root);
            return 0;
        }
    }

    destroyHeap(&root);

    return 1;
}