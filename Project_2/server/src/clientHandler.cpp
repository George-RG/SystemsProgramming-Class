#include "clientHandler.hpp"

#include <unistd.h>

#include <iostream>

using namespace std;

void* clientHandler(void* arg)
{
    maskSIGPIPEandSIGINT();
    
    size_t commandSize;
    
    Server* server = ((ClientHandlerArgs*)arg)->server;
    int clientFd = ((ClientHandlerArgs*)arg)->clientFd;
    delete (ClientHandlerArgs*)arg;

    // Log the new connection
    Logger::info("New connection on socket " + to_string(clientFd));
    server->incrementConnections();

    // Read the command
    void* data = readData(clientFd, &commandSize);
    if(data == NULL){
        Logger::error("Error reading command from client");
        return NULL;
    }

    Command* com = new Command(data, commandSize, '\0', clientFd);
    delete[] (char *)data;

    // Handle the command
    server->handleCommand(clientFd,com);

    // Close the connection
    if(server->findOrAdd(clientFd))
        closeSocket(clientFd);

    // Close
    server->decrementConnections();
    pthread_exit(NULL);
}