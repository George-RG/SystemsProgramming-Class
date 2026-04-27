#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <signal.h>
#include <asm-generic/signal-defs.h>

#include "config.h"
#include "util.h"

char* knownCommands[] = {"issueJob", "setConcurrency", "stop", "poll", "exit"};

void addFullSigHandler(int signo, void (*handler)(int), int flags) 
{
    struct sigaction sa;
    sa.sa_handler = handler;
    sigfillset(&sa.sa_mask);
    sa.sa_flags = flags;
    if (sigaction(signo, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }
}

void addFullSigAction(int signo, void (*handler)(int, siginfo_t*, void*), int flags) 
{
    struct sigaction sa;
    sa.sa_sigaction = handler;
    sigfillset(&sa.sa_mask);
    sa.sa_flags = flags | SA_SIGINFO;
    if (sigaction(signo, &sa, NULL) == -1) {
        perror("sigaction");
        exit(1);
    }
}

int getNumberDigits(int number) {
    int digits = 0;
    while (number != 0) {
        number /= 10;
        digits++;
    }
    return digits;
}

char* getPipeToServer(int pid) {   
    int digits = getNumberDigits(pid);
    char* pipe_to_server = malloc(strlen(PIPE_TO_SERVER) + digits + 2);
    sprintf(pipe_to_server, "%s.%d", PIPE_TO_SERVER, pid);
    return pipe_to_server;
}

char* getPipeFromServer(int pid) {
    int digits = getNumberDigits(pid);
    char* pipe_from_server = malloc(strlen(PIPE_FROM_SERVER) + digits + 2);
    sprintf(pipe_from_server, "%s.%d", PIPE_FROM_SERVER, pid);
    return pipe_from_server;
}

int countChars(char* string, char c) {
    int count = 0;
    for (size_t i = 0; i < strlen(string); i++) {
        if (string[i] == c) {
            count++;
        }
    }
    return count;
}