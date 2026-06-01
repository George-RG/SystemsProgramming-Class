# Project 1

## Summary

This project consists of two programs, the **jobCommander** and the **jobExecutorServer**. The main concept of the project was that many clients (jobCommanders) will communicate with the server (jobExecutorServer) in order to **execute jobs** on the system the server is running on. Along with the issuing of the jobs, the server would also provide **monitoring functionality** as well as the ability to **stop the execution** of a job. Lastly, the server would also provide the ability to **set the concurrency** of the jobs that are running and backlog the jobs that are waiting to be executed in a queue.

## Compilation

The program comes with a Makefile that facilitates the compilation of the project. To compile the project, you have to execute the following commands in the root directory of the project:

```text
make: This command will compile the project and create the jobCommander, jobExecutor and progDelay executables.

make clean: This command will remove all the executables that were created by the make command.
```

## Usage

The program offers the following operations:

```text
Usage: jobCommander [command] [options]
Commands:
   help                 Shows this help message
   issueJob             Starts a new Job
   setConcurrency       Changes the number of possible concurrently executed jobs
   stop                 Stops a running Job or removes a queued job from the queue
   poll                 Shows info about the currently running or queued jobs
   exit                 Terminate the jobExecutorServer
```

You can run the command `./jobCommander help [command]` to see the usage of the commands in more detail.

## Examples

You can run the project as follows(This is an indicative example, you can run the project with different arguments):

- Start a new job that will print "hello" to the console:

  ```text
  ./jobCommander issueJob echo hello
  ```

- Start a new job that will execute the progDelay program with a delay of 5 seconds:

  ```text
  ./jobCommander issueJob ./progDelay 10
  ```

- Set the concurrency of the jobs to 2:

  ```text
  ./jobCommander setConcurrency 2
  ```

- Show the currently running jobs:

  ```text
  ./jobCommander poll running
  ```

- Stop the job with the id 1:

  ```text
  ./jobCommander stop 1
  ```

## Configuration

The program provides some configuration options that can be found in the `share/include/config.h` file. The options are:

- **BEAUTY_PRINT**: This is purely for aesthetic reasons. If set to 1, the program will print the output of the commands in a more readable format. If set to 0, the program will print the output in a more compact format.
- **EXISTANCE_FILE**: The name of the file that the jobExecutorServer will create to indicate that it is running.
- **PIPE_TO_SERVER**: The prefix of the named pipes that the jobCommanders will use to communicate with the jobExecutorServer. The pipes will be of the form PIPE_TO_SERVER.pid.
- **PIPE_FROM_SERVER**: The prefix of the named pipes that the jobExecutorServer will use to communicate with the jobCommanders. The pipes will be of the form PIPE_FROM_SERVER.pid.
- **SIGNALS_PIPE**: The name of the named pipe that the jobExecutorServer will use to listen for signals from the jobCommanders.

## Communication between the programs

The programs communicate through multiple channels to achieve synchronisation and separation of the multiple clients that are connected to the server.

### SIGIO signal

The jobExecutorServer sends a SIGIO signal to its parent process (jobCommander) in the initialisation phase. This is done to inform the jobCommander that the server is ready to accept connections. The jobCommander then proceeds with sending commands to the server.

> **Note** We can bypass this initialisation step by running the jobServerExecutor with the argument ``tty``, which will make the server run in the foreground mode (not started by the jobCommander).

### Existance File

The jobExecutorServer creates a file named "jobExecutorServer.txt" containing the **pid** of the Server in the current directory to indicate that the server is running. This file is deleted when the server is terminated.

### SIGUSR1 signal

Each jobCommander sends a SIGUSR1 signal to the jobExecutorServer to inform it that it is ready to send commands. The jobExecutorServer then must listen for the commands on the jobCommander's communication pipe.

### Shared Named Pipe

Along with the SIGUSR1 signal, the jobCommander must also write its **pid** to a shared named pipe. This is done to ensure that the jobExecutorServer does not miss any signals from the jobCommanders.

### Private Named Pipes

Each jobCommander creates two named pipes, one for reading and one for writing. The names of the pipes are of the form PIPE_NAME1.pid, PIPE_NAME2.pid, where pid is the pid of the jobCommander. Then the jobCommander can communicate with the jobExecutorServer through these pipes. These pipes are used for the majority of the communication between the jobCommander and the jobExecutorServer.

## Implementation Details

Here are some of the most important implementation details of the project that are worth mentioning:

- **Communitcation Protocol**
  All communication over the private named pipes follows the following protocol:
  - The first four bytes of the message are the length of the message.
  - Next, the message is sent.

  This is only done for the private pipes because all the other communication is done with fixed length messages. (e.g. integers)

- **Queues**
  The project uses three queues to manage the jobs that are running, the jobs that are waiting to be executed and the signals that are received from the jobCommanders. The queues are implemented as linked lists and are not thread safe so the server cannot be converted to a multithreaded server.

- **Command Line Arguments**
  The command line arguments must be passed from the jobCommander to the jobExecutorServer. To avoid sending multiple messages for each argument, the jobCommander sends the arguments as a single string. The jobExecutorServer then parses the string to get the arguments. The concatenation of the arguments is done with the ASCII character 6 [(ACK)](https://www.ascii-code.com/character/%E2%90%86) to avoid splitting arguments that are ment to be one.

- **Changing the PATH**
  The jobExecutorServer changes the PATH environment variable to also include the current directory. This is done to ensure that the jobExecutorServer can execute programs that are in the current directory (e.g. progDelay).

## Complemetary Scripts

Along with the main program, there are also two scripts that are used to extend the functionality of the program. The scripts have the following functionality:

- **allJobsStop.sh**: This script stops all the jobs that are currently running on the server. It does this by calling the poll command of the jobCommander and then stopping all the jobs that are running.

- **multijob.sh**: This script is responsible to execute all the jobs that are contained in the input files. The script reads the input files and for each line in the file it issues a new job to the server.
