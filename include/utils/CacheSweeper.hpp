#pragma once
/**
 * @file CacheSweeper.hpp
 * @brief Periodically removes expired cache entries in a background thread.
 */

#include "cache/Cache.hpp"
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>
#include <condition_variable>

namespace cacheit {

/**
 * @class CacheSweeper
 * @brief Background TTL cleanup service for any cache implementation.
 */
class CacheSweeper {
public:
    /**
     * @brief Constructs and starts the sweeper thread.
     * @param cache The shared cache to clean.
     * @param interval Cleanup interval (e.g., every 5 seconds).
     */
    CacheSweeper(std::shared_ptr<Cache> cache,
                 std::chrono::seconds interval = std::chrono::seconds(5));

    /**
     * @brief Stops the background thread and blocks until it exits.
     */
    ~CacheSweeper();

    /**
     * @brief Cleanly stops the thread early.
     */
    void stop();

private:
    void run();

    std::shared_ptr<Cache> cache_;
    std::chrono::seconds interval_;
    std::atomic<bool> running_;
    std::thread thread_;
    std::condition_variable cv_;
    std::mutex cv_mutex_;
};

}