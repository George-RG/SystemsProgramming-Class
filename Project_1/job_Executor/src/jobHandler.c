#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#include "serverUtil.h"
#include "serverQueue.h"
#include "serverQueue.h"

extern QueuePtr jobQueue;
extern QueuePtr runningJobs;

extern int serverConcurrency;

int startJob(job* Job) {
    if (Job == NULL) {
        return -1;
    }
    
    int pid = fork();
    if (pid == -1) {
        perror("[ JobServer ] Failed to fork");
        return -1;
    }

    if (pid == 0) {
        execvp(Job->argv[0], Job->argv);
        perror("[ JobServer ] Failed to execute job");
        exit(EXIT_FAILURE);
    }

    Job->job_pid = pid;

    return 0;
}

void updateRunningJobs() {
    if (runningJobs == NULL) {
        fprintf(stderr, "[ JobServer ] Running jobs queue is NULL\n");
        return;
    }

    if (getSize(runningJobs) >= serverConcurrency) {
        return;
    }

    while (getSize(runningJobs) < serverConcurrency) {
        job* nextJob = (job*)dequeue(jobQueue);
        if (nextJob == NULL) {
            return;
        }

        startJob(nextJob);

        if (enqueue(runningJobs, nextJob) == -1) {
            fprintf(stderr, "[ JobServer ] Failed to add job to running jobs queue\n");
            freeJob(nextJob);
            return;
        }
    }

}

void handleJobStop() {
    int pid;
    bool removed = false;
    job tempJob;
    while((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        tempJob.job_pid = pid;
        
        removed = removeQueue(runningJobs, &tempJob, NULL);

        if (removed) {
            fprintf(stderr, "[ JobServer ] Failed to remove job from running jobs queue\n");
        }
    }

    updateRunningJobs();
}