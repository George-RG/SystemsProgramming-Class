#pragma once

#include "Server.hpp"
#include "socketCommunicationHandler.hpp"
#include "util.hpp"
#include "logger.hpp"
#include "Command.hpp"


typedef struct
{
    int clientFd;
    Server* server;
} ClientHandlerArgs;


// This function is the entry point for the client handler thread
void* clientHandler(void* arg);