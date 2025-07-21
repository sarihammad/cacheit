#include "utils/Logger.hpp"
#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>

namespace cacheit {

LogLevel Logger::min_level_ = LogLevel::INFO;

void Logger::setLogLevel(LogLevel level) {
    min_level_ = level;
}

void Logger::log(LogLevel level, const std::string& message) {
    if (level < min_level_) return;

    auto now = std::chrono::system_clock::now();
    auto in_time = std::chrono::system_clock::to_time_t(now);
    std::tm buf{};
#ifdef _WIN32
    localtime_s(&buf, &in_time);
#else
    localtime_r(&in_time, &buf);
#endif

    std::string prefix;
    switch (level) {
        case LogLevel::INFO:  prefix = "[INFO] "; break;
        case LogLevel::WARN:  prefix = "[WARN] "; break;
        case LogLevel::ERROR: prefix = "[ERROR]"; break;
    }

    std::cout << std::put_time(&buf, "%Y-%m-%d %H:%M:%S")
              << " " << prefix << " " << message << std::endl;
}

}