#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <asm-generic/signal-defs.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <linux/limits.h>

#include "config.h"
#include "serverExit.h"
#include "serverIssueJob.h"
#include "serverSetConcurrency.h"
#include "serverStop.h"
#include "serverPoll.h"
#include "util.h"
#include "serverUtil.h"
#include "pipeInterface.h"
#include "serverQueue.h"
#include "jobHandler.h"

extern QueuePtr jobQueue;
extern QueuePtr runningJobs;

extern QueuePtr signalQueue;
extern signalLog exitSignal ;

int sig_pipe_fd;
char beautyMode = BEAUTY_PRINT;

void executeCommand(command id, int argc, char** argv, pid_t commander_pid) {
    if (argc == 0) {
        fprintf(stderr, "[ JobServer ] No arguments provided\n");
        return;
    }

    if (argv == NULL) {
        fprintf(stderr, "[ JobServer ] Invalid argument array\n");
        return;
    }
    
    switch (id) {
        case ISSUE_JOB:
            issueJob(argc, argv, commander_pid);
            break;
        case SET_CONCURRENCY:
            setConcurrency(argc, argv);
            break;
        case STOP:
            stop(argc, argv, commander_pid);
            break;
        case POLL:
            poll(argc, argv, commander_pid);
            break;
        case EXIT:
            exitGracefully(commander_pid);
            break;
        default:
            fprintf(stderr, "[ JobServer ] Invalid command ID: %d\n", id);
            break;
    }
}

void commandParser(pid_t commander_pid) {
    // Open the pipe
    char* pipeName = getPipeToServer(commander_pid);
    int pipeFd = open(pipeName, O_RDONLY);
    if (pipeFd == -1) {
        perror("Error opening pipe");
        return;
    }

    // Read the command and arguments
    void* command = readPipe(pipeFd, NULL);
    close(pipeFd);
    free(pipeName);

    int commandID = *((int*)command);
    char* commandStr = (char*)(command + sizeof(int));
    char splitter[2]; splitter[0] = 6; splitter[1] = 0;

    // Transform the command into an array of arguments
    int argc = countChars(commandStr, 6) + 1;
    char** argv = malloc((argc+1) * sizeof(char*));
    argv[argc] = NULL;
    char* temp = strtok(commandStr, splitter);
    for (int i = 0; i < argc; i++) {
        argv[i] = malloc(strlen(temp) + 1);
        strcpy(argv[i], temp);
        temp = strtok(NULL, splitter);
    }

    free(command);

    // Execute the command
    executeCommand(commandID, argc, argv, commander_pid);
}

void signalLogger(int signo, siginfo_t * info, void * context) {
    if (signo != SIGUSR1 && signo != SIGCHLD && signo != SIGINT) {
        return;
    }

    if (context == NULL) {
        return;
    }

    if(signo == SIGINT) {
        exitSignal.signal = signo;
        exitSignal.sender_pid = info->si_pid;
        return;
    }

    pid_t sender_pid = info->si_pid;

    signalLog* log = malloc(sizeof(signalLog));
    log->signal = signo;
    log->sender_pid = sender_pid;

    enqueue(signalQueue, log);
}

void handleCommanders(void)
{
    pid_t commander_pid;

    while(true)
    {
        int res = read(sig_pipe_fd,&commander_pid,sizeof(commander_pid));

        if (res == 0)
            break;

        if (res == -1)
        {
            perror("read");
            break;
        }

        commandParser(commander_pid);
    }
}

int main(int argc, char *argv[]) {

    // Update the Existance file
    FILE *ex_file = fopen(EXISTANCE_FILE, "w");
    if (ex_file == NULL) {
        perror("Error opening file");
        return 1;
    }

    // Write the PID to the file
    fprintf(ex_file, "%d", getpid());
    fclose(ex_file);

    // Create the signal Pipe
    mkfifo(SIGNALS_PIPE,0644);
    sig_pipe_fd = open(SIGNALS_PIPE, O_RDONLY | O_NONBLOCK);

    // Add the signal handlers
    addFullSigAction(SIGINT, signalLogger, 0);
    addFullSigAction(SIGUSR1, signalLogger, SA_RESTART | SA_SIGINFO);
    addFullSigAction(SIGCHLD, signalLogger, SA_RESTART | SA_SIGINFO);

    // Initialize the job queue
    jobQueue = createQueue(freeJob, compareJobIds);
    runningJobs = createQueue(freeJob, compareJobPids);
    signalQueue = createQueue(free, sigCompare);

    // Add the cwd to the PATH
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));

    char* path = getenv("PATH");
    char* newPath = malloc(strlen(path) + strlen(cwd) + 2); // +2 for the colon and null terminator
    strcpy(newPath, path);
    strcat(newPath, ":");
    strcat(newPath, cwd);
    newPath[strlen(path) + strlen(cwd) + 1] = '\0';
    setenv("PATH", newPath, 1);
    free(newPath);

    if(beautyMode)
        printf("[ JobServer ] Server initialized successfully\n");

    // Notify the parent process that the server has started
    if(argc > 1 && strcmp(argv[1], "tty") == 0) {
        if(beautyMode)
            printf("[ JobServer ] Running in tty mode\n");
    }
    else {
        kill(getppid(), SIGIO);
    }

    while (exitSignal.signal == -1) {
        
        if(isEmpty(signalQueue)) {
            pause();
            continue;
        }

        signalLog* log = dequeue(signalQueue);

        switch (log->signal)
        {
            case SIGUSR1:
                handleCommanders();
                break;
            case SIGCHLD:
                handleJobStop();
                break;
            default:
                fprintf(stderr, "[ JobServer ] Invalid signal received: %d\n", log->signal);
                break;
        }

        free(log);
    }

    exitGracefully(exitSignal.sender_pid);
}