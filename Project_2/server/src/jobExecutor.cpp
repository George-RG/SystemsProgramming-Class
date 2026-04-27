#include <string>
#include <iostream>

#include "util.hpp"
#include "logger.hpp"
#include "config.hpp"
#include "Server.hpp"
#include "clientHandler.hpp"
#include "exitHandler.hpp"

#include <csignal>
#include <climits>
#include <cstring>

#include "unistd.h"

using namespace std;

Server* serverglobal;

void showHelp(void)
{
    printf("Usage: ./jobExecutorServer [port] [bufferSize] [threadPoolSize]\n");
    printf("  portnum\t\t The port number that the server will listen to\n");
    printf("  bufferSize\t\t The size of the buffer for the waiting jobs\n");
    printf("  threadPoolSize\t The number of worker threads in the thread pool\n");
}

bool checkArgs(int argc, char *argv[])
{
    if (argc < 4)
    {
        cerr << "Not enough arguments" << endl;
        return false;
    }

    if (!isNumber(argv[1]))
    {
        cerr << "Invalid port number" << endl;
        return false;
    }

    if (!isNumber(argv[2]))
    {
        cerr << "Invalid buffer size" << endl;
        return false;
    }

    if (!isNumber(argv[3]))
    {
        cerr << "Invalid thread pool size" << endl;
        return false;
    }

    return true;
}

void addCwdToPath(void)
{
    // Add the cwd to the PATH
    char cwd[PATH_MAX];
    if(getcwd(cwd, sizeof(cwd))==NULL)
        exit(1);

    char* path = getenv("PATH");
    char* newPath = new char[strlen(path) + strlen(cwd) + 2]; // +2 for the colon and null terminator
    strcpy(newPath, path);
    strcat(newPath, ":");
    strcat(newPath, cwd);
    newPath[strlen(path) + strlen(cwd) + 1] = '\0';
    setenv("PATH", newPath, 1);
    delete[] newPath;
}

void startClientHandler(Server* server, int clientFd)
{
    ClientHandlerArgs* threadArgs = new ClientHandlerArgs();
    threadArgs->server = server;
    threadArgs->clientFd = clientFd;
    // Create a new thread to handle the connection
    pthread_t thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    // Detach the thread so that it cleans up after itself
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, &attr, clientHandler, (void*)threadArgs);
    pthread_attr_destroy(&attr);
}

int main(int argc, char *argv[])
{
    Logger::setLevel(SERVER_LOGGER_LEVEL);
     
    if (!checkArgs(argc, argv))
    {
        showHelp();
        return 1;
    }

    int port = atoi(argv[1]);
    int bufferSize = atoi(argv[2]);
    int threadPoolSize = atoi(argv[3]);

    addCwdToPath();

    // Ignore SIGPIPE
    struct sigaction act;
    act.sa_flags = 0;
    act.sa_restorer = NULL;
    sigfillset(&act.sa_mask);
    act.sa_handler = SIG_IGN;
    sigaction(SIGPIPE, &act, NULL);

    // Handle SIGINT
    act.sa_flags = 0;
    act.sa_handler = exitHandler;
    sigfillset(&act.sa_mask);
    act.sa_restorer = NULL;
    sigaction(SIGINT, &act, NULL);

    serverglobal = new Server(port, bufferSize, threadPoolSize);

    while (true)
    {
        int newConnection = serverglobal->checkForConnections();

        if (newConnection != -1)
        {
            startClientHandler(serverglobal, newConnection);
        }
    }
}
