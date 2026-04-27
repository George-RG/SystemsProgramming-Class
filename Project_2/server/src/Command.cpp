#include "Command.hpp"

#include "Server.hpp"

using namespace std;

Command::Command()
{
    this->argv = NULL;
    this->cargv = NULL;
    this->fd = -1;
    this->jobID = -1;
    this->argc = 0;
}

Command::Command(void* cmd, size_t cmdSize, char delimiter)
{
    this->command = *(CommandID *)cmd;
    this->argv = split(((char*)cmd)+sizeof(CommandID), cmdSize-sizeof(CommandID), delimiter, &this->argc);
    this->cargv = NULL;
}

Command::Command(void* cmd, size_t cmdSize, char delimiter, int fd)
{
    this->command = *(CommandID *)cmd;
    this->argv = split(((char*)cmd)+sizeof(CommandID), cmdSize-sizeof(CommandID), delimiter, &this->argc);
    this->fd = fd;
    this->cargv = NULL;
}

Command::~Command()
{
    if (this->argv != NULL)
        delete[] this->argv;   

    if (this->cargv != NULL)
        delete[] this->cargv; 
}

string Command::operator()(int index)
{
    return this->getArg(index);
}

string Command::getArg(int index)
{
    if (this->argc == 0)
        Logger::error("No arguments in command but requested an argument");

    if ((size_t)index >= this->argc)
        return "";
        
    return this->argv[index];
}

CommandID Command::getCommand()
{
    return this->command;
}

size_t Command::size()
{
    return this->argc;
}

void Command::setFd(int fd)
{
    this->fd = fd;
}

int Command::getFd()
{
    if(this->fd == -1)
        Logger::error("File descriptor not set but requested");

    return this->fd;
}

void Command::setJobID(int jobID)
{
    this->jobID = jobID;
}

int Command::getJobID()
{
    if(this->jobID == -1)
        Logger::error("Job ID not set but requested");

    return this->jobID;
}

string Command::joinArgs(int start)
{
    string ret = "";
    for (size_t i = start; i < this->argc; i++)
    {
        ret += this->argv[i];
        if (i < this->argc-1)
            ret += " ";
    }
    return ret;
}

char** Command::getArgs()
{
    if (this->cargv != NULL)
        return this->cargv;

    this->cargv = new char*[this->argc+1];
    for (size_t i = 0; i < this->argc; i++)
        this->cargv[i] = (char*)this->argv[i].c_str();
    this->cargv[this->argc] = NULL;

    return this->cargv;
}

string Command::to_string()
{
    switch (this->command)
    {
        case ISSUE_JOB:
            return "'Issue Job'";
        case SET_CONCURRENCY:
            return "'Set Concurrency'";
        case STOP:
            return "'Stop'";
        case EXIT:
            return "'Exit'";
        case POLL:
            return "'Poll'";
        default:
            return "Unknown command";
    }
}

DummyCommand::DummyCommand(int jobId){
    this->setJobID(jobId);
}

DummyCommand::~DummyCommand(){
    // Do nothing
}

bool compareCommandJobID(void* cmd1, void* cmd2)
{
    Command* c1 = (Command*)cmd1;
    Command* c2 = (Command*)cmd2;

    return c1->getJobID() == c2->getJobID();
}


void cancelCommand(void* cmd, void* server)
{
    Command* c = (Command*)cmd;
    Server* s = (Server*)server;

    if (writeData(c->getFd(), (void*)("Server terminated before execution\n"), 35) < 0)
        Logger::error(string(__func__) + ": Could not send response to client");

    if(s->findOrAdd(c->getFd()))
        closeSocket(c->getFd());

    delete c;
}

void sendCommandToClient(void* cmd, void* fdToClient)
{
    Command* c = (Command*)cmd;
    int fd = *(int*)fdToClient;

    string response = "Job <job_" + to_string(c->getJobID()) + "," + c->joinArgs(0) + ">\n";

    if(writeData(fd, response.c_str(), response.size()+1) < 0)
        Logger::error(string(__func__) + ": Could not send response to client");
}