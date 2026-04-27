#include "exitHandler.hpp"

#include <csignal>
#include <cstdlib>
#include <iostream>

using namespace std;

extern Server *serverglobal;

void exitHandler(int signal)
{
    if (signal != SIGINT)
    {
        Logger::error("Unwanted signal recieved");
        return;
    }

    serverglobal->stop();

    delete serverglobal;

    Logger::info("Server Closed");
    exit(0);
}