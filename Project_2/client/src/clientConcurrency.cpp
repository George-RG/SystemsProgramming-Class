#include "clientConcurrency.hpp"

#include <unistd.h>
#include <sys/socket.h>

void showHelpConcurrency()
{
    Logger::info("Usage: jobCommander [serverName] [portNum] setConcurrency [concurrency/options]");
    Logger::info("Change the number of possible concurrently executed jobs on the server");
    Logger::info("Options:");
    Logger::info("  -h, --help\t\tShow this help message and exit");
    Logger::info("concurrency:");
    Logger::info("  A positive integer representing the number of jobs that can be run concurrently");
}


int setConcurrency(ArgumentParser* args)
{
    if(args->getNumArgs() == 0 || !isNumber(args->getArg(0)) || stoi(args->getArg(0)) < 1 || args->getArg(0) == "-h" || args->getArg(0) == "--help")
    {
        if(args->getNumArgs() == 0)
            Logger::error("No concurrency specified");

        if (!isNumber(args->getArg(0)) || stoi(args->getArg(0)) < 1)
            Logger::error("Invalid concurrency (must be positive integer)");
            
        showHelpConcurrency();
        return 0;
    }
    Logger::debug("Setting concurrency");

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

    // Read response first response
    char* response = (char*)readData(sockfd, &size);
    Logger::info(response);

    delete[] command;
    delete[] response;

    close(sockfd);
    return 0;
}