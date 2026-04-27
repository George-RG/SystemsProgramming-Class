#include "clientExit.hpp"

#include <unistd.h>
#include <sys/socket.h>

using namespace std;

void showHelpExit()
{
    Logger::info("Usage: jobCommander [serverName] [portNum] exit [options]");
    Logger::info("Terminate the jobExecutorServer");
    Logger::info("Options:");
    Logger::info("  -h, --help\t\tShow this help message and exit");
}

int exitServer(ArgumentParser* args)
{
    if(args->getNumArgs() == 1 && (args->getArg(0) == "-h" || args->getArg(0) == "--help"))
    {
        showHelpExit();
        return 0;
    }
    
    if(args->getNumArgs() != 0)
    {
        Logger::error("Invalid number of arguments");
        showHelpExit();
        return 0;
    }

    Logger::debug("Exiting server");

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

    char* response = (char*)readData(sockfd, &size);
    Logger::info(response);

    delete[] command;
    delete[] response;
    return 0;
}