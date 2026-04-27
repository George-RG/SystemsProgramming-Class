#include <iostream>

#include "logger.hpp"

using namespace std;

logLevel Logger::level = INFO;
bool Logger::useStdout = LOGGER_USE_STDOUT;
bool Logger::usePrefix = LOGGER_USE_PREFIX;
bool Logger::useColor = LOGGER_USE_COLOR;


void Logger::log(logLevel level, const char* message) {
    if(level <= Logger::level) {
        string prefix = "";

        if(Logger::usePrefix) {
            if (Logger::useColor)
            {
                switch(level) {
                    case ERROR:
                        prefix ="[ "  + Color::RED + "ERROR" + Color::RESET + " ] ";
                        break;
                    case WARN:
                        prefix ="[ "  +  Color::YELLOW + "WARN" + Color::RESET + " ] ";
                        break;
                    case INFO:
                        prefix ="[ "  +  Color::BLUE + "INFO" + Color::RESET + " ] ";
                        break;
                    case DEBUG:
                        prefix ="[ "  +  Color::GREEN + "DEBUG" + Color::RESET + " ] ";
                        break;
                }
            }
            else
            {
                switch(level) {
                    case ERROR:
                        prefix ="[ ERROR ] ";
                        break;
                    case WARN:
                        prefix ="[ WARN ] ";
                        break;
                    case INFO:
                        prefix ="[ INFO ] ";
                        break;
                    case DEBUG:
                        prefix ="[ DEBUG ] ";
                        break;
                }
            }
        }

        // add the prefix to each line
        // Create a string from the message
        string messageStr(message);

        // Add the prefix to the start of the message
        messageStr = prefix + messageStr;

        size_t pos = 0;
        while ((pos = messageStr.find("\n", pos)) != string::npos) {
            // If the new line is at the end of the string, break
            if(pos == messageStr.length() - 1) {
                break;
            }
            
            messageStr.replace(pos, 1, "\n" + prefix);
            pos += prefix.length();
        }
        

        if(Logger::useStdout) {
            cout << messageStr;

            // If the message does not end with a new line, add one
            if(messageStr[messageStr.length()-1] != '\n') {
                cout << endl;
            }
        }
        else
        {
            cerr << messageStr;
            // If the message does not end with a new line, add one
            if(messageStr[messageStr.length()-1] != '\n') {
                cerr << endl;
            }
        }
    }
}

void Logger::error(const char* message) {
    Logger::log(ERROR, message);
}

void Logger::error(const string message) {
    Logger::log(ERROR, message.c_str());
}

void Logger::warn(const char* message) {
    Logger::log(WARN, message);
}

void Logger::info(const string message) {
    Logger::log(INFO, message.c_str());
}

void Logger::info(const char* message) {
    Logger::log(INFO, message);
}

void Logger::warn(const string message) {
    Logger::log(WARN, message.c_str());
}

void Logger::debug(const char* message) {
    Logger::log(DEBUG, message);
}

void Logger::debug(const string message) {
    Logger::log(DEBUG, message.c_str());
}

void Logger::setLevel(logLevel level) {
    Logger::level = level;
}
