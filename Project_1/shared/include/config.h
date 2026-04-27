#ifndef CONFIG_H
#define CONFIG_H

#define BEAUTY_PRINT 1

#define EXISTANCE_FILE "jobExecutorServer.txt"

#define PIPE_TO_SERVER "/tmp/pipeToServer"
#define PIPE_FROM_SERVER "/tmp/pipeFromServer"
#define SIGNALS_PIPE "/tmp/pipeSignals"

// DONT CHANGE
typedef enum {ISSUE_JOB, SET_CONCURRENCY, STOP, POLL, EXIT, UNKNOWN_COMMAND} command;
#define COMMAND_COUNT 5

#endif