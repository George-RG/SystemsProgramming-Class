#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>

#include "config.h"
#include "pipeInterface.h"
#include "util.h"
#include "commanderUtil.h"

extern char* knownCommands[];
extern char beautyMode;

void helpIssueJob() {
    printf("Usage: jobCommander %s <command>\n", knownCommands[ISSUE_JOB]);
    printf("Issue a new job to the server\n");
    printf("Arguments:\n");
    printf("    <command> - The command to be executed\n");
}

void printPrettyIssue(int jobId, char* command, int jobPosition) {
    printf("[ Commander ] Job Issued\n");
    printf("[ Commander ] \n");
    printf("[ Commander ] Job ID: job_%d\n", jobId);
    printf("[ Commander ] Command: %s\n", command);
    printf("[ Commander ] Queue Position: %d\n", jobPosition);
    printf("[ Commander ] \n");
}

int issueJob(int argc, char* argv[]){
    if (argc == 0)
    {
        helpIssueJob();
        return EXIT_FAILURE;
    }

    int full_command_size = 0;
    for (int i = 0; i < argc; i++) {
        full_command_size += strlen(argv[i]) + 1;
    }

    void* full_command = malloc(full_command_size + sizeof(int));
    char* command = (char*)(full_command + sizeof(int));
    command[0] = '\0';
    int* command_id = (int*)full_command;

    *command_id = ISSUE_JOB;
    char splitter[2]; splitter[0]= 6; splitter[1]= 0;

    for (int i = 0; i < argc; i++) {
        strcat(command, argv[i]);

        if (i != argc - 1)
            strcat(command, splitter);
    }

    // Notify the server
    notifyServer(getServerPID(),getpid());

    // Open the pipe
    char* pipe_name = getPipeToServer(getpid());
    int pipe_fd = open(pipe_name, O_WRONLY);
    if (pipe_fd == -1) {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }
    writePipe(pipe_fd, full_command, full_command_size + sizeof(int));
    close(pipe_fd);
    free(pipe_name);

    free(full_command);

    // Wait for the server to respond
    pipe_name = getPipeFromServer(getpid());
    pipe_fd = open(pipe_name, O_RDONLY);
    if (pipe_fd == -1) {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }

    char* response = readPipe(pipe_fd, NULL);

    close(pipe_fd);
    free(pipe_name);

    char* temp = strtok(response, "#");
    int jobId = atoi(temp);

    temp = strtok(NULL, "#");
    int jobPosition = atoi(temp);

    temp = strtok(NULL, "#");

    if(beautyMode)
        printPrettyIssue(jobId, temp, jobPosition);
    else
        printf("<job_%d,%s,%d>\n", jobId, temp, jobPosition);

    free(response);

    return 0;
}