#!/bin/sh

# This is a script that will enable the jobcommander to run multiple jobs
if [ "$#" -eq 0 ]; then
    echo "Usage multijob.sh <list of files with commands>"
    exit 1
fi

# The script must loop through the list of files and execute the commands
for file in "$@"; do
    # Check if the file exists
    if [ ! -f "$file" ]; then
        echo "File $file does not exist"
        continue
    fi

    # Read the file line by line
    # Keep line count for possible error messages
    line_count=0
    while IFS= read -r line || [ -n "$line" ]; do
        line_count=$((line_count+1))

        if [ -z "$line" ]; then
            continue
        fi
    
        # Execute the command in the jobCommander
        ./jobCommander issueJob $line
        status=$?

        # Check the status of the command
        if [ "$status" -ne 0 ]; then
            echo "Error in file $file at line $line_count"
            exit 1
        fi
    
    done < "$file"
    
done