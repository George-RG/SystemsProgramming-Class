#pragma once

#include <iostream>
#include <string>

#include "util.hpp"

class Command {
    private:
        // String array to store the arguments
        std::string *argv;
        // Char array to store the arguments
        // This is only created when it is needed
        char** cargv;

        // Number of arguments
        size_t argc;

        // Command ID
        CommandID command;

        // File descriptor of the socket of the client who sent the command
        int fd;

        // Job ID given by the server
        int jobID;

    public:
        Command();
        Command(void* cmd, size_t cmdSize, char delimiter);
        Command(void* cmd, size_t cmdSize, char delimiter, int fd);
        ~Command();

        // Get the argument at the given index as a string
        // If the index is out of bounds, return an empty string
        std::string operator()(int index);
        std::string getArg(int index);

        // Get the command ID
        CommandID getCommand();
        // Get the number of arguments
        size_t size();

        // Set the file descriptor
        void setFd(int fd);
        // Get the file descriptor
        int getFd();

        // Set the job ID
        void setJobID(int jobID);
        // Get the job ID
        int getJobID();

        // Get the arguments as a char array
        char** getArgs();

        // Join the arguments starting from the given index
        std::string joinArgs(int start);

        // Return a string representation of the command ID
        std::string to_string();
};

class DummyCommand : public Command {
    public:
        DummyCommand(int jobId);
        ~DummyCommand();
};

// Function to compare two commands by their job ID
bool compareCommandJobID(void* cmd1, void* cmd2);

// Function to clean up the command and notify the client that the command was cancelled
void cancelCommand(void* cmd, void* server);

// Send a string representation of the command to the socket passed
void sendCommandToClient(void* cmd, void* fdToClient);