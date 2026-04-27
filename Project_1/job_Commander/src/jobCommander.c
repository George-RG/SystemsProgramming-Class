#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <wait.h> 
#include <signal.h>
#include <asm-generic/signal-defs.h>

#include "config.h"
#include "commanderExit.h"
#include "commanderIssueJob.h"
#include "commanderSetConcurrency.h"
#include "commanderStop.h"
#include "commanderPoll.h"
#include "commanderUtil.h"
#include "util.h"

extern char* knownCommands[];

char beautyMode = BEAUTY_PRINT;

int showUsage()
{
    printf("Usage: jobCommander [command] [options]\n");
    printf("Commands:\n");
    printf("   %-15s\tShows this help message\n","help");
    printf("   %-15s\tStarts a new Job\n","issueJob");
    printf("   %-15s\tChanges the number of possible concurrently executed jobs\n","setConcurrency");
    printf("   %-15s\tStops a running Job or removes a queued job from the queue\n","stop");
    printf("   %-15s\tShows info about the currently running or queued jobs\n","poll");
    printf("   %-15s\tTerminate the jobExecutorServer\n","exit");
    printf("\nUse jobCommander help [command] for more information on a command and its options\n");
    return 0;
}

int getCommandIndex(char* command) {
    for (long unsigned int i = 0; i < COMMAND_COUNT; i++) {
        if (strcmp(command, knownCommands[i]) == 0) {
            return i;
        }
    }

    printf("[ Commander ] Unknown command: %s\n", command);
    return UNKNOWN_COMMAND;
}

int commandHandler(int commandIndex, int argc, char *argv[]) {
    int ret = 0;

    if (commandIndex != UNKNOWN_COMMAND)
    { 
        startServer();
        initializeConnection();
    }

    switch (commandIndex) {
        case ISSUE_JOB:
            ret = issueJob(argc, argv);
            break;
        case SET_CONCURRENCY:
            setConcurrency(argc, argv);
            break;
        case STOP:
            ret = stop(argc, argv);
            break;
        case POLL:
            ret = poll(argc, argv);
            break;
        case EXIT:
            ret = stopServer(argc);
            break;
        default:
            showUsage();
            ret = EXIT_FAILURE;
            break;
    }

    if (commandIndex != UNKNOWN_COMMAND) {
        closeConnection();
    }

    return ret;
}

void helpHandler(int commandID)
{
    if(commandID == UNKNOWN_COMMAND)
    {
        printf("[ Commander ] Unknown command\n");
        showUsage();
        return;
    }

    switch (commandID)
    {
        case ISSUE_JOB:
            helpIssueJob();
            break;
        case SET_CONCURRENCY:
            helpSetConcurrency();
            break;
        case STOP:
            helpStop();
            break;
        case POLL:
            helpPoll();
            break;
        case EXIT:
            helpExit();
            break;
        default:
            break;
    }

    return;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        showUsage();
        return 0;
    }
    
    if (argc == 2 && strcmp(argv[1], "help") == 0) {
        showUsage();
        return 0;
    }

    if (strcmp(argv[1], "help") == 0) {
        helpHandler(getCommandIndex(argv[2]));
        return 0;
    }

    return commandHandler(getCommandIndex(argv[1]), argc-2, argv+2);
}