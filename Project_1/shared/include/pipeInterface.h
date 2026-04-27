#ifndef pipeInterface_h
#define pipeInterface_h

// Writes data to a pipe
// Returns the number of bytes written
int writePipe(int fd, void *data, int size);

// Reads data from a pipe
// Returns a pointer to the data
// Note: The caller is responsible for freeing the memory allocated by this function
// The size of the data is stored in the size parameter if it is not NULL
void * readPipe(int fd, int* size);

#endif