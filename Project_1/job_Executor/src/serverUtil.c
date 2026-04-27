#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

#include "serverUtil.h"
#include "serverQueue.h"

QueuePtr jobQueue;
QueuePtr runningJobs;
QueuePtr signalQueue;

signalLog exitSignal = {-1, -1};

int serverConcurrency = 1;
int nextJobID = 1;

void freeJob(void* jobptr) {
    if (jobptr == NULL) {
        return;
    }

    job* Job = (job*)jobptr;

    if (Job->argv != NULL) {
        for (int i = 0; i < Job->argc; i++) {
            free(Job->argv[i]);
        }
        free(Job->argv);
    }

    free(Job);
}

int compareJobIds(void* job1, void* job2) {
    if (job1 == NULL || job2 == NULL) {
        return -1;
    }

    job* Job1 = (job*)job1;
    job* Job2 = (job*)job2;

    return !(Job1->id == Job2->id);
}

int compareJobPids(void* job1, void* job2) {
    if (job1 == NULL || job2 == NULL) {
        return -1;
    }

    job* Job1 = (job*)job1;
    job* Job2 = (job*)job2;

    return !(Job1->job_pid == Job2->job_pid);
}

void printJob(void* jobptr, int index) {
    if (jobptr == NULL) {
        return;
    }

    job* Job = (job*)jobptr;

    printf("Job %d\n", index);
    printf("Job ID: %d\n", Job->id);
    printf("Command ID: %d\n", Job->command_id);
    printf("Commander PID: %d\n", Job->commander_pid);
    printf("Job PID: %d\n", Job->job_pid);
    printf("Arguments: ");
    for (int i = 0; i < Job->argc; i++) {
        printf("%s ", Job->argv[i]);
    }
    printf("\n\n\n");
}

int sigCompare(void* sig1, void* sig2) {
    if (sig1 == NULL || sig2 == NULL) {
        return -1;
    }

    signalLog* Sig1 = (signalLog*)sig1;
    signalLog* Sig2 = (signalLog*)sig2;

    return !(Sig1->signal == Sig2->signal && Sig1->sender_pid == Sig2->sender_pid);
}