# This is a dummy makefile to call the inner makefiles.

all:
	$(MAKE) -C job_Commander
	$(MAKE) -C job_Executor
	$(MAKE) progDelay

debug:
	$(MAKE) clean
	$(MAKE) DEBUG=1 -C job_Commander
	$(MAKE) DEBUG=1 -C job_Executor 
	$(MAKE) progDelay

PHONY clean:
	$(MAKE) -C job_Commander clean
	$(MAKE) -C job_Executor clean
	rm -rf jobCommander jobExecutorServer progDelay