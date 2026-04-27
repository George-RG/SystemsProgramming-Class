#pragma once

#include <logger.hpp>

// Function to connect to the server
// Returns the socket file descriptor
// This function prints an error message and returns -1 if the connection fails
int connectToServer(const char* ip,const int port);

// Shows the help message
void showHelp(void);