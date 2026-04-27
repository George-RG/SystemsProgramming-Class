#include "Server.hpp" 

#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/wait.h>


using namespace std;

bool Server::checkConcurrency(int threadID)
{
    bool ret = false;

    if(pthread_mutex_lock(&this->concurrencyMutex))
        handle_error_exit("locking mutex");

    while(threadID >= this->concurrency)
    {
        if(pthread_cond_wait(&this->concurrencyCond, &this->concurrencyMutex))
            handle_error_exit("waiting on condition variable");

        ret = true;
    }

    if(pthread_mutex_unlock(&this->concurrencyMutex))
        handle_error_exit("unlocking mutex");

    return ret;
}

void Server::changeConcurrency(int value)
{
    if(pthread_mutex_lock(&this->concurrencyMutex))
        handle_error_exit("locking mutex");

    this->concurrency = value;

    if(pthread_cond_broadcast(&this->concurrencyCond))
        handle_error_exit("broadcasting condition variable");

    if(pthread_mutex_unlock(&this->concurrencyMutex))
        handle_error_exit("unlocking mutex");
}

bufferStatus Server::getJob(Command* &job)
{
    bufferStatus status = this->jobBuffer->getData((void**)&job);

    return status;
}

int Server::execute(Command* job)
{
    int pid, status;
    char** args = job->getArgs();


    if((pid = fork()) < 0)
        handle_error_return("forking", -1);

    if(pid == 0)
    {
        // Child process

        // Redirect the output to a file
        char filename[50];
        sprintf(filename, "/tmp/%d.out", getpid());
        int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if(fd < 0)
        {
            perror("open");
            _exit(1);
        }

        if(dup2(fd, STDOUT_FILENO) < 0)
        {
            perror("dup2");
            _exit(1);
        }

        close(fd);
        execvp(args[0], args);
        
        _exit(1);
    }

    // Parent process

    if(waitpid(pid, &status, 0) < 0)
        handle_error_return("waiting for child process", -1);

    if(status != 0)
        return -1; 

    return pid;    
}