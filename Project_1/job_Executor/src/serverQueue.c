#include <stdlib.h>
#include <stdio.h>

#include "serverQueue.h"

// A basic queue implementation

typedef struct QueueNode {
    void* data;
    struct QueueNode* next;
    struct QueueNode* prev;
} QueueNode;

typedef struct Queue {
    QueueNode* head;
    QueueNode* tail;
    int size;

    // Function to free the data
    freeData freeDataFunc;
    // Function to compare the data
    compareData compareDataFunc;
} Queue;


Queue* createQueue(freeData freeDataFunc, compareData compareDataFunc) {
    Queue* queue = (Queue*) malloc(sizeof(Queue));
    queue->head = NULL;
    queue->tail = NULL;
    queue->size = 0;

    queue->freeDataFunc = freeDataFunc;
    queue->compareDataFunc = compareDataFunc;

    if (queue->compareDataFunc == NULL) {
        fprintf(stderr, "Error: compareDataFunc is NULL\n");
    }

    return queue;
}

int enqueue(Queue* queue, void* data) {
    QueueNode* node = (QueueNode*) malloc(sizeof(QueueNode));
    if (node == NULL) {
        perror("Failed to allocate memory for new node");
        return -1;
    }

    node->data = data;
    node->next = queue->tail;
    node->prev = NULL;

    if (queue->tail != NULL) {
        queue->tail->prev = node;
    }

    queue->tail = node;

    if (queue->head == NULL) {
        queue->head = node;
    }

    queue->size++;

    return 0;
}

void* dequeue(Queue* queue) {
    if (queue->head == NULL) {
        return NULL;
    }

    QueueNode* node = queue->head;
    void* data = node->data;

    queue->head = node->prev;
    if (queue->head != NULL) {
        queue->head->next = NULL;
    }

    if (queue->tail == node) {
        queue->tail = NULL;
    }

    free(node);
    queue->size--;

    return data;
}

void* peekQueue(Queue* queue) {
    if (queue->head == NULL) {
        return NULL;
    }

    return queue->head->data;
}

int getSize(Queue* queue) {
    return queue->size;
}

int isEmpty(Queue* queue) {
    return queue->size == 0;
}

void freeQueue(Queue* queue) {
    while (queue->head != NULL) {
        QueueNode* node = queue->head;
        queue->head = node->prev;
        
        if(queue->freeDataFunc != NULL)
            queue->freeDataFunc(node->data);
        
        free(node);
    }

    free(queue);
}

int removeQueue(Queue* queue, void* data, compareData overideCompareDataFunc) {
    QueueNode* node = queue->head;

    compareData compareDataFunc = overideCompareDataFunc == NULL ? queue->compareDataFunc : overideCompareDataFunc;

    while (node != NULL) {
        if (compareDataFunc(node->data, data) == 0) {
            if (node->prev != NULL) {
                node->prev->next = node->next;
            } else {
                queue->tail = node->next;
            }

            if (node->next != NULL) {
                node->next->prev = node->prev;
            } else {
                queue->head = node->prev;
            }

            if(queue->freeDataFunc != NULL)
                queue->freeDataFunc(node->data);
            
            free(node);
            queue->size--;

            return 0;
        }

        node = node->prev;
    }

    return -1;
}

void* findQueue(Queue* queue, void* data, compareData overideCompareDataFunc) {
    QueueNode* node = queue->head;

    compareData compareDataFunc = overideCompareDataFunc == NULL ? queue->compareDataFunc : overideCompareDataFunc;

    while (node != NULL) {
        if (compareDataFunc(node->data, data) == 0) {
            return node->data;
        }

        node = node->prev;
    }

    return NULL;
}

int countQueue(QueuePtr queue, void* data, compareData overideCompareDataFunc)
{
    int count = 0;
    QueueNode* node = queue->head;

    compareData compareDataFunc = overideCompareDataFunc == NULL ? queue->compareDataFunc : overideCompareDataFunc;

    while (node != NULL) {
        if (compareDataFunc(node->data, data) == 0) {
            count++;
        }

        node = node->prev;
    }

    return count;

}

void showQueue(Queue* queue, printData printFnc, void* data)
{
    QueueNode* node = queue->head;
    int index = 0;
    while (node != NULL) {
        printFnc(node->data, data, index);
        node = node->prev;
        index++;
    }
}
