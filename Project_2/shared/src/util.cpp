#include "util.hpp"

#include <cstring>  
#include <cctype>
#include <cstdlib>

#include <iostream>
#include <string>

#include <sys/socket.h>
#include <unistd.h> 
#include <csignal>

using namespace std;

bool isNumber(const char* str) {
    for(size_t i = 0; i < strlen(str); i++) {
        if(!isdigit(str[i])) {
            return false;
        }
    }
    return true;
}

bool isNumber(const string str) {
    return isNumber(str.c_str());
}

string* split(const void* data, const size_t sz, char delim, size_t* num) {
    if(sz == 0) {
        if (num != NULL)
            *num = 0;
        return NULL;
    }
    
    // Count the number of delimiters
    int count = 0;
    for(size_t i = 0; i < sz; i++) {
        if(((char*)data)[i] == delim) {
            count++;
        }
    }

    // Allocate memory for the strings
    string* strs = new string[count + 1];

    // Split the string
    for (size_t i = 0, j = 0, k = 0; i < sz; i++) {
        if(((char*)data)[i] == delim) {
            strs[j++] = string((char*)data + k, i - k);
            k = i + 1;
        }
        if(i == sz - 1) {
            strs[j] = string((char*)data + k, i - k + 1);
        }
    }

    if (num != NULL)
        *num = count + 1;

    return strs;
}

int closeSocket(int fd) {
    Logger::debug("Closing socket " + to_string(fd));
    if(shutdown(fd, SHUT_RDWR)<0) 
        handle_error("Error shutting down socket");
    
    if(close(fd)<0)
        handle_error_return("Error closing socket", -1);

    return 0;
}

void maskSIGINT() {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGINT);
    if (pthread_sigmask(SIG_BLOCK, &mask, NULL) != 0)
        handle_error_exit("Error masking SIGINT");
}

void maskSIGPIPE() {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGPIPE);
    if (pthread_sigmask(SIG_BLOCK, &mask, NULL) != 0)
        handle_error_exit("Error masking SIGPIPE");
}

void maskSIGPIPEandSIGINT() {
    sigset_t mask;
    sigemptyset(&mask);
    sigaddset(&mask, SIGPIPE);
    sigaddset(&mask, SIGINT);
    if (pthread_sigmask(SIG_BLOCK, &mask, NULL) != 0)
        handle_error_exit("Error masking SIGPIPE and SIGINT");
}