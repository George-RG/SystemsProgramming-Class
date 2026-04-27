#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#include "config.h"
#include "serverUtil.h"
#include "serverQueue.h"
#include "pipeInterface.h"

typedef enum {QUEUED, RUNNING} PollType;

extern QueuePtr jobQueue;
extern QueuePtr runningJobs;

void sendJobToCommander(void* data, void* pipe_fd, int index)
{
    job jobptr = *(job*)data;

    int cmd_size = 0;
    for (int i = 0; i < jobptr.argc; i++)
    {
        cmd_size += strlen(jobptr.argv[i]) + 1;
    }

    char tmp_buff[100];

    int jobID_size = snprintf(tmp_buff, 100, "job_%d#", jobptr.id);
    int jobPosition_size = snprintf(tmp_buff, 100, "#%d", index);

    char* buff = (char*)malloc(cmd_size + jobID_size + jobPosition_size + 1);
    if (buff == NULL)
    {
        perror("[ JobServer ] Failed to allocate memory for job string");
        return;
    }   

    snprintf(buff, jobID_size + 1, "job_%d#", jobptr.id);
    for (int i = 0; i < jobptr.argc; i++)
    {
        strcat(buff, jobptr.argv[i]);
        if(i != jobptr.argc - 1)
            strcat(buff, " ");
    }
    
    snprintf(buff + jobID_size + cmd_size - 1, jobPosition_size + 1, "#%d", index);

    writePipe(*(int*)pipe_fd, buff, strlen(buff));

    free(buff);

}

int poll(int argc, char* argv[], pid_t commander_pid)
{
    if(argc != 1)
    {
        return -1;
    }

    PollType pollType;
    if(strcmp(argv[0], "queued") == 0)
        pollType = QUEUED;
    else if(strcmp(argv[0], "running") == 0)
        pollType = RUNNING;
    else
        return -1;

    // Open the pipe to the commander
    char* pipe_name = getPipeFromServer(commander_pid);
    int pipe_fd = open(pipe_name, O_WRONLY);
    if (pipe_fd == -1)
    {
        perror("[ JobServer ] Failed to open pipe to commander");
        return -1;
    }

    if(pollType == QUEUED)
        if(isEmpty(jobQueue))
            writePipe(pipe_fd, "#EMPTY", 6);
        else
            showQueue(jobQueue, sendJobToCommander, &pipe_fd);
    else
        if(isEmpty(runningJobs))
            writePipe(pipe_fd, "#EMPTY", 6);
        else
            showQueue(runningJobs, sendJobToCommander, &pipe_fd);

    writePipe(pipe_fd, "#END", 4);

    close(pipe_fd);
    free(pipe_name);

    free(argv[0]);
    free(argv);

    return 0;
}