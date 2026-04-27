#ifndef serverExit_H
#define serverExit_H
// Function to terminate the server and send termination message to the commander
// Exit code 0 for success, 1 for failure
// If the pid of the commander is -1, the server will exit with failure and will not send a message to the commander
// This can be used to terminate the server with failure in case of an error
// Note: This function will never return
void exitGracefully(pid_t commander_pid);

#endif