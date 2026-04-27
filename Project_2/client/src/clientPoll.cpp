#include "clientPoll.hpp"

#include <unistd.h>
#include <sys/socket.h>

using namespace std;

void showHelpPoll()
{
    Logger::info("Usage: jobCommander [serverName] [portNum] poll [options]");
    Logger::info("Poll the server for the status of all jobs");
    Logger::info("Options:");
    Logger::info("  -h, --help\t\tShow this help message and exit");
}

int pollJobs(ArgumentParser* args)
{
    if(args->getNumArgs() == 1 && (args->getArg(0) == "-h" || args->getArg(0) == "--help"))
    {
        showHelpPoll();
        return 0;
    }

    if(args->getNumArgs() != 0)
    {
        Logger::error("Invalid number of arguments");
        showHelpPoll();
        return 0;
    }

    Logger::debug("Polling server");

    int sockfd = connectToServer(args->getServerName().c_str(), args->getPort());
    if (sockfd < 0)
        return 1;

    Logger::debug("Connected to server");
    // Send command

    size_t size;
    char* command = args->joinArgs('\0', size);

    writeData(sockfd, command, size);

    if(shutdown(sockfd, SHUT_WR) < 0)
    {
        Logger::error("Could not shutdown socket");
        Logger::error(strerror(errno));
        return 1;
    }

    // Read and print response
    char* response = (char*)readData(sockfd, NULL);
    string responseStr = "";
    while (strcmp(response, "##END##") != 0)
    {
        responseStr += response;
        delete[] response;
        response = (char*)readData(sockfd, NULL);
    }

    delete[] response;

    if (responseStr == "")
    {
        Logger::warn("No jobs found");
        goto cleanup;
    }

    Logger::info("======== Jobs ========");
    Logger::info(responseStr);
    Logger::info("======================");
    
cleanup:

    delete[] command;
    return 0;
}