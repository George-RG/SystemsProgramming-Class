#pragma once

#include "Server.hpp"

#include "Command.hpp"

typedef struct
{
    int workerId;
    Server* server;
} WorkerHandlerArgs;

void* workerHandler(void* args);