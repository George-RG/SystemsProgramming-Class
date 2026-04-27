#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <asm-generic/signal-defs.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <wait.h> 
#include <sys/stat.h>
#include <errno.h>

#include "config.h"
#include "util.h"

int getServerPID(void)
{
    // Get the PID of the server from the file
    FILE *ex_file = fopen(EXISTANCE_FILE, "r");

    if (ex_file == NULL) {
        printf("Server is not running\n");
        return -1;
    }

    int pid;
    fscanf(ex_file, "%d", &pid);
    fclose(ex_file);

    return pid;
}

void serverStartedHandler(int signo) {
    if (signo != SIGIO) {
        fprintf(stderr, "Unexpected signal\n");
        exit(1);
    }
}

void startServer() {
    // Check if the server is running
    FILE *ex_file = fopen(EXISTANCE_FILE, "r");
    if (ex_file != NULL) {
        int pid;
        fscanf(ex_file, "%d", &pid);

        if(kill(pid, 0) != 0 && errno == ESRCH)
        {
            fprintf(stderr, "[ Commander ] Warning server is not running but existance file exists\n");
            fprintf(stderr, "[ Commander ] Starting new server to be safe\n");
        }
        else
        {
            fclose(ex_file);
            return;
        }
    }

    addFullSigHandler(SIGIO, serverStartedHandler, SA_RESETHAND|SA_RESTART);

    // Start the server
    pid_t pid = fork();
    if (pid == 0) {
        execl("jobExecutorServer", "jobExecutorServer", NULL);
        exit(1);
    }

    pause();
}

void initializeConnection(void)
{
    // Create pipes for communication
    char pipe_to_server[100];
    char pipe_from_server[100];

    sprintf(pipe_to_server, "%s.%d", PIPE_TO_SERVER, getpid());
    sprintf(pipe_from_server, "%s.%d", PIPE_FROM_SERVER, getpid());

    if(mkfifo(pipe_to_server, 0644) == -1)
    {
        perror("Error creating pipe");
        exit(1);
    }

    if(mkfifo(pipe_from_server, 0644) == -1)
    {
        perror("Error creating pipe");
        exit(1);
    }
}

void closeConnection(void)
{
    // Close the pipes
    char pipe_to_server[100];
    char pipe_from_server[100];

    sprintf(pipe_to_server, "%s.%d", PIPE_TO_SERVER, getpid());
    sprintf(pipe_from_server, "%s.%d", PIPE_FROM_SERVER, getpid());

    if(remove(pipe_to_server) == -1)
    {
        perror("Error deleting pipe");
        exit(1);
    }

    if(remove(pipe_from_server) == -1)
    {
        perror("Error deleting pipe");
        exit(1);
    }
}

void notifyServer(pid_t server_pid, pid_t own_pid)
{
    int pipe_fd = open(SIGNALS_PIPE, O_WRONLY);

    write(pipe_fd,&own_pid, sizeof(own_pid));

    close(pipe_fd);

    kill(server_pid, SIGUSR1);
}