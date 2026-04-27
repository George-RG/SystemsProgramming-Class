#ifndef serverPoll_H
#define serverPoll_H
#include <fcntl.h>

int poll(int argc, char* argv[], pid_t commander_pid);

#endif