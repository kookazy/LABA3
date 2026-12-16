#include "sort.h"

#include <stdlib.h>

int bubbleSort(Deque *deque) {
    Deque *temporaryDeque;

    int leftValue;
    int rightValue;

    int swapped;
    int emptyStatus;


    if (deque == NULL) {
        return 0;
    }

    emptyStatus = isDequeEmpty(deque);

    if (emptyStatus < 0) {
        return 0;
    }

    if (emptyStatus == 1) {
        return 1;
    }

    temporaryDeque = NULL;

    if (!initializeDeque(&temporaryDeque)) {
        return 0;
    }

    swapped = 1;

    while (swapped == 1) {
        swapped = 0;

        if (!popFront(deque, &leftValue)) {
            destroyDeque(&temporaryDeque);
            return 0;
        }

        while (1) {
            emptyStatus = isDequeEmpty(deque);

            if (emptyStatus < 0) {
                destroyDeque(&temporaryDeque);
                return 0;
            }

            if (emptyStatus == 1) {
                break;
            }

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

        while (isDequeEmpty(temporaryDeque) == 0) {
            if (!popFront(temporaryDeque, &leftValue)) {
                destroyDeque(&temporaryDeque);
                return 0;
            }

            if (!pushBack(deque, leftValue)) {
                destroyDeque(&temporaryDeque);
                return 0;
            }
        }
    }

    if (!destroyDeque(&temporaryDeque)) {
        return 0;
    }

    return 1;
}

/* Добавление значения в полное бинарное дерево */

int insertHeapValue(Heap *heap, int value) {
    HeapNode *newNode;
    HeapNode *parent;


    if (heap == NULL) {
        return 0;
    }

    newNode = (HeapNode *) malloc(sizeof(HeapNode));

    if (newNode == NULL) {
        return 0;
    }

    newNode->value = value;

    newNode->left = NULL;
    newNode->right = NULL;
    newNode->parent = NULL;

    newNode->queueNext = NULL;
    newNode->previousInserted = NULL;


    /* Первый узел становится корнем */

    if (heap->root == NULL) {
        heap->root = newNode;

        heap->parentsFront = newNode;
        heap->parentsBack = newNode;

        heap->lastNode = newNode;

        return 1;
    }


    /* Берем первого родителя со свободным местом */

    parent = heap->parentsFront;

    if (parent == NULL) {
        free(newNode);
        return 0;
    }

    newNode->parent = parent;


    /* Добавляем левого ребенка */

    if (parent->left == NULL) {
        parent->left = newNode;
    }

    /* Если левый уже есть, добавляем правого */

    else if (parent->right == NULL) {
        parent->right = newNode;

        heap->parentsFront = parent->queueNext;

        parent->queueNext = NULL;

        if (heap->parentsFront == NULL) {
            heap->parentsBack = NULL;
        }
    } else {
        free(newNode);
        return 0;
    }


    /* Запоминаем предыдущий созданный узел */

    newNode->previousInserted = heap->lastNode;


    /* Добавляем новый узел в конец очереди */

    if (heap->parentsBack == NULL) {
        heap->parentsFront = newNode;
        heap->parentsBack = newNode;
    } else {
        heap->parentsBack->queueNext = newNode;
        heap->parentsBack = newNode;
    }


    heap->lastNode = newNode;

    return 1;
}


/* Удаляем очередь после построения дерева */

void clearHeapQueue(Heap *heap) {
    HeapNode *current;
    HeapNode *next;


    if (heap == NULL) {
        return;
    }

    current = heap->parentsFront;

    while (current != NULL) {
        next = current->queueNext;

        current->queueNext = NULL;

        current = next;
    }

    heap->parentsFront = NULL;
    heap->parentsBack = NULL;
}


/* Просеивание значения вниз */

void heapifyDown(HeapNode *node) {
    HeapNode *largest;

    int temporaryValue;


    while (node != NULL) {
        largest = node;


        if (node->left != NULL &&
            node->left->value > largest->value) {
            largest = node->left;
        }


        if (node->right != NULL &&
            node->right->value > largest->value) {
            largest = node->right;
        }


        if (largest == node) {
            break;
        }


        temporaryValue = node->value;

        node->value = largest->value;

        largest->value = temporaryValue;


        node = largest;
    }
}


/* Построение максимальной кучи */

void buildMaxHeap(HeapNode *node) {
    if (node == NULL) {
        return;
    }

    buildMaxHeap(node->left);

    buildMaxHeap(node->right);

    heapifyDown(node);
}


/* Извлечение максимального значения */

int extractMax(Heap *heap, int *value) {
    HeapNode *lastNode;
    HeapNode *parent;


    if (heap == NULL ||
        heap->root == NULL ||
        heap->lastNode == NULL ||
        value == NULL) {
        return 0;
    }


    /* Максимальное значение хранится в корне */

    *value = heap->root->value;

    lastNode = heap->lastNode;


    /* Если остался только корень */

    if (lastNode == heap->root) {
        free(lastNode);

        heap->root = NULL;
        heap->lastNode = NULL;

        return 1;
    }


    parent = lastNode->parent;


    if (parent == NULL ||
        (parent->left != lastNode &&
         parent->right != lastNode) ||
        lastNode->previousInserted == NULL) {
        return 0;
    }


    /* Переносим значение последнего узла в корень */

    heap->root->value = lastNode->value;


    /* Отсоединяем последний узел */

    if (parent->left == lastNode) {
        parent->left = NULL;
    } else {
        parent->right = NULL;
    }


    /* Находим предыдущий созданный узел */

    heap->lastNode = lastNode->previousInserted;


    free(lastNode);


    /* Восстанавливаем свойство кучи */

    heapifyDown(heap->root);

    return 1;
}


/* Освобождение памяти дерева */

void destroyHeap(HeapNode **root) {
    if (root == NULL || *root == NULL) {
        return;
    }

    destroyHeap(&(*root)->left);

    destroyHeap(&(*root)->right);

    free(*root);

    *root = NULL;
}


/* Пирамидальная сортировка */

int heapSort(Deque *deque) {
    Heap heap;

    int value;
    int emptyStatus;


    if (deque == NULL) {
        return 0;
    }


    /* Инициализация кучи */

    heap.root = NULL;

    heap.parentsFront = NULL;
    heap.parentsBack = NULL;

    heap.lastNode = NULL;


    /* Переносим значения из дека в дерево */

    emptyStatus = isDequeEmpty(deque);

    if (emptyStatus < 0) {
        return 0;
    }


    while (emptyStatus == 0) {
        if (!popFront(deque, &value)) {
            destroyHeap(&heap.root);

            return 0;
        }


        if (!insertHeapValue(&heap, value)) {
            destroyHeap(&heap.root);

            return 0;
        }


        emptyStatus = isDequeEmpty(deque);

        if (emptyStatus < 0) {
            destroyHeap(&heap.root);

            return 0;
        }
    }


    /* Очередь для построения дерева больше не нужна */

    clearHeapQueue(&heap);


    /* Превращаем дерево в максимальную кучу */

    buildMaxHeap(heap.root);


    /* Извлекаем максимумы и возвращаем их в дек */

    while (heap.root != NULL) {
        if (!extractMax(&heap, &value)) {
            destroyHeap(&heap.root);

            return 0;
        }


        if (!pushFront(deque, value)) {
            destroyHeap(&heap.root);

            return 0;
        }
    }


    destroyHeap(&heap.root);

    return 1;
}
