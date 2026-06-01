# Project 2

## Description

In this project the task was to create a client and server application that would allow the client to execute commands on the server remotely over the network. The server would then execute the command and return the output to the client.

The major challenge in this project was to make the server multi-threaded so that it could handle multiple clients at the same time.

## Usage

First, start the server by running the following command:

```bash
jobExecutorServer [port] [jobBufferSize] [threadPoolSize] 
```

- **port**: The port number that the server will listen on.
- **jobBufferSize** : The size of the buffer that will hold the pending jobs.
- **threadPoolSize** : The number of threads that the server will use to execute the jobs.

Then, use the client by running the following command:

```bash
jobExecutorClient [serverHostname] [serverPort] [command] [options]
```

- **serverHostname**: The hostname of the server.
- **serverPort**: The port number that the server is listening on.
- **command**: The function that the client wants to execute on the server. The options are:
  - **issueJob**: Issue a new job to the server.
  - **poll**: Request a list of the jobs that are currently pending on the server.
  - **stop**: Remove a job from the pending list.
  - **setConcurrency**: Change the number of active worker threads on the server.
  - **exit**: Terminate the server.
- **options**: The options for the command. The options for each command are:
  - **issueJob**: The command that the client wants to execute on the server.
  - **poll**: None.
  - **stop**: The id of the job that the client wants to remove.
  - **setConcurrency**: The new number of active worker threads.
  - **exit**: None.

This information can also be found by running the following command:

```bash
jobExecutorClient help
```

## Implementation

### Server

The server is implemented as a multi-threaded application. It uses the following types of threads to handle all the required tasks:

- **Main Thread**: The main thread listens for incoming connections from clients. When a client connects, the main thread creates a new thread to handle the client. The main thread is also responsible for the initialisation as well as the termination of the server.
- **Client Handler Thread**: The client handler thread is responsible for handling the client. It reads the command from the client and executes it. Note that these threads are not counted in the thread pool size they are created and destroyed dynamically.
- **Worker Thread**: The worker threads are responsible for executing the jobs that are issued by the clients. These threads are created at the start of the server and are stored in the thread pool.

#### Thread communication

The server uses the following types of synchronisation mechanisms to ensure that the threads can communicate with each other:

- **Mutexes**: The server uses mutexes to ensure that only one thread can access the shared data at a time. This shared data includes the job buffer as well as some condition variables.
- **Condition Variables**: Condition variables are used to notify different threads that a certain condition has been met. In our case, condition variables are used to notify the worker threads that the job buffer is not empty and vice versa to notify the client handler threads that the job buffer is not full. Also, condition variables are used to handle the termination of the server as well as the change in the concurrency level of the server.
- **Signals**: The server uses a signal to notify the main thread that the server should be terminated. This is done to allow the user to terminate the server by pressing `Ctrl+C`.

#### Job Buffer

In this implementation, the job buffer is implemented as a vector. To achieve the static size of the buffer that the assignment requires, we just monitor the size of the vector not to exceed the given size.

#### Concurrency Level

The server uses a thread pool to execute the jobs. To manage the number of active worker threads, the server assigns an id to each worker thread. To make sure that only the required number of threads are active, each time the worker thread is about to start executing a job, it checks if its id is less than the current concurrency level. If it is, the thread executes the job. Otherwise, the thread waits until the concurrency level is changed.

As mentioned above, a condition variable along with a mutex is used to make sure that no busy waiting is done and that the threads are correctly synchronised.

### Client

The client is much simpler than the server as it only needs to connect to the server, send a command, and receive the output. Furthermore, the client does not need to be multi-threaded as it only needs to handle one connection at a time.

Despite this, the client still implements many quality of life features, such as the ability to report errors to the user and the ability to handle the termination of the server.

## Testing

Although we tried to test the application as much as possible, due to the nature of the project, it is difficult to test all the possible edge cases.

## Compilation

To compile the application, simply run the ```make``` command in the root directory of the project. This will create two executables: ```jobExecutorServer``` and ```jobExecutorClient``` in the bin folder.

## Configuration

There are some configuration options that can be changed in the ```config.h``` file. These options control the following:
  
- **DEFAULT_CONCURRENT_RUNNING_JOBS**: The default number of active worker threads.
- **CLIENT_LOGGER_LEVEL**: The level of logging that the client will use, the recommended value is ```INFO``` but it can be changed to ```DEBUG```, ```WARN```, or ```ERROR``` for more or less detailed logging.
- **SERVER_LOGGER_LEVEL**: The level of logging that the server will use, the recommended value is ```INFO``` but it can be changed to ```DEBUG```, ```WARN```, or ```ERROR``` for more or less detailed logging.
- **LOGGER_USE_STDOUT**: A boolean value that determines if the logger should use the standard output or the standard error output.
- **LOGGER_USE_PREFIX**: A boolean value that determines if the logger should use a prefix to indicate the log level.
- **LOGGER_USE_COLOR**: A boolean value that determines if the logger should use colours to indicate the log level. This option only works if the terminal supports colours.

## Authors

George Nikolaidis
