#include "workerHandler.hpp"

#include "Server.hpp"

#include <string>

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <cstring>

using namespace std;

char *readFile(string filename)
{
    int fd = open(filename.c_str(), O_RDONLY);
    if (fd < 0)
    {
        Logger::error("Failed to open file " + filename);
        Logger::error(strerror(errno));
        return nullptr;
    }

    struct stat st;
    if (fstat(fd, &st) < 0)
    {
        Logger::error("Failed to get file size");
        close(fd);
        return nullptr;
    }

    char *data = new char[st.st_size + 1];
    if (read(fd, data, st.st_size) < 0)
    {
        Logger::error("Failed to read file");
        close(fd);
        delete[] data;
        return nullptr;
    }

    data[st.st_size] = '\0';
    close(fd);

    return data;
}

string addWrapper(const char *data, int jobID)
{
    string ret = "----- Job ID: " + to_string(jobID) + " Output Start -----\n\n";
    ret += data;
    ret += "\n----- Job ID: " + to_string(jobID) + " Output End -----\n";

    return ret;
}

void *workerHandler(void *args)
{
    // First we need to mask the signals
    maskSIGPIPEandSIGINT();

    int workerId = ((WorkerHandlerArgs *)args)->workerId;
    Server *server = ((WorkerHandlerArgs *)args)->server;
    delete (WorkerHandlerArgs *)args;
    char *contents = nullptr;
    string filename = "";
    string ret = "";

    Command *jobToRun = nullptr;
    pid_t pid;

    // For the thread to start a job 2 conditions must be met:
    // 1. The buffer must have data
    // 2. The server must be running

    // Due to the asynchronous nature of the server, we need to be sure that both conditions are met at the same time
    // To do that we will startover if any of the conditions take time to be met
    // Also we will dubble check that the conditions are still before starting the job
    while (server->isRunning())
    {
        // Check that this worker is allowed to run a job
        if(server->checkConcurrency(workerId))
            continue;
        
        // Wait for the buffer to either die or have data
        bufferStatus status = server->checkBufferForData();

        // IF the threaded waited for a job check the concurrency again
        if (status == BUFFER_WAITED)
            continue;

        // If the buffer is dead we should stop the worker
        if (status == BUFFER_DEAD)
            break;

        if (status != BUFFER_OK)
        {
            Logger::error("Worker " + to_string(workerId) + " failed to check buffer");
            continue;
        }

        // Now that we know that the buffer has data and the concurrency is ok we can try to get the job

        Logger::debug("Worker " + to_string(workerId) + " checking for job");
        
        // Now that we know that the concurrency is ok and the buffer might have data we can try to get the job
        status = server->getJob(jobToRun);
        // There is a chance that another worker took the job
        if (status != BUFFER_OK)
            continue;

        Logger::debug("Worker " + to_string(workerId) + " running job " + jobToRun->joinArgs(0));

        // Handle the job
        pid = server->execute(jobToRun);
        if (pid < 0)
            goto job_failed;

        // Read the output of the job
        filename = "/tmp/" + to_string(pid) + ".out";
        contents = readFile(filename);
        if (contents == nullptr)
            goto job_failed;

        ret = addWrapper(contents, jobToRun->getJobID());

        // Send the output to the client
        writeData(jobToRun->getFd(), ret.c_str(), ret.size());
        delete[] contents;

        unlink(filename.c_str());

        goto job_success;

    job_failed:
        // Check if the server is still running
        writeData(jobToRun->getFd(), "Failed to execute job\n", 22);

    job_success:
        if (server->findOrAdd(jobToRun->getFd()))
            closeSocket(jobToRun->getFd());

        delete jobToRun;
    }

    Logger::info("Worker " + to_string(workerId) + " stopped");

    pthread_exit(NULL);
    return NULL;
}