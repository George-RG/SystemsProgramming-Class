#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h> 

#include "config.h"
#include "commanderUtil.h"
#include "pipeInterface.h"
#include "util.h"

extern char* knownCommands[];

extern char beautyMode;

void helpExit() {
    printf("Usage: jobCommander %s\n", knownCommands[EXIT]);
    printf("Terminate the jobExecutorServer\n");
}

int stopServer(int argc) 
{
    if (argc != 0) {
        helpExit();
        return 1;
    }

    int server_pid = getServerPID();
    if (server_pid == -1)
        return 1;

    // Send the signal to the server
    kill(server_pid, SIGINT);

    // Await server transmission
    char* pipe_name = getPipeFromServer(getpid());

    int pipe = open(pipe_name, O_RDONLY);
    if (pipe == -1) {
        fprintf(stderr, "[ Commander ] File %s not found pid:%d \n", pipe_name, getpid());
        perror("open");
        exit(1);
    }
    int msg_size;
    char* msg = readPipe(pipe, &msg_size);
    close(pipe);

    if(beautyMode)
        printf("[ Commander ] Server responded with: %s\n", msg);
    else
        printf("%s\n", msg);
        
    free(msg);
    free(pipe_name);

    return 0;
}