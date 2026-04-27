#pragma once

#include <vector>
#include <pthread.h>

#include "util.hpp"

typedef enum {
    BUFFER_OK,
    BUFFER_FULL,
    BUFFER_EMPTY,
    BUFFER_DEAD,
    BUFFER_FAIL,
    BUFFER_WAITED,
} bufferStatus;

class Buffer
{
    private:
        size_t maxSize;
        std::vector<void*> buf;
        pthread_mutex_t mutex;
        pthread_cond_t cond_empty;
        pthread_cond_t cond_full;
        bool alive;
    public:
        Buffer(size_t bufferSize);
        ~Buffer();

        // Add data to the buffer
        // This function is thread safe so blocking is possible
        // If the buffer is full, this function will NOT block but return BUFFER_FULL
        // Use waitNoFull to block until the buffer is not full
        // Returns BUFFER_OK if the job was added
        // Returns BUFFER_FULL if the buffer is full
        // Returns BUFFER_FAIL if there was an error
        // Returns BUFFER_DEAD if the buffer is dead
        bufferStatus addData(void* data);

        // Pop the last element from the buffer
        // This function is thread safe so blocking is possible
        // If the buffer is empty, this function will NOT block but return BUFFER_EMPTY
        // Use checkForData to block until the buffer is not empty
        // Returns BUFFER_OK if the data was popped
        // Returns BUFFER_EMPTY if the buffer is empty
        // Returns BUFFER_FAIL if there was an error
        // Returns BUFFER_DEAD if the buffer is dead
        bufferStatus getData(void** data);

        // Check if the buffer is empty
        // This function will block while the buffer is empty
        // Returns BUFFER_OK if the buffer is not empty
        // Returns BUFFER_FAIL if there was an error
        // Returns BUFFER_DEAD if the buffer is dead
        // Returns BUFFER_WAITED if the buffer was empty and the function waited
        bufferStatus checkForData();

        // Wait until the buffer is not full
        // This function will block while the buffer is full
        // Returns BUFFER_OK if the buffer is not full
        // Returns BUFFER_FAIL if there was an error
        // Returns BUFFER_DEAD if the buffer is died
        // Returns BUFFER_WAITED if the buffer was full and the function waited
        bufferStatus waitNoFull();

        // Get the size of the buffer
        size_t getSize();

        // Apply a function to all elements in the buffer
        // Returns BUFFER_OK if the function was applied to all elements
        // Returns BUFFER_FAIL if there was an error
        bufferStatus applyToAll(void (*func)(void*, void*), void* arg);

        // Find value in buffer
        // Returns BUFFER_OK if the value was found
        // Returns BUFFER_EMPTY if the value was not found
        // Returns BUFFER_FAIL if there was an error
        bufferStatus find(void* value, void** data, bool (*cmp)(void*, void*));

        // Check if the buffer is alive
        bool isAlive();

        // Kill the buffer
        void kill();
        
};