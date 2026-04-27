#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>

#include "config.h"
#include "pipeInterface.h"
#include "util.h"
#include "serverQueue.h"

extern QueuePtr jobQueue;
extern QueuePtr runningJobs;
extern QueuePtr signalQueue;

extern int sig_pipe_fd;

void exitGracefully(pid_t commander_pid)
{
    // Free the queue
    freeQueue(jobQueue);
    freeQueue(runningJobs);
    freeQueue(signalQueue);

    // Remove the existance file
    remove(EXISTANCE_FILE);

    if (commander_pid == -1)
    {
        exit(EXIT_FAILURE);
    }

    close(sig_pipe_fd);

    if(remove(SIGNALS_PIPE) == -1)
    {
        perror("Failed to remove sig pipe");
        exit(EXIT_FAILURE);
    }

    if(commander_pid == 0)
    {
        exit(EXIT_SUCCESS);
    }

    // Send a message to the commander
    char *pipe_name = getPipeFromServer(commander_pid);

    int pipe = open(pipe_name, O_WRONLY);
    if (pipe == -1)
    {
        fprintf(stderr, "[ JobServer ] File %s not found pid: %d\n", pipe_name, commander_pid);
        perror("open");
        exit(EXIT_FAILURE);
    }

    char msg[] = "Server terminated";
    int written = writePipe(pipe, msg, sizeof(msg));
    close(pipe);
    free(pipe_name);

    if (written != sizeof(msg))
    {
        exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
}