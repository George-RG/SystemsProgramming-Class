#ifndef UTIL_HPP
#define UTIL_HPP

#include <cerrno>
#include <cstdio>
#include <cstdlib>

#include <string>

#include "logger.hpp"

#define handle_error_exit(msg) \
    do { fprintf(stderr, "%s: ",__func__); perror(msg); exit(EXIT_FAILURE); } while (0)

#define handle_error(msg) \
    do { fprintf(stderr, "%s: ",__func__); perror(msg); } while (0)

#define handle_error_return(msg, value) \
    do { fprintf(stderr, "%s: ",__func__); perror(msg); return (value); } while (0)

#define set_status_and_jump(status, value, jump) \
    do { status = value; goto jump; } while (0)

#define log_error_set_status_and_jump(status, msg, value, jump) \
    do { Logger::error(msg); status = value; goto jump; } while (0)

#define log_error_set_status_and_return(status, msg, value) \
    do { Logger::error(msg); status=value; return; } while (0)

typedef enum {ISSUE_JOB, SET_CONCURRENCY, STOP, POLL, EXIT, HELP, UNKNOWN_COMMAND} CommandID;

// Returns true if the string is a number
// False otherwise
bool isNumber(const char* str);
bool isNumber(const std::string str);

// Splits a string by a delimiter
std::string* split(const void* data, const size_t sz, char delim, size_t* num=NULL);

// Close a socket
int closeSocket(int fd);

void maskSIGINT();
void maskSIGPIPE();
void maskSIGPIPEandSIGINT();

#endif