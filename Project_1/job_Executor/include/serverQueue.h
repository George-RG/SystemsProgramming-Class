#ifndef serverQueue_H
#define serverQueue_H

typedef struct Queue* QueuePtr;

typedef void (*freeData)(void*);
typedef int (*compareData)(void*, void*);
typedef void (*printData)(void*, void*, int);

// Create a new queue and return a pointer to it
// The freeData function is used to free the data when the queue is freed
// The compareData function is used to compare the data when searching the queue
QueuePtr createQueue(freeData freeData, compareData compareData);

// Add an element to the end of the queue
// Returns 0 if the element was added, -1 otherwise
int enqueue(QueuePtr queue, void* data);

// Remove the first element from the queue and return it
// Returns NULL if the queue is empty
void* dequeue(QueuePtr queue);

// Return the size of the queue
int getSize(QueuePtr queue);

// Free the queue and all of its elements
void freeQueue(QueuePtr queue);

// Get the data of the first element in the queue without removing it
void* peekQueue(QueuePtr queue);

// Search the queue for an element and remove it
// Returns 0 if the element was found and removed, -1 otherwise
// It will remove the first element that matches the data starting from the head of the queue
// The compareData function is used to compare the data if it is not NULL
int removeQueue(QueuePtr queue, void* data, compareData overideCompareDataFunc);

// Search the queue for an element and return it
// Returns NULL if the element was not found
// It will return the first element that matches the data starting from the head of the queue
// The compareData function is used to compare the data if it is not NULL
void* findQueue(QueuePtr queue, void* data, compareData overideCompareDataFunc);

// count the number of elements in the queue that match the data
// The compareData function is used to compare the data if it is not NULL
int countQueue(QueuePtr queue, void* data, compareData overideCompareDataFunc);

// Show the elements in the queue
// The second argument is a function that will be used to print the data
// About that function
// The first argument is the data from the queue
// The second argument is the data passed to the showQueue function
// The third argument is the index of the element in the queue
void showQueue(QueuePtr queue, printData printFnc, void* data);

// Check if the queue is empty
// Returns 1 if the queue is empty, 0 otherwise
int isEmpty(QueuePtr queue);

#endif