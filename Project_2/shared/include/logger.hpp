#pragma once

#include <string>

#include "colors.hpp"
#include "config.hpp"

typedef enum {ERROR, WARN, INFO, DEBUG} logLevel;

class Logger {
    public:
        static logLevel level;
        static bool useStdout;
        static bool usePrefix;
        static bool useColor;

        static void log(logLevel level, const char* message);

        static void error(const char* message);
        static void error(const std::string message);

        static void warn(const char* message);
        static void warn(const std::string message);

        static void info(const char* message);
        static void info(const std::string message);

        static void debug(const char* message);
        static void debug(const std::string message);

        static void setLevel(logLevel level);
};