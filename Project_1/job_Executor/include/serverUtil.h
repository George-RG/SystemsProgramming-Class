#ifndef serverUtil_H
#define serverUtil_H

#include <fcntl.h>

#include "util.h"
#include "config.h"
typedef struct _job{
    int id;
    command command_id;
    int argc;
    char** argv;
    pid_t commander_pid;
    pid_t job_pid;
} job;

typedef struct _signalLog{
    int signal;
    pid_t sender_pid;
} signalLog;

// Function to fully free the job struct
void freeJob(void* job);

// Compare job ids 
// Returns 0 if job ids are the same and 1 on evry other valid input
// Returns -1 if any of the jobs are NULL
int compareJobIds(void* job1, void* job2) ;

// Compare job pids
// Returns 0 if job pids are the same and 1 on evry other valid input
// Returns -1 if any of the jobs are NULL
int compareJobPids(void* job1, void* job2) ;

// Print the job struct
void printJob(void* jobptr, int index);

// Compare signals
int sigCompare(void* sig1, void* sig2);

#endif
