#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#include <fcntl.h>

#include "pipeInterface.h"  
#include "util.h"
#include "config.h"
#include "commanderUtil.h"

extern char* knownCommands[];
extern char beautyMode;

void helpStop() {
    printf("Usage: jobCommander %s <jobID>\n", knownCommands[STOP]);
    printf("Stop a job with the given jobID\n");
    printf("Arguments:\n");
    printf("    <jobID> - The ID of the job to stop (format: job_XX)\n");
}

bool isNumber(char* str) {
    for (size_t i = 0; i < strlen(str); i++) {
        if (str[i] < '0' || str[i] > '9') {
            return false;
        }
    }
    return true;
}

int stop(int argc, char* argv[]) {
    if (argc != 1) {
        helpStop();
        return EXIT_FAILURE;
    }

    if(strncmp(argv[0], "job_", 4) != 0) {
        printf("Invalid jobID\n");
        helpStop();
        return EXIT_FAILURE;
    }

    if(!isNumber(argv[0] + 4)) {
        printf("jobID must be a positive integer\n");
        helpStop();
        return EXIT_FAILURE;
    }

    int jobID = atoi(argv[0] + 4);

    if (jobID < 0) {
        printf("jobID must be a positive integer\n");
        helpStop();
        return EXIT_FAILURE;
    }

    int full_command_size = sizeof(int) + strlen(argv[0] + 4) + 1;

    void* full_command = malloc(full_command_size);
    *((int*)full_command) = STOP;
    char* command_str = (char*)(full_command + sizeof(int));

    strncpy(command_str, argv[0] + 4, full_command_size - sizeof(int) );
    command_str[full_command_size - sizeof(int) -1 ] = '\0';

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

    // Wait for message from server
    pipe_name = getPipeFromServer(getpid());
    pipe_fd = open(pipe_name, O_RDONLY);    
    if (pipe_fd == -1) {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }

    void* response = readPipe(pipe_fd, NULL);
    close(pipe_fd);
    free(pipe_name);

    if (beautyMode)
        printf("[ Commander ] ");

    printf("%s\n", (char*)response);
    free(response);

    return EXIT_SUCCESS;
}




