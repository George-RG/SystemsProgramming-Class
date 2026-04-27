#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#include "config.h"
#include "serverUtil.h"
#include "serverQueue.h"
#include "jobHandler.h"
#include "pipeInterface.h"

extern QueuePtr jobQueue;
extern int nextJobID;

int issueJob(int argc, char** argv, pid_t commander_pid) {
    // Create the new job
    job* newJob = (job*)malloc(sizeof(job));
    if (newJob == NULL) {
        perror("[ JobServer ] Failed to allocate memory for new job\n");
        return -1;
    }

    newJob->id = nextJobID++;
    newJob->command_id = ISSUE_JOB;
    newJob->argc = argc;
    newJob->argv = argv;
    newJob->commander_pid = commander_pid;
    newJob->job_pid = -1;

    // Add the job to the queue
    if (enqueue(jobQueue, newJob) == -1) {
        fprintf(stderr, "[ JobServer ] Failed to add job to queue\n");
        freeJob(newJob);
        return -1;
    }

    int jobPosition = getSize(jobQueue);

    // Send a message to the commander that the job has been issued
    char* pipe_name = getPipeFromServer(commander_pid);
    int pipe_fd = open(pipe_name, O_WRONLY);

    int msg_size = 0;
    for (int i = 0; i < argc; i++) {
        msg_size += strlen(argv[i]) + 1;
    }

    char temp[20];
    snprintf(temp, 20, "%d#", newJob->id);
    msg_size += strlen(temp);

    snprintf(temp, 20, "%d#", jobPosition);
    msg_size += strlen(temp);

    char* msg = (char*)malloc(msg_size);
    snprintf(msg, msg_size, "%d#%d#", newJob->id, jobPosition);

    for (int i = 0; i < argc; i++) {
        strcat(msg, argv[i]);

        if (i != argc - 1)
            strcat(msg, " ");
    }

    writePipe(pipe_fd, msg, msg_size);
    close(pipe_fd);
    free(pipe_name);

    free(msg);

    updateRunningJobs();    

    return 0;
}