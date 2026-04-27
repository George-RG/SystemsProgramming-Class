# This is a dummy makefile to call the inner makefiles.

all:
	$(MAKE) progDelay
	$(MAKE) -C client
	$(MAKE) -C server

debug:
# $(MAKE) clean
	$(MAKE) progDelay
	$(MAKE) DEBUG=1 -C client
	$(MAKE) DEBUG=1 -C server 

PHONY clean:
	$(MAKE) -C client clean
	$(MAKE) -C server clean
	rm -rf jobCommander jobExecutorServer progDelay