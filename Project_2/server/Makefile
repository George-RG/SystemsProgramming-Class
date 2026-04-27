# This makefile is responsible for building the jobExecutorServer executable.

# Builds all the modules at the jobExecutorServer folder as well as the shared folder.

# Find all the source files in the jobExecutorServer modules folder.
SOURCES := $(shell find ./src -name '*.cpp' -or -name '*.c' -or -name '*.s')
SOURCES_SHARED := $(shell find ../shared/src -name '*.cpp' -or -name '*.c' -or -name '*.s')

# Create a build directory for the jobExecutorServer executable.
BUILD_DIR := ./build

# Create the dir if it does not exist.
$(shell mkdir -p $(BUILD_DIR))
$(shell mkdir -p $(BUILD_DIR)/shared)

# Strip the path and the extension from the source files.
SOURCES_CLEAN := $(notdir $(SOURCES))
SOURCES_CLEAN := $(basename $(SOURCES_CLEAN))

# Strip the path and the extension from the shared source files.
SOURCES_SHARED_CLEAN := $(notdir $(SOURCES_SHARED))
SOURCES_SHARED_CLEAN := $(basename $(SOURCES_SHARED_CLEAN))

# Compile all the source files into object files.
OBJECTS := $(SOURCES_CLEAN:%=$(BUILD_DIR)/%.o)

# Compile all the shared source files into object files.
OBJECTS_SHARED := $(SOURCES_SHARED_CLEAN:%=$(BUILD_DIR)/shared/%.o)

# Include the shared folder headers.
INCLUDES := -I../shared/include
INCLUDES += -I./include

# Compiler flags.
CCFLAGS := -Wall -Wextra -Werror
CXXFLAGS := -Wall -Wextra -Werror
LDFLAGS := -pthread

# Add the debug flag if the DEBUG variable is set.
ifdef DEBUG
	CCFLAGS += -g
	CXXFLAGS += -g
else
	CCFLAGS += -O2
	CXXFLAGS += -O2
endif

# Compiler.
CC := gcc
CXX := g++

# Define the rule to compile the source files into object files.
$(BUILD_DIR)/%.o: ./src/%.c
	$(CC) $(CCFLAGS) $(INCLUDES) -c $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: ./src/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/shared/%.o: ../shared/src/%.c
	$(CC) $(CCFLAGS) $(INCLUDES) -c $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/shared/%.o: ../shared/src/%.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@ $(LDFLAGS)

# Compile and move to the parent directory.
all: $(OBJECTS) $(OBJECTS_SHARED)
	$(CXX) $(CCFLAGS) $(OBJECTS) $(OBJECTS_SHARED) -o $(BUILD_DIR)/jobExecutorServer $(LDFLAGS)
	mv $(BUILD_DIR)/jobExecutorServer ../

clean:
	rm -rf $(BUILD_DIR)
