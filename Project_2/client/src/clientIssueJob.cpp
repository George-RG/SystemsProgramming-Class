#include "clientIssueJob.hpp"

#include <unistd.h>
#include <sys/socket.h>

void showHelpIssueJob()
{
    Logger::info("Usage: jobCommander [serverName] [portNum] issueJob [job/options]");
    Logger::info("Issue a job to be run on the server");
    Logger::info("Options:");
    Logger::info("  -h, --help\t\tShow this help message and exit");
    Logger::info("Job:");
    Logger::info("  Any command that you would like to run on the server");
}

int issueJob(ArgumentParser* args)
{
    int ret = 0;
    char* output = nullptr;

    if(args->getNumArgs() == 0 || args->getArg(0) == "-h" || args->getArg(0) == "--help")
    {
        if(args->getNumArgs() == 0)
            Logger::error("No job specified");
            
        showHelpIssueJob();
        return 0;
    }
    Logger::debug("Issuing job");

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
    string responseStr(response);
    if (responseStr.find("submitted") == string::npos)
    {
        Logger::error(response);
        ret = 1;
        goto issueJob_cleanup;
    }
    Logger::info(response);

    // Read the output file
    output = (char*)readData(sockfd, &size);
    Logger::info(output);

issueJob_cleanup:

    delete[] command;
    delete[] response;
    delete[] output;

    close(sockfd);
    return ret;
}
