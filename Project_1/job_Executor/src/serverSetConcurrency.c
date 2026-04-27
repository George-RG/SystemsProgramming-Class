#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

#include "config.h"
#include "serverUtil.h"
#include "jobHandler.h"

extern int serverConcurrency;
extern char beautyMode;

int setConcurrency(int argc, char** argv)
{
    if (argc != 1) {
        fprintf(stderr, "[ JobServer ] Invalid number of arguments\n");
        return -1;
    }

    int concurrency = atoi(argv[0]);

    if (concurrency < 1) {
        fprintf(stderr, "[ JobServer ] Concurrency must be a positive integer\n");
        return -1;
    }

    serverConcurrency = concurrency;
    if(beautyMode)
        printf("[ JobServer ] Concurrency set to %d\n", serverConcurrency);

    // Check if any jobs can be run
    updateRunningJobs();

    return 0;
}