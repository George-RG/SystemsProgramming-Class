#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#include "util.h"

int writePipe(int fd, void *data, size_t size) {
    int temp;
    int written = 0;

    // First write the size of the data
    temp = write(fd, &size, sizeof(size_t));
    if(temp == -1) 
    {
        perror("Error writing to pipe");
        return EXIT_FAILURE;
    }
    written += temp;

    temp = write(fd, data, size);
    if(temp == -1) 
    {
        perror("Error writing to pipe");
        return EXIT_FAILURE;
    }

    written += temp;

    if ((ul)written != size + sizeof(size_t)) {
        fprintf(stderr, "Error writing to pipe\n");
        return EXIT_FAILURE;
    }

    return written;
}


void * readPipe(int fd, int *data_size) {
    size_t size;
    ssize_t read_size=0;

    // First read the size of the data
    if(read(fd, &size, sizeof(size_t)) == -1) 
    {
        perror("Error reading from pipe");
        return NULL;
    }

    // Malloc the size of the data
    void *data = malloc(size+1);

    while((ul)(read_size) < size) {
        ssize_t temp;
        
        temp = read(fd, data + read_size, size - read_size);
        
        if (temp == -1) {
            perror("Error reading from pipe");
            return NULL;
        }

        read_size += temp;

        if((ul)(read_size) != size && temp == 0) {
            fprintf(stderr, "Error reading from pipe\n");
            return NULL;
        }
    }

    ((char*)data)[size] = '\0';
    if (data_size != NULL)
        *data_size = size;
        
    return data;
}