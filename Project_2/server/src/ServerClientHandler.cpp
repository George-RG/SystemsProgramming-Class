#include <sstream>
#include <iostream>
#include <string>
#include <csignal>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>

#include "Server.hpp"

using namespace std;

int Server::handleCommand(int clientFd, Command *cmd)
{  
    int ret = 0;

    Logger::info("Handling command: " + cmd->to_string() + " from client with fd: " + to_string(clientFd));

    switch (cmd->getCommand())
    {
        case ISSUE_JOB:
            ret = this->handlerIssueJob(clientFd, cmd);
            break;
        case SET_CONCURRENCY:
            ret = this->handlerSetConcurrency(clientFd, cmd);
            break;
        case STOP:
            ret = this->handlerStop(clientFd, cmd);
            break;
        case EXIT:
            ret = this->handlerExit(clientFd, cmd);
            break;
        case POLL:
            ret = this->handlerPoll(clientFd, cmd);
            break;
        default:
            Logger::error("Unknown command");
            ret = -1;
    }

    return ret;
}


int Server::handlerIssueJob(int clientFd, Command *cmd)
{
    int ret = 0;
    bufferStatus status = BUFFER_FULL;
    string response = "Failed to submit job\n";

    // Check that the command has the correct number of arguments
    if (cmd->size() < 1)
        log_error_set_status_and_jump(ret, "Issue Job invalid argument count", -1, issueJob_cleanup);

    if (clientFd < 0)
        log_error_set_status_and_jump(ret, "Issue Job invalid client fd", -1, issueJob_cleanup);

    // Add the job to the buffer
    if (!this->jobBuffer->isAlive())
    {
        response = "Server is shutting down\n";
        writeData(clientFd, (void*)(response.c_str()), response.size());
        goto issueJob_cleanup;
    }

    // Generate a job id
    cmd->setJobID(this->generateJobId());
    response = "Job <job_" + to_string(cmd->getJobID()) + "," + cmd->joinArgs(0) + "> submitted\n"; 
    
    while(true)
    {
        status = this->jobBuffer->waitNoFull();
        if (status == BUFFER_WAITED)
            continue;

        if (status == BUFFER_DEAD)
            break;

        if (status == BUFFER_FAIL)
            log_error_set_status_and_jump(ret, "Issue Job failed to wait for buffer", -1, issueJob_cleanup);

        // Notify the client that the job was added
        writeData(clientFd, (void*)(response.c_str()), response.size());

        status = this->jobBuffer->addData(cmd);

        if (status != BUFFER_FULL)
            break;
    }

    if (status == BUFFER_DEAD)
    {
        response = "Server is shutting down\n";
        writeData(clientFd, (void*)(response.c_str()), response.size());
    }

    if (status == BUFFER_FAIL)
        log_error_set_status_and_jump(ret, "Issue Job failed to add job to buffer", -1, issueJob_cleanup);
        
issueJob_cleanup:
    return ret;    
}

int Server::handlerSetConcurrency(int clientFd, Command *cmd)
{
    int ret = 0;
    string response = "Failed to set concurrency\n";
    bool status = false;

    // Check that the command has the correct number of arguments
    if (cmd->size() < 1)
        log_error_set_status_and_jump(ret, "Set Concurrency invalid argument count", -1, setConcurrency_cleanup);

    if (clientFd < 0)
        log_error_set_status_and_jump(ret, "Set Concurrency invalid client fd", -1, setConcurrency_cleanup);

    if (!isNumber(cmd->getArg(0)) || stoi(cmd->getArg(0)) < 1)
        log_error_set_status_and_jump(ret, "Set Concurrency invalid argument", -1, setConcurrency_cleanup);

    if (!this->jobBuffer->isAlive())
    {
        response = "Server is shutting down\n";
        writeData(clientFd, (void*)(response.c_str()), response.size());
        status = true;
        goto setConcurrency_cleanup;
    }

    // Set the concurrency
    this->changeConcurrency(stoi(cmd->getArg(0)));

    response = "Concurrency set to " + cmd->getArg(0) + "\n";

    writeData(clientFd, (void*)(response.c_str()), response.size());
    Logger::info("Concurrency set to " + cmd->getArg(0));
    status = true;

setConcurrency_cleanup:
    if(!status)
        writeData(clientFd, (void*)("Invalid arguments"), 17);

    // Add the socket to the list of sockets to close
    this->findOrAdd(clientFd);

    delete cmd;
    return ret;
}

