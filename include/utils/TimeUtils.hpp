#pragma once
/**
 * @file TimeUtils.hpp
 * @brief Time-related utility functions.
 */

#include <chrono>

namespace cacheit {
namespace TimeUtils {

/**
 * @brief Returns current time in steady clock (monotonic).
 */
inline std::chrono::steady_clock::time_point nowSteady() {
    return std::chrono::steady_clock::now();
}

/**
 * @brief Returns current time in system clock (calendar time).
 */
inline std::chrono::system_clock::time_point nowSystem() {
    return std::chrono::system_clock::now();
}

/**
 * @brief Computes elapsed seconds since a time point.
 * @param start The starting time point.
 * @return Elapsed time in seconds.
 */
inline long long secondsSince(const std::chrono::steady_clock::time_point& start) {
    auto now = nowSteady();
    return std::chrono::duration_cast<std::chrono::seconds>(now - start).count();
}

}
}