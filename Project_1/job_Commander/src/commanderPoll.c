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

extern char beautyMode;

void helpPoll()
{
    printf("Usage: jobCommander poll queued/running\n");
    printf("Show the jobs that are queued or running\n");
}

void printTableHeader(char* type)
{
    printf("[ Commander ] Showing %s jobs\n", type);
    printf("[ Commander ]  \n");
    printf("[ Commander ]  ┌──────────┬──────────────────────────────────────────┬──────────────┐\n");
    printf("[ Commander ]  │  job ID  │                  Command                 │  Queue  Pos  │\n");
    printf("[ Commander ]  ├──────────┼──────────────────────────────────────────┼──────────────┤\n");
}

void printPrettyJob(char* job)
{
    char* job_id = strtok(job, "#");
    char* command = strtok(NULL, "#");
    char* queue_pos = strtok(NULL, "#");

    if(strlen(command) > 40)
    {
        command[37] = '.';
        command[38] = '.';
        command[39] = '.';
        command[40] = '\0';
    }

    printf("[ Commander ]  │ %-8s │ %-40s │ %-12s │\n", job_id, command, queue_pos);
}

void printUglyJob(char* job)
{
    char* job_id = strtok(job, "#");
    char* command = strtok(NULL, "#");
    char* queue_pos = strtok(NULL, "#");

    printf("<%s ,%s ,%s>\n", job_id, command, queue_pos);
}

void showPrettyEmpty(char* type)
{
    printf("[ Commander ] No %s jobs found\n", type);
}

int showPollResponse(char* type){
    char* pipe_name = getPipeFromServer(getpid());
    int pipe_fd = open(pipe_name, O_RDONLY);
    if(pipe_fd == -1)
    {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }
        
    void* response = readPipe(pipe_fd, NULL);
    if(strcmp(response, "#EMPTY") == 0)
    {
        if (beautyMode)
            showPrettyEmpty(type);
        else
            printf("<>\n");
     
        free(response); 
        response = readPipe(pipe_fd, NULL); // Read the #END
        if(strcmp(response, "#END") != 0)
            fprintf(stderr, "Error reading from pipe\n");
        
        goto end;
    }

    if(beautyMode)
        printTableHeader(type);

    while(strcmp(response, "#END") != 0)
    {

        if(beautyMode)
            printPrettyJob((char*)response);
        else
            printUglyJob((char*)response);

        free(response);
        response = readPipe(pipe_fd, NULL);
    }

    if (beautyMode)
        printf("[ Commander ]  └──────────┴──────────────────────────────────────────┴──────────────┘\n"); // End of table

end:
    close(pipe_fd);
    free(response);
    free(pipe_name);

    return EXIT_SUCCESS;
}

int poll(int argc, char* argv[])
{
    if(argc != 1)
    {
        helpPoll();
        return EXIT_FAILURE;
    }

    if(strcmp(argv[0], "queued") != 0 && strcmp(argv[0], "running") != 0)
    {
        printf("Invalid argument\n");
        helpPoll();
        return EXIT_FAILURE;
    }

    int full_command_size = sizeof(int) + strlen(argv[0]) + 1;

    void* full_command = malloc(full_command_size);
    *((int*)full_command) = POLL;
    char* command_str = (char*)(full_command + sizeof(int));

    strncpy(command_str, argv[0], full_command_size - sizeof(int));
    command_str[full_command_size - sizeof(int) - 1] = '\0';

    // Notify the server
    notifyServer(getServerPID(),getpid());

    // Open the pipe
    char* pipe_name = getPipeToServer(getpid());
    int pipe_fd = open(pipe_name, O_WRONLY);
    if(pipe_fd == -1)
    {
        perror("Error opening pipe");
        return EXIT_FAILURE;
    }

    // Write the command
    writePipe(pipe_fd, full_command, full_command_size);

    close(pipe_fd);
    free(full_command);
    free(pipe_name);

    return showPollResponse(argv[0]);
}