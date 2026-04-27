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
extern QueuePtr runningJobs;

int sendStringToCommander(char* buff, pid_t commander_pid)
{
    // Open the pipe to the commander
    char* pipe_name = getPipeFromServer(commander_pid);
    int pipe_fd = open(pipe_name, O_WRONLY);
    if (pipe_fd == -1)
    {
        perror("[ JobServer ] Failed to open pipe to commander");
        return -1;
    }

    // Send the message
    writePipe(pipe_fd, buff, strlen(buff));
    close(pipe_fd);
    free(pipe_name);

    return 0;
}

int stop(int argc, char** argv, pid_t commander_pid)
{
    if(argc != 1)
    {
        return -1;
    }

    char buff[100];
    
    // Retrieve the jobID
    int jobID = atoi(argv[0]);

    job dummyJob;
    dummyJob.id = jobID;

    // Try to remove the job from the queue
    int status = removeQueue(jobQueue, &dummyJob, NULL);
    if (!status)
    {
        // job was found and removed
        snprintf(buff, 100, "job_%d removed", jobID);
        sendStringToCommander(buff, commander_pid);
        goto end;
    }

    // Try to remove the job from the running jobs
    job* runningJob = findQueue(runningJobs, &dummyJob, compareJobIds);
    if (runningJob != NULL)
    {
        // job was found and removed
        kill(runningJob->job_pid, SIGKILL);
     
        snprintf(buff, 100, "job_%d terminated", jobID);
        sendStringToCommander(buff, commander_pid);
        goto end;
    }

    // Job was not found
    snprintf(buff, 100, "job_%d not found", jobID);
    sendStringToCommander(buff, commander_pid);

end:
    free(argv[0]);
    free(argv);

    return 0;
}