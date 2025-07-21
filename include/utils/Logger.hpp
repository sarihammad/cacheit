#pragma once
/**
 * @file Logger.hpp
 * @brief Lightweight logger for debugging and info output.
 */

#include <string>

namespace cacheit {

/**
 * @enum class LogLevel
 * @brief Represents the severity of the log message.
 */
enum class LogLevel {
    INFO,
    WARN,
    ERROR
};

/**
 * @class Logger
 * @brief Static logger utility class for console output.
 */
class Logger {
public:
    /**
     * @brief Logs a message to the console with the given severity level.
     * @param level LogLevel (INFO, WARN, ERROR).
     * @param message The message string to log.
     */
    static void log(LogLevel level, const std::string& message);

    /**
     * @brief Set the minimum severity to print (default: INFO).
     */
    static void setLogLevel(LogLevel level);

private:
    static LogLevel min_level_;
};

}