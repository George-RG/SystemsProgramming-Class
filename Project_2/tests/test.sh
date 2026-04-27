#!/bin/bash

killall ./bin/progDelay
./bin/jobCommander localhost 9120 setConcurrency 5
sleep 0.5

./bin/jobCommander localhost 9120 setConcurrency 2
sleep 0.5

./bin/jobCommander localhost 9120 issueJob ./bin/progDelay 50 &
./bin/jobCommander localhost 9120 issueJob ./bin/progDelay 50 &
./bin/jobCommander localhost 9120 issueJob ./bin/progDelay 50 &
sleep 0.5

./bin/jobCommander localhost 9120 poll
sleep 0.5

./bin/jobCommander localhost 9120 exit