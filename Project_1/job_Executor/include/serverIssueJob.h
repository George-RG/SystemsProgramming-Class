#ifndef serverIssueJob_H
#define serverIssueJob_H
#include "fcntl.h"

// Function to issue a job to the job queue
int issueJob(int argc, char** argv, pid_t commander_pid);

#endif