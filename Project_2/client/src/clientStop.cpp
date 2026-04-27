#include "clientStop.hpp"

#include <unistd.h>
#include <sys/socket.h>

void showHelpStop()
{
    Logger::info("Usage: jobCommander [serverName] [portNum] stop [JobID/options]");
    Logger::info("Stop a job that is currently waiting on the server");
    Logger::info("Options:");
    Logger::info("  -h, --help\t\tShow this help message and exit");
    Logger::info("JobID:");
    Logger::info("  A positive integer representing the ID of the job to stop");
}

int stopJob(ArgumentParser* args)
{
    if (args->getArg(0) == "-h" || args->getArg(0) == "--help")
    {
        showHelpStop();
        return 0;
    }

    if (args->getNumArgs() != 1)
    {
        Logger::error("Invalid number of arguments for stop command");
        showHelpStop();
        return 1;
    }

    // Check if the job id provided starts with 'job_'
    if (args->getArg(0).find("job_") != 0)
    {
        Logger::error("Invalid job id provided");
        return 1;
    }

    // Skip the 'job_' prefix
    args->setArg(0, args->getArg(0).substr(4));

    Logger::debug("Stopping job");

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