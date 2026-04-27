#ifndef commanderUtil_H
#define commanderUtil_H

// Get the PID of the server from the EXISTANCE_FILE
// Note: If the file does not exist, the function will return -1
int getServerPID(void);

// Start the server if it is not running
void startServer(void);

// Initialize the connection with the server
// Create the pipes for communication
void initializeConnection(void);

// Close the connection with the server
// Remove the pipes for communication
void closeConnection(void);

// Notify the server for command transmission
void notifyServer(pid_t server_pid, pid_t own_pid);

#endif