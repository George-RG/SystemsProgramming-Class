#ifndef UTIL_H
#define UTIL_H

#include <signal.h>

typedef unsigned long ul;
typedef enum {false, true} bool;

// Add a signal handler with the given flags
// Note: This handler will be created with sigfillset(&sa.sa_mask)
void addFullSigHandler(int signo, void (*handler)(int), int flags);


// Add an action handler with the given flags
// Note: This handler will be created with sigfillset(&sa.sa_mask)
// This handler must have the following signature:
// void handler(int signo, siginfo_t* info, void* context)
void addFullSigAction(int signo, void (*handler)(int, siginfo_t*, void*), int flags);

// Get a string with the name of the pipe to the server
// Note: The returned string must be freed
char* getPipeToServer(int pid);

// Get a string with the name of the pipe from the server
// Note: The returned string must be freed
char* getPipeFromServer(int pid);

// Count the number of instances of a character in a string
int countChars(char* string, char c);

#endif
