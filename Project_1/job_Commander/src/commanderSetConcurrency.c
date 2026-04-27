#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#include <fcntl.h>

#include "config.h"
#include "util.h"
#include "pipeInterface.h"
#include "commanderUtil.h"

extern char* knownCommands[];
extern char beautyMode;

void helpSetConcurrency() {
    printf("Usage: jobCommander %s <concurrency>\n", knownCommands[SET_CONCURRENCY]);
    printf("Set the concurrency of the server\n");
    printf("Arguments:\n");
    printf("    <concurrency> - The number of jobs that can be run concurrently\n");
}

int setConcurrency(int argc, char* argv[]) {
    if (argc != 1) {
        helpSetConcurrency();
        return EXIT_FAILURE;
    }

    int concurrency = atoi(argv[0]);

    if (concurrency < 1) {
        printf("Concurrency must be a positive integer\n");
        helpSetConcurrency();
        return EXIT_FAILURE;
    }

    char tmp[30];
    sprintf(tmp, "%d", concurrency);
    size_t full_command_size = sizeof(int) + strlen(tmp) + 1;

    void* full_command = malloc(full_command_size);

    int* command_id = (int*)full_command;
    *command_id = SET_CONCURRENCY;

    char* command = (char*)(full_command + sizeof(int));
    strncpy(command, tmp, full_command_size - sizeof(int));
    command[full_command_size - sizeof(int)] = '\0';

    // Notify the server
    notifyServer(getServerPID(),getpid());

    // Open the pipe
    char* pipe_name = getPipeToServer(getpid());
    int pipe_fd = open(pipe_name, O_WRONLY);
    if (pipe_fd == -1) {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }

    writePipe(pipe_fd, full_command, full_command_size);

    close(pipe_fd);
    free(pipe_name);
    free(full_command);

    if(beautyMode)
        printf("[ Commander ] Concurrency set to %d\n", concurrency);

    return EXIT_SUCCESS;
}