int Server::handlerStop(int clientFd, Command *cmd)
{
    int ret = 0;
    string response = "Failed to stop job\n";
    bufferStatus status;
    DummyCommand* dummy = nullptr;
    Command* toDelete = nullptr;

    // Check that the command has the correct number of arguments
    if (cmd->size() < 1 || cmd->size() > 1)
        log_error_set_status_and_jump(ret, "Stop Job invalid argument count", -1, stopJob_cleanup);

    if (clientFd < 0)
        log_error_set_status_and_jump(ret, "Stop Job invalid client fd", -1, stopJob_cleanup);

    if (!isNumber(cmd->getArg(0)) || stoi(cmd->getArg(0)) < 1)
        log_error_set_status_and_jump(ret, "Stop Job invalid argument", -1, stopJob_cleanup);

    // Stop the job
    if (!this->jobBuffer->isAlive())
    {
        response = "Server is shutting down\n";
        writeData(clientFd, (void*)(response.c_str()), response.size());
        goto stopJob_cleanup;
    }

    // Find the job in the buffer
    dummy = new DummyCommand(stoi(cmd->getArg(0)));
    status = this->jobBuffer->find(dummy, (void**)(&toDelete), compareCommandJobID);

    if (status == BUFFER_FAIL)
        log_error_set_status_and_jump(ret, "Stop Job failed to find job", -1, stopJob_cleanup);

    // If the job is not found
    if (toDelete == nullptr)
    {
        response = "Job not found\n";
        writeData(clientFd, (void*)(response.c_str()), response.size());
        goto stopJob_cleanup;
    }

    // Else notify that the job stopped

    // Both the client who issued the job and the client who stopped the job will receive the message
    response = "Job job_" + cmd->getArg(0) + " removed before execution\n";
    writeData(toDelete->getFd(), (void*)(response.c_str()), response.size());

    // Also close the client's socket
    if(this->findOrAdd(toDelete->getFd()))
        closeSocket(toDelete->getFd());

    response = "Job job_" + cmd->getArg(0) + " removed\n";
    writeData(clientFd, (void*)(response.c_str()), response.size());


    delete toDelete;
    
stopJob_cleanup:
    this->findOrAdd(clientFd);

    delete cmd;
    delete dummy;
    return ret;
}

int Server::handlerExit(int clientFd, Command* cmd)
{
    int ret = 0;

    if (cmd->size() != 0)
        log_error_set_status_and_jump(ret, "Exit invalid argument count", -1, exitCleanup);

    // We need to clear the buffer and stop the server
    this->jobBuffer->kill();

    // Remove all the pending jobs
    this->jobBuffer->applyToAll(cancelCommand, this);

    writeData(clientFd, (void*)("Server is shutting down\n"), 24);

    // Signal the server to stop
    pthread_kill(this->main_thread, SIGINT);


exitCleanup:
    findOrAdd(clientFd);
    
    delete cmd;
    return ret;
}

int Server::handlerPoll(int clientFd, Command* cmd)
{
    int ret = 0;

    if (cmd->size() != 0)
        log_error_set_status_and_jump(ret, "Poll invalid argument count", -1, pollCleanup);

    // Send the status of all jobs    
    this->jobBuffer->applyToAll(sendCommandToClient, &clientFd);

    writeData(clientFd, (void*)("##END##"), 7);

pollCleanup:
    findOrAdd(clientFd);

    delete cmd;
    return ret;
}