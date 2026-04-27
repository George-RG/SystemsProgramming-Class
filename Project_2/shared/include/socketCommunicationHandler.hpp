#pragma once

#include "config.hpp"
#include "util.hpp"


// Function to write data to an active socket
// Returns the number of bytes written
// Returns -1 if there was an error
int writeData(int fd,const void *data, size_t size);

// Function to read data from an active socket
// Returns a pointer to the data read
// Returns NULL if there was an error
void * readData(int fd, size_t *data_size = NULL);

