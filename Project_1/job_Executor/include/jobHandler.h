#ifndef jobHander_H
#define jobHander_H

// Check if a job can be started and start it
void updateRunningJobs();

// Handler for SIGCHLD signal
void handleJobStop() ;


#endif