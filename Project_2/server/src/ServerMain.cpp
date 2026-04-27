#include <sstream>
#include <iostream>
#include <string>
#include <cstring>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "Server.hpp"
#include "workerHandler.hpp" // This needs to be included here to avoid circular dependencies

using namespace std;

void Server::openSocket()
{
    this->socketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->socketFd < 0)
        handle_error_exit("opening socket");

    struct sockaddr_in serverAddress;
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(this->port);

    if (bind(this->socketFd, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
        handle_error_exit("bind socket");

    if (listen(this->socketFd, 16) < 0)
        handle_error_exit("listen");
}

void Server::startWorkerThreads()
{
    this->threadPool = new pthread_t[this->threadPoolSize];

    for (int i = 0; i < this->threadPoolSize; i++)
    {
        WorkerHandlerArgs* args = new WorkerHandlerArgs();
        args->workerId = i;
        args->server = this;

        if (pthread_create(&this->threadPool[i], NULL, workerHandler, args))
            handle_error_exit("creating worker thread");
    }
}

Server::Server(int port, int bufferSize, int threadPoolSize)
{
    // Initialize the configuration variables
    this->port = port;
    this->bufferSize = bufferSize;
    this->threadPoolSize = threadPoolSize;

    // Open the socket
    this->openSocket();
    
    // Initialize the active connections counter
    this->activeConnections = 0;
    if(pthread_mutex_init(&this->activeConnectionsMutex, NULL))
        handle_error_exit("initializing mutex");

    if(pthread_cond_init(&this->activeConnectionsCond, NULL))
        handle_error_exit("initializing condition variable");

    // Initialize the close file descriptors vector
    if(pthread_mutex_init(&this->closeFdsMutex, NULL))
        handle_error_exit("initializing mutex");

    // Initialize the concurrency mutex and condition variable
    if(pthread_mutex_init(&this->concurrencyMutex, NULL))
        handle_error_exit("initializing mutex");

    if(pthread_cond_init(&this->concurrencyCond, NULL))
        handle_error_exit("initializing condition variable");
    
    // Initialize the job id counter
    this->jobIdCounter = 0;
    if(pthread_mutex_init(&this->jobIdCounterMutex, NULL))
        handle_error_exit("initializing mutex");

    // Create the buffer as well as the thread pool
    this->jobBuffer = new Buffer(this->bufferSize);

    // Start the worker threads
    this->concurrency = DEFAULT_CONCURRENT_RUNNING_JOBS;
    this->alive = true;
    this->main_thread = pthread_self();
    this->startWorkerThreads();

    Logger::info("Server started on port " + to_string(this->port));
}

Server::~Server()
{
    if (this->socketFd != -1)
        if (close(this->socketFd) < 0)
            handle_error_exit("closing socket");

    Logger::info("Server stopped");
}

int Server::checkForConnections()
{
    int clientFd = accept(this->socketFd, NULL, NULL);
    if (clientFd < 0)
    {
        Logger::error("accepting connection");
        Logger::error(strerror(errno));
    }

    // Launch a new thread to handle the connection
    return clientFd;
}

void Server::incrementConnections()
{
    pthread_mutex_lock(&this->activeConnectionsMutex);
    this->activeConnections++;
    pthread_mutex_unlock(&this->activeConnectionsMutex);
}

void Server::decrementConnections()
{
    pthread_mutex_lock(&this->activeConnectionsMutex);
    this->activeConnections--;
    pthread_cond_signal(&this->activeConnectionsCond);
    pthread_mutex_unlock(&this->activeConnectionsMutex);
}

int Server::getConnections()
{
    int connections;
    pthread_mutex_lock(&this->activeConnectionsMutex);
    connections = this->activeConnections;
    pthread_mutex_unlock(&this->activeConnectionsMutex);

    return connections;
}

bool Server::findOrAdd(int fd)
{
    bool found = false;
    pthread_mutex_lock(&this->closeFdsMutex);
    for (size_t i = 0; i < this->closeFds.size(); i++)
    {
        if (this->closeFds[i] == fd)
        {
            found = true;

            // Remove the fd from the vector
            this->closeFds.erase(this->closeFds.begin() + i);

            break;
        }
    }

    if (!found)
        this->closeFds.push_back(fd);

    pthread_mutex_unlock(&this->closeFdsMutex);

    return found;
}

int Server::generateJobId()
{
    int id;
    pthread_mutex_lock(&this->jobIdCounterMutex);
    id = this->jobIdCounter++;
    pthread_mutex_unlock(&this->jobIdCounterMutex);

    return id;
}

bool Server::isRunning()
{
    return this->alive;
}

bufferStatus Server::checkBufferForData(){
    return this->jobBuffer->checkForData();
}

void Server::stop(){
    // We dont need to lock the mutex here because it is not critical
    this->alive = false;

    // stop the socket from listening
    if (shutdown(this->socketFd, SHUT_RDWR) < 0)
    {
        Logger::error("Problem shutting down socket");
        Logger::error(strerror(errno));
    }
    
    // Kill the buffer if it is not alive
    if (this->jobBuffer->isAlive())
    {
        this->jobBuffer->kill();
        this->jobBuffer->applyToAll(cancelCommand, this);
    }

    // Unlock the threads from waiting for concurrency
    pthread_mutex_lock(&this->concurrencyMutex);

    this->concurrency = this->threadPoolSize + 2;
    pthread_cond_broadcast(&this->concurrencyCond);

    pthread_mutex_unlock(&this->concurrencyMutex);


    // Wait for the threads to finish
    for (int i = 0; i < this->threadPoolSize; i++)
    {
        if (pthread_join(this->threadPool[i], NULL))
        {
            Logger::error("Problem joining thread");
            Logger::error(strerror(errno));
        }
    }

    // Wait for all the connections to finish
    pthread_mutex_lock(&this->activeConnectionsMutex);
    while(this->activeConnections > 0)
        pthread_cond_wait(&this->activeConnectionsCond, &this->activeConnectionsMutex);

    pthread_mutex_unlock(&this->activeConnectionsMutex);

    // After this point only the main thread is running
    // So we can free all the memmory

    pthread_mutex_destroy(&this->activeConnectionsMutex);
    pthread_cond_destroy(&this->activeConnectionsCond);

    pthread_mutex_destroy(&this->closeFdsMutex);

    pthread_mutex_destroy(&this->concurrencyMutex);
    pthread_cond_destroy(&this->concurrencyCond);

    pthread_mutex_destroy(&this->jobIdCounterMutex);

    delete[] this->threadPool;
    delete this->jobBuffer;
}