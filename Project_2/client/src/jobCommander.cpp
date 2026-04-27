#include "ArgumentParser.hpp"
#include "logger.hpp"
#include "util.hpp"
#include "socketCommunicationHandler.hpp"
#include "clientUtil.hpp"

#include "clientIssueJob.hpp"
#include "clientConcurrency.hpp"
#include "clientStop.hpp"
#include "clientExit.hpp"
#include "clientPoll.hpp"

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <netdb.h>

using namespace std;

int main(int argc, char *argv[]) {
    Logger::setLevel(CLIENT_LOGGER_LEVEL);

    ArgumentParser* args = new ArgumentParser(argc, argv);

    if(!args->isValid()){
        showHelp();
        return 1;
    }

    if (args->getCommandID() == HELP){
        showHelp();
        return 0;
    }

    int result = 0;
    switch (args->getCommandID()){
        case ISSUE_JOB:
            result = issueJob(args);
            break;
        case SET_CONCURRENCY:
            result = setConcurrency(args);
            break;
        case STOP:
            result = stopJob(args);
            break;
        case EXIT:
            result = exitServer(args);
            break;
        case POLL:
            result = pollJobs(args);
            break;
        default:
            Logger::error("Unknown command");
            result = 1;
    }

    delete args;

    return result;
}