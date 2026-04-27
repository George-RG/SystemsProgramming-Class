#pragma once

#include "util.hpp" 
#include "logger.hpp"
#include "config.hpp"
#include "Buffer.hpp"
#include "Command.hpp"
#include "socketCommunicationHandler.hpp"

#include <pthread.h>

#include <vector>

class Server
{
    private:
        // Configuration variables
        int port;
        int bufferSize;
        int threadPoolSize;
        int concurrency;

        // Some server critical variables
        bool alive;                 // Variable to check if the server is running
        int socketFd;               // File descriptor for the main socket
        pthread_t* threadPool;      // Array to store the worker thread ids
        pthread_t main_thread;      // Main thread id
        Buffer* jobBuffer;          // Buffer to store the jobs

        // Varible to monitor the active connections
        // Along with the mutex and condition variable to handle the multithreading
        int activeConnections;
        pthread_mutex_t activeConnectionsMutex;
        pthread_cond_t activeConnectionsCond;

        // This is a vector to handle the connections that need to be closed
        // This is because in some cases multiple threads might try to close the same connection
        std::vector<int> closeFds;
        pthread_mutex_t closeFdsMutex;

        //Mutex and condition variable to handle the concurrency of the server
        pthread_mutex_t concurrencyMutex;
        pthread_cond_t concurrencyCond;

        // Job Id counter
        int jobIdCounter;
        pthread_mutex_t jobIdCounterMutex;
        // Function to generate a new job id
        int generateJobId();

        // Some internal initialzation and management functions
        void openSocket();                                      // Function to open the socket
        void startWorkerThreads();                              // Function to start the worker threads
        void changeConcurrency(int value);                      // Function to change the concurrency

        // Functions to handle all the diffrent client commands
        int handlerIssueJob(int clientFd, Command* cmd);        // Handler for the issue job command
        int handlerSetConcurrency(int clientFd, Command* cmd);  // Handler for the set concurrency command
        int handlerStop(int clientFd, Command* cmd);            // Handler for the stop command
        int handlerExit(int clientFd, Command* cmd);            // Handler for the exit command
        int handlerPoll(int clientFd, Command* cmd);            // Handler for the poll command

    public:
        // Initialize the server 
        // This will create a socket and bind it to the given port
        // The sever will listen for new connections after this
        Server(int port, int bufferSize, int threadPoolSize);
        ~Server();

        // Check for new connections
        // If a new connection is found it gets accepted and its file descriptor is returned
        int checkForConnections();

        // Functions to handle active connections
        // Add a new connection
        void incrementConnections();
        // Remove a connection
        void decrementConnections();
        // Get the number of active connections
        int getConnections();

        // Function to handle the client commands
        int handleCommand(int clientFd, Command* com);

        // Find or add a file descriptor to the close vector
        // This function will return true if the file descriptor was found and false if it was added
        bool findOrAdd(int fd);

        // Function to check if the server is running
        bool isRunning();

        // Function to check if a thread is allowed to run based on the concurrency
        // This function will block the thread until it is allowed to run
        // This function will return true if the thread was blocked and false if it was allowed to run
        bool checkConcurrency(int threadId);

        // Function to get a job from the buffer 
        // Returns BUFFER_OK if the job was found
        // Returns BUFFER_EMPTY if the buffer is empty
        // Returns BUFFER_DEAD if the buffer is dead
        bufferStatus getJob(Command* &job);

        // Function to check the buffer for data, this function will block until there is data
        // Returns BUFFER_OK if the buffer has data
        // Returns BUFFER_DEAD if the buffer is dead
        // Returns BUFFER_FAIL if there was an error
        // Returns BUFFER_WAITED if the buffer was empty and the function waited
        bufferStatus checkBufferForData();
        
        // Execute a job
        // This function will fork a new process and execute the job
        int execute(Command* job);

        // Function to stop the server
        void stop();
};