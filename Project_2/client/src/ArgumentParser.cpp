#include "ArgumentParser.hpp"

const char* knownCommands[] = {
    "issueJob",
    "setConcurrency",
    "stop",
    "poll",
    "exit",
    "help",
};

bool checkCommand(string command) {
    for (size_t i = 0; i < sizeof(knownCommands) / sizeof(knownCommands[0]); i++) {
        if(command == knownCommands[i])
            return true;
    }
    return false;
}

CommandID getCommand(string command) {
    if(command == "issueJob") {
        return ISSUE_JOB;
    } else if(command == "setConcurrency") {
        return SET_CONCURRENCY;
    } else if(command == "stop") {
        return STOP;
    } else if(command == "poll") {
        return POLL;
    } else if(command == "exit") {
        return EXIT;
    } else if(command == "help") {
        return HELP;
    }
    return HELP;
}

ArgumentParser::ArgumentParser(int argc, char* argv[]) {
    
    if(argc < 4) 
        log_error_set_status_and_return(this->valid, "Invalid number of arguments", false);

    this->serverName = argv[1];

    // Check if port is a number
    if(!isNumber(argv[2])) 
        log_error_set_status_and_return(this->valid, "Invalid port number", false);

    this->port = atoi(argv[2]);
    
    if(!checkCommand(argv[3])) 
        log_error_set_status_and_return(this->valid, "Invalid command", false);

    this->commandID = getCommand(argv[3]);
    
    this->args = new string[argc - 4];
    for(int i = 4; i < argc; i++) {
        this->args[i - 4] = argv[i];
    }

    this->numArgs = argc - 4;

    this->valid = true;
}

ArgumentParser::~ArgumentParser() {
    delete[] this->args;
}

char* ArgumentParser::joinArgs(char delimiter, size_t& len) {
    string joinedArgs = "";
    for(int i = 0; i < this->numArgs; i++) {
        joinedArgs += this->args[i];
        if(i != this->numArgs - 1) {
            joinedArgs += delimiter;
        }
    }

    char* cstr = new char[joinedArgs.length() + 1 + sizeof(CommandID)];
    memcpy(cstr+sizeof(CommandID), joinedArgs.c_str(), joinedArgs.length() + 1);

    ((CommandID*)cstr)[0] = this->commandID;

    len = joinedArgs.length() + sizeof(CommandID) ;
    return cstr;
}

int ArgumentParser::getNumArgs(void) {
    return this->numArgs;
}

string ArgumentParser::getArg(int index) {
    if (index < 0 || index >= this->numArgs) {
        return "";
    }

    return this->args[index];
}

bool ArgumentParser::setArg(int index, string value) {
    if (index < 0 || index >= this->numArgs) {
        return false;
    }

    this->args[index] = value;
    return true;
}