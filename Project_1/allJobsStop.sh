#!/bin/bash -x

# This script will stop all running jobs and remove all jobs from the queue

# Gather all the running jobs
./jobCommander poll running > temp.txt 2> /dev/null
runningJobs=$(grep  -o '\bjob_[^[:space:]]*\b' temp.txt) # For some reason, if i pipe the output of the poll command to grep, it doesn't work when the server is not running

# Gather all the queued jobs
queuedJobs=$(./jobCommander poll queued | grep  -o '\bjob_[^[:space:]]*\b')

# Remove the temp file
rm -f temp.txt

# Remove all the queued jobs first to avoid any new jobs being added to the queue
for job in $queuedJobs
do
    ./jobCommander stop "$job"
done

# Stop all the running jobs
for job in $runningJobs 
do
    ./jobCommander stop "$job"
done
