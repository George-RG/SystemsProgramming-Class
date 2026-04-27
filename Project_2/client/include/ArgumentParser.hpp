#ifndef ARGUMENTPARSER_HPP
#define ARGUMENTPARSER_HPP

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>

#include "stdio.h"

#include "util.hpp"

using namespace std;

class ArgumentParser{
    private:
        string serverName;
        int port;

        CommandID commandID;
        string* args;
        int numArgs;

        bool valid;
    public:
        ArgumentParser(int argc, char* argv[]);
        ~ArgumentParser();

        // Returns true if the arguments given are a valid command
        bool isValid(void) { return this->valid; }

        // Get the server hostname
        string getServerName(void) { return this->serverName; }

        // Get server port
        int getPort(void) { return this->port; }

        // Get the command ID of the passed command
        CommandID getCommandID(void) { return this->commandID; }

        // Get the arguments passed with the command as a signle char array with a delimiter
        char* joinArgs(char delimiter, size_t& size);

        // Get the number of arguments
        int getNumArgs(void);

        // Get a specific argument as a string
        // If the index is out of bounds, an empty string is returned
        // This is 0 indexed
        string getArg(int index);

        // Change a specific argument
        // If the index is out of bounds, the function will return false
        // This is 0 indexed
        bool setArg(int index, string value);
};


// Shows the help message
void showHelp(void);

#endif