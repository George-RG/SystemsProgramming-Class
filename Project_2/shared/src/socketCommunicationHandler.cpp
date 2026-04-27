#include "socketCommunicationHandler.hpp"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <fcntl.h>

#include <string>

using namespace std;

int writeData(int fd,const void *data, size_t size) {
    int temp;
    int written = 0;

    // First write the size of the data
    temp = write(fd, &size, sizeof(size_t));
    if(temp == -1) 
        handle_error_return("Error writing size to pipe", -1);

    written += temp;

    temp = write(fd, data, size);
    if(temp == -1) 
        handle_error_return("Error writing data to pipe", -1);

    written += temp;

    if ((size_t)written != size + sizeof(size_t)) 
        handle_error_return("Error writing data to pipe", -1);

    return written;
}


void * readData(int fd, size_t *data_size) {
    size_t size;
    ssize_t read_size=0;

    // First read the size of the data
    if(read(fd, &size, sizeof(size_t)) == -1) 
        handle_error_return("Error reading from pipe", NULL);

    // Malloc the size of the data
    char *data = new char[size+1];

    while((size_t)(read_size) < size) {
        ssize_t temp;
        
        temp = read(fd, data + read_size, size - read_size);
        if(temp == -1) 
            handle_error_return("Error reading from pipe", NULL);

        read_size += temp;

        if((size_t)(read_size) != size && temp == 0) {
            handle_error_return("Error reading from pipe", NULL);
        }
    }

    ((char*)data)[size] = '\0';
    if (data_size != NULL)
        *data_size = size;
        
    return (void*)data;
